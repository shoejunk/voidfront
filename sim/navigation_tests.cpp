#include "navigation.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>

namespace {
using namespace vf::nav;
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
void static_routes() {
    const World open({0, 0, 4096, 4096}, {}, 64);
    check(open.route({129, 137}, {3821, 2673}) == std::vector<Point>{{3821, 2673}},
        "unobstructed oblique route is not direct");
    check(open.route({129, 137}, {130, 139}) == std::vector<Point>{{130, 139}},
        "tiny off-center route snapped");
    check(open.route({129, 137}, {129, 137}).empty(), "same-point route nonempty");
    check(open.valid({64, 64}) && !open.valid({63, 64}), "bounds clearance incorrect");
    const World box({0, 0, 4096, 4096}, {{1500, 1000, 2500, 3000}}, 64);
    check(box.local_blocker_limit({64,64,1436,1500})==16,"tangent terrain consumed local capacity");
    check(box.local_blocker_limit({64,64,1437,1500})==15,"expanded terrain missing from local capacity");
    const World dense({0,0,4096,4096},std::vector<Rect>(17,{20,20,30,30}),0);
    check(dense.local_blocker_limit({0,0,64,64})==0,"local capacity underflow");
    check(box.valid({1436, 1500}) && !box.valid({1437, 1500}), "box clearance incorrect");
    check(box.clear({1436, 64}, {1436, 4032}), "tangency rejected");
    check(!box.clear({1437, 64}, {1437, 4032}), "one-unit penetration accepted");
    check(!box.clear({512, 2048}, {3584, 2048}), "obstructed segment accepted");
    check(box.overlaps_at_turn({1436,936},{1400,1100,1437,1200}), "missed footprint joining turn obstacle");
    check(!box.overlaps_at_turn({1436,936},{1400,1100,1436,1200}), "tangent footprint treated as overlapping");
    check(!box.overlaps_at_turn({1435,936},{1400,1100,1437,1200}), "unrelated turn accepted for footprint");
    const auto path = box.route({512, 2048}, {3584, 2048});
    check(!path.empty() && path.back() == Point{3584, 2048}, "box detour absent");
    auto prev = Point{512, 2048};
    for (auto p : path) { check(box.clear(prev, p), "route segment obstructed"); prev = p; }
    for (int repeat = 0; repeat < 10; ++repeat)
        check(box.route({512, 2048}, {3584, 2048}) == path, "route tie nondeterministic");
    const World blocked({0, 0, 4096, 4096}, {{1900, 0, 2100, 4096}}, 64);
    check(blocked.route({512, 2048}, {3584, 2048}).empty(), "disconnected route found");
    const World pass({0, 0, 4096, 4096}, {{1900, 0, 2100, 1984}, {1900, 2112, 2100, 4096}}, 64);
    check(pass.clear({512, 2048}, {3584, 2048}), "exact-clearance passage rejected");
    const World narrow({0, 0, 4096, 4096}, {{1900, 0, 2100, 1985}, {1900, 2112, 2100, 4096}}, 64);
    check(narrow.route({512, 2048}, {3584, 2048}).empty(), "too-narrow passage accepted");
}
void forward_windows() {
    const World world({0,0,4096,4096}, {{600,900,768,1100}}, 0);
    const Point start{1024,1024};
    const auto check_window=[&](Point goal, Rect expected) {
        const auto r=world.local_window(start,goal,576,256);
        check(r.min_x==expected.min_x && r.min_z==expected.min_z &&
              r.max_x==expected.max_x && r.max_z==expected.max_z,"incorrect trailing extent");
    };
    check_window({2048,1088},{768,448,1600,1600});
    check_window({0,1088},{448,448,1280,1600});
    check_window({960,2048},{448,768,1600,1600});
    check_window({960,0},{448,448,1600,1280});
    const auto edge=world.local_window({32,32},{2048,32},576,256);
    check(edge.min_x==0 && edge.min_z==0,"forward window escaped map");
    // Against the trailing edge the terrain is tangent. One coordinate
    // farther back consumes the last available graph rectangle.
    const Point goal{2048,1024};
    const std::vector<Rect> blockers(16,{1100,960,1200,1100});
    check(world.local_blocker_limit(world.local_window(start,goal,576,256))==16,
          "trailing tangent consumed graph capacity");
    const auto path=world.local_detour(start,goal,blockers,512,64,256);
    check(!path.empty() && path.back()==Point{1536,1024},"forward detour missing");
    check(world.local_detour(start,goal,blockers,512,64,257).empty(),
          "over-budget trailing terrain ignored");
}
void malformed_worlds() {
    auto rejects = [](Rect bounds, std::vector<Rect> obstacles, int clearance) {
        try { const World world(bounds, obstacles, clearance); }
        catch (const std::invalid_argument&) { return true; }
        return false;
    };
    check(rejects({0, 0, 0, 100}, {}, 0), "zero-width bounds accepted");
    check(rejects({0, 0, 32769, 100}, {}, 0), "coordinate limit ignored");
    check(rejects({-32769, 0, 100, 100}, {}, 0), "negative coordinate limit ignored");
    check(rejects({0, 0, 100, 100}, {}, -1), "negative clearance accepted");
    check(rejects({0, 0, 100, 100}, {}, 51), "inverted shrunken bounds accepted");
    check(rejects({0, 0, 100, 100}, {{20, 20, 20, 30}}, 0), "empty obstacle accepted");
    check(rejects({0, 0, 100, 100}, std::vector<Rect>(65, {20, 20, 30, 30}), 0),
        "obstacle capacity ignored");
    check(ceil_sqrt(0) == 0 && ceil_sqrt(1) == 1 && ceil_sqrt(2) == 2
        && ceil_sqrt(UINT64_MAX) == (uint64_t{1} << 32), "ceil sqrt edge case");
}
}
int main() {
    try { static_routes(); forward_windows(); malformed_worlds(); }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
    std::cout << "Navigation static geometry and malformed-input tests passed\n";
}
