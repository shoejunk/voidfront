#include "voidfront_sim.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
void check(bool ok,const char* why) { if (!ok) throw std::runtime_error(why); }
struct Fraction { int64_t n,d; };
bool less(Fraction a,Fraction b) { return a.n*b.d<b.n*a.d; }
// Independent interval intersection for open square interiors. Relative motion
// checks the entire simultaneous interpolation, not just legal endpoints.
bool enters(int64_t x,int64_t z,int64_t end_x,int64_t end_z,
            int64_t min_x,int64_t min_z,int64_t max_x,int64_t max_z) {
    Fraction lower{0,1},upper{1,1};
    const auto axis=[&](int64_t start,int64_t end,int64_t minimum,int64_t maximum) {
        const auto delta=end-start;
        if (!delta) return minimum<start && start<maximum;
        Fraction a{minimum-start,delta},b{maximum-start,delta};
        if (delta<0) { a={start-maximum,-delta}; b={start-minimum,-delta}; }
        if (less(lower,a)) lower=a;
        if (less(b,upper)) upper=b;
        return less(lower,upper);
    };
    return axis(x,end_x,min_x,max_x) && axis(z,end_z,min_z,max_z) && less(lower,upper);
}
void order(vf::Sim& sim,uint32_t sequence,uint32_t id,int x,int z,vf::Order type=vf::Order::Move) {
    check(sim.submit({sim.tick(),sequence,sim.units()[id-1].player,type,{id},x,z}),"crowd command rejected");
}
void step(vf::Sim& sim,const std::string& name,std::ostream* trace) {
    const auto before=sim.units();
    sim.step();
    for (const auto& u:sim.units()) {
        const auto& old=before[u.id-1];
        const int64_t dx=u.x-old.x,dz=u.z-old.z;
        check(dx*dx+dz*dz<=1024,"crowd speed exceeded");
        for (const auto& r:vf::map_terrain(sim.map()))
            check(!enters(old.x,old.z,u.x,u.z,r.min_x-64,r.min_z-64,r.max_x+64,r.max_z+64),"crowd swept terrain collision");
        for (const auto& v:sim.units()) if (v.id>u.id && old.hp>0 && before[v.id-1].hp>0) {
            check(std::abs(u.x-v.x)>=128 || std::abs(u.z-v.z)>=128,"square crowd overlap");
            const auto& previous=before[v.id-1];
            check(!enters(int64_t(old.x)-previous.x,int64_t(old.z)-previous.z,
                int64_t(u.x)-v.x,int64_t(u.z)-v.z,-128,-128,128,128),"crowd relative swept overlap");
        }
        if (old.cooldown<=1 && u.cooldown==10)
            check(u.x==old.x && u.z==old.z,"firing unit moved later in its tick");
        if (trace) *trace<<name<<','<<sim.tick()<<','<<u.id<<','<<u.x<<','<<u.z<<','<<u.hp<<','
            <<static_cast<int>(u.order)<<','<<u.target_id<<','<<u.detour.size()<<','<<u.blocked_ticks<<','<<sim.state_hash()<<'\n';
    }
}
void stationary(const std::string& name,uint32_t count,std::ostream* trace) {
    vf::Sim sim(1,count);
    const auto initial=sim.units();
    order(sim,1,1,640,4300);
    for (int i=0;i<400;++i) step(sim,name,trace);
    check(sim.units()[0].x==640 && sim.units()[0].z==4300,"stationary blockers prevented arrival");
    for (size_t i=1;i<initial.size();++i)
        check(sim.units()[i].x==initial[i].x && sim.units()[i].z==initial[i].z,"stationary blocker was pushed");
}

void parked_ridge_turn() {
    for (uint32_t side:{0u,1u}) for (auto stance:{vf::Order::Move,vf::Order::AttackMove})
    for (auto parked:{vf::nav::Point{3776,2433},vf::nav::Point{3644,2368}}) {
        vf::Sim sim(42,2);
        const auto x=[&](int value) { return side?sim.width()*vf::kScale-value:value; };
        const uint32_t post=2*side+1, traveler=post+1;
        order(sim,1,post,x(parked.x),parked.z);
        order(sim,2,traveler,x(3008),1792);
        while (sim.tick()<150) step(sim,"parked_ridge_turn",nullptr);
        order(sim,3,traveler,x(5200),1792,stance);
        // The original manual bypass was issued at 300. The ordinary order
        // must reach the far side with the turn covered or a four-unit gap.
        while (sim.tick()<300) {
            step(sim,"parked_ridge_turn",nullptr);
            const auto& holder=sim.units()[post-1];
            const auto& mover=sim.units()[traveler-1];
            check(holder.x==x(parked.x) && holder.z==parked.z && holder.order==vf::Order::Stop,
                  "parked ridge turn displaced the blocker");
            check(mover.goal_x==x(5200) && mover.goal_z==1792 && mover.queue.empty(),
                  "ridge detour replaced the assigned goal");
        }
        const auto& mover=sim.units()[traveler-1];
        check(mover.x==x(5200) && mover.z==1792,"covered ridge turn prevented arrival");
        check(mover.order==(stance==vf::Order::Move?vf::Order::Stop:stance),
              "ridge detour changed the arrival stance");
    }
}

void swap(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,640,2688);
    order(sim,2,2,640,2432);
    for (int i=0;i<240;++i) step(sim,"opposing_swap",trace);
    check(sim.units()[0].x==640 && sim.units()[0].z==2688 &&
          sim.units()[1].x==640 && sim.units()[1].z==2432,"opposing swap permanently locked");
}

void opposing_walkers_at_passage() {
    // Simultaneous Move orders used to make the walkers replace their detours
    // toward the same side every 26 ticks. One tick's difference in departure
    // was enough to let one ordering pass and leave the other oscillating.
    constexpr int west_goal=5248,east_goal=27776,z=16512;
    for (int delay:{-2,-1,0,1,2}) {
        vf::Sim sim(42,1,vf::Map::Scale128);
        while (sim.tick()<1000) {
            if (sim.tick()==static_cast<uint32_t>(std::max(0,-delay))) order(sim,1,1,east_goal,z);
            if (sim.tick()==static_cast<uint32_t>(std::max(0,delay))) order(sim,1,2,west_goal,z);
            step(sim,"opposing_walkers_at_passage",nullptr);
            for (const auto& u:sim.units()) {
                check(u.hp==100 && u.target_id==0,"opposing Move acquired or damaged an enemy");
                if (sim.tick()>static_cast<uint32_t>(std::abs(delay))) {
                    check(u.goal_x==(u.player?west_goal:east_goal) && u.goal_z==z && u.queue.empty(),
                          "opposing detour changed the assigned goal");
                    if (u.order==vf::Order::Stop) check(u.x==u.goal_x && u.z==z,"opposing walker stopped short");
                }
            }
        }
        for (const auto& u:sim.units())
            check(u.order==vf::Order::Stop && u.x==u.goal_x && u.z==z,"opposing walkers failed to clear the passage");
    }
}

void three_walkers_at_passage_wall() {
    vf::Sim sim(42,2,vf::Map::Scale128);
    const std::array<vf::nav::Point,4> goals{{{4224,15744},{27776,15104},{5248,15232},{5248,14976}}};
    while (sim.tick()<1100) {
        if (sim.tick()==2) check(sim.submit({2,1,1,vf::Order::Move,{3,4},5248,15104}),"guest group Move rejected");
        if (sim.tick()==3) order(sim,1,2,27776,15104);
        step(sim,"three_walkers_at_passage_wall",nullptr);
        const auto& parked=sim.units()[0];
        check(parked.order==vf::Order::Stop && vf::nav::Point{parked.x,parked.z}==goals[0],
              "wall detour displaced a stopped walker");
        if (sim.tick()<=3) continue;
        for (size_t i=1;i<goals.size();++i) {
            const auto& u=sim.units()[i];
            check(vf::nav::Point{u.goal_x,u.goal_z}==goals[i] && u.queue.empty() && u.hp==100 &&
                  (u.order!=vf::Order::Move || !u.target_id),
                  "wall detour changed the order or combat state");
        }
    }
    for (size_t i=1;i<goals.size();++i) {
        const auto& u=sim.units()[i];
        check(u.order==vf::Order::Stop && vf::nav::Point{u.x,u.z}==goals[i],
              "three walkers failed to clear the passage wall");
    }
}

void three_walkers_circling_the_passage() {
    vf::Sim sim(42,2,vf::Map::Scale128);
    constexpr std::array<vf::nav::Point,4> goals{{{27776,15232},{27776,14976},{},{5248,15360}}};
    const auto parked_position=vf::nav::Point{sim.units()[2].x,sim.units()[2].z};
    while (sim.tick()<1100) {
        if (sim.tick()==2) check(sim.submit({2,1,0,vf::Order::Move,{1,2},27776,15104}),"host group Move rejected");
        if (sim.tick()==3) order(sim,1,4,5248,15360);
        step(sim,"three_walkers_circling_the_passage",nullptr);
        const auto& parked=sim.units()[2];
        check(parked.order==vf::Order::Stop && vf::nav::Point{parked.x,parked.z}==parked_position,
              "crossing wait displaced a stopped walker");
        if (sim.tick()<=3) continue;
        for (const size_t i:{0u,1u,3u}) {
            const auto& u=sim.units()[i];
            check(vf::nav::Point{u.goal_x,u.goal_z}==goals[i] && u.queue.empty() && u.hp==100,
                  "crossing wait changed the assigned slot or combat outcome");
            if (u.order==vf::Order::Stop)
                check(vf::nav::Point{u.x,u.z}==goals[i],"crossing walker stopped short");
            else
                check(u.order==vf::Order::Move && !u.target_id,"crossing wait altered an active Move");
        }
    }
    for (const size_t i:{0u,1u,3u}) {
        const auto& u=sim.units()[i];
        check(u.order==vf::Order::Stop && vf::nav::Point{u.x,u.z}==goals[i],
              "three walkers kept circling the passage");
    }
}

vf::Sim passage_orders(uint32_t count,uint32_t host_tick,uint32_t guest_tick) {
    vf::Sim sim(42,count,vf::Map::Scale128);
    for (uint8_t side=0;side<2;++side) {
        std::vector<uint32_t> ids;
        for (const auto& u:sim.units()) if (u.player==side) ids.push_back(u.id);
        check(sim.submit({side?guest_tick:host_tick,1,side,vf::Order::Move,ids,side?5248:27776,16512}),"group Move rejected");
    }
    while (sim.tick()<=std::max(host_tick,guest_tick)) step(sim,"opposing_groups",nullptr);
    return sim;
}

void interrupt_passing_lanes() {
    auto sim=passage_orders(19,1,0);
    order(sim,2,9,28000,17000,vf::Order::QueueMove);
    while (sim.tick()<800) {
        step(sim,"pair_approach",nullptr);
        const auto& a=sim.units()[8];
        const auto& b=sim.units()[27];
        if (a.x==16320 && a.z==16160 && b.x==16448 && b.z==16096) break;
    }
    check(sim.tick()<800,"opposing pair never started separating");
    const auto& a=sim.units()[8];
    check(a.goal_x==27264 && a.goal_z==16512 && a.queue.size()==1 &&
          a.queue.front().x==28000 && a.queue.front().z==17000,"passing replaced queued Move");
    for (const auto command:{vf::Order::Stop,vf::Order::Hold,vf::Order::Move}) {
        auto interrupted=sim;
        order(interrupted,3,9,a.x,a.z-32,command);
        for (int i=0;i<10;++i) {
            step(interrupted,"pair_cancel",nullptr);
            const auto& u=interrupted.units()[8];
            const bool redirected=command==vf::Order::Move;
            check(u.x==a.x && u.z==a.z-(redirected?32:0) && u.queue.empty() && u.detour.empty() &&
                  u.order==(redirected?vf::Order::Stop:command),"pair continued after replacement order");
        }
    }
    for (int i=0;i<9;++i) step(sim,"pair_pass",nullptr);
    check(a.x==16576 && a.z==16192 && a.queue.size()==1 && sim.units()[27].x==16192 &&
          sim.units()[27].z==16064,"opposing walkers did not pass in parallel");
}

void opposing_groups_at_passage(uint32_t count,uint32_t host_tick=0,uint32_t guest_tick=0,uint32_t reissue=0) {
    // Scale128's ordinary group orders leave seven of 26 walkers at the
    // wall when only single-obstacle maneuvers are available.
    // At 15 per side the same search window exceeds the rectangle cap.
    auto sim=passage_orders(count,host_tick,guest_tick);
    const auto assigned=sim.units();
    while (sim.tick()<2000) {
        if (reissue==sim.tick()) order(sim,2,2,assigned[1].goal_x,assigned[1].goal_z);
        step(sim,"opposing_groups",nullptr);
        for (const auto& u:sim.units()) {
            const auto& slot=assigned[u.id-1];
            check(u.goal_x==slot.goal_x && u.goal_z==slot.goal_z,"crossing reassigned a slot");
            const bool arrived=u.x==u.goal_x && u.z==u.goal_z;
            check(u.hp==100 && u.order==(arrived?vf::Order::Stop:vf::Order::Move),"crossing changed stance or health");
        }
    }
    for (const auto& u:sim.units())
        check(u.x==u.goal_x && u.z==u.goal_z,"opposing group failed to clear the wall");
}

void offset_face_orders() {
    auto sim=passage_orders(25,0,8);
    while (sim.tick()<911) step(sim,"offset_approach",nullptr);
    const auto& u=sim.units()[22];
    const auto& v=sim.units()[47];
    check(v.x-u.x==128 && u.z-v.z==73 && u.detour.empty(),"expected offset contact");
    for (auto command:{vf::Order::Stop,vf::Order::Hold}) {
        auto fixed=sim;
        order(fixed,2,v.id,v.x,v.z,command);
        for (int i=0;i<8;++i) {
            step(fixed,"fixed_face",nullptr);
            const auto& blocker=fixed.units()[47];
            check(blocker.x==v.x && blocker.z==v.z && blocker.order==command,"fixed blocker was moved");
        }
    }
    order(sim,2,u.id,28000,17000,vf::Order::QueueMove);
    step(sim,"offset_plan",nullptr);
    check(u.detour.size()==2 && u.detour.front()==vf::nav::Point{u.x,v.z+128} &&
          u.detour.back()==vf::nav::Point{v.x,v.z+128},"missing tangent turn and forward clearance");
    step(sim,"offset_first_step",nullptr);
    check(u.z-v.z==105,"lateral move did not take a normal step");
    for (auto command:{vf::Order::Stop,vf::Order::Hold,vf::Order::Move}) {
        auto cancel=sim;
        order(cancel,3,u.id,u.x,u.z+8,command);
        for (int i=0;i<4;++i) {
            step(cancel,"offset_cancel",nullptr);
            const auto& walker=cancel.units()[22];
            check(walker.detour.empty() && walker.queue.empty() && walker.x==u.x &&
                  walker.z==u.z+(command==vf::Order::Move?8:0) &&
                  walker.order==(command==vf::Order::Move?vf::Order::Stop:command),
                  "cancelled slide or queue continued");
        }
    }
    auto held=sim;
    order(held,2,v.id,v.x,v.z,vf::Order::Hold);
    while (held.tick()<918) step(held,"offset_forward",nullptr);
    check(held.units()[22].x==16574 && held.units()[22].z==15840 &&
          held.units()[47].x==v.x && held.units()[47].z==v.z,
          "clear tangent lane was not followed around a fixed opponent");
    // Without Hold the opponent moves into the forward leg during
    // the turn. The previous clearance check must not reserve that lane.
    while (sim.tick()<918) step(sim,"offset_recheck",nullptr);
    check(v.z==15872 && u.x==16446 && u.z==15840 && u.goal_x==27520 && u.goal_z==17024 &&
          u.queue.size()==1 && u.queue.front().x==28000 && u.queue.front().z==17000,
          "slide ignored new traffic or changed the Move queue");
}

void friendly_slot_orders() {
    auto sim=passage_orders(20,0,1);
    order(sim,2,17,27008,16256,vf::Order::QueueMove);
    // Walker 17 is facing west, boxed between 18 and two parked allies.
    // Its route has to start east. The two followers may move with it.
    while (sim.tick()<1200) {
        step(sim,"slot_approach",nullptr);
        const auto& u=sim.units()[16];
        if (u.x==27552 && u.z==16384 && !u.detour.empty()) break;
    }
    const auto& u=sim.units()[16];
    check(sim.tick()<1200 && u.goal_x==27264 && u.goal_z==16256 && u.queue.size()==1 &&
          u.queue.front().x==27008 && u.queue.front().z==16256,"slot detour lost queued leg");
    for (auto command:{vf::Order::Stop,vf::Order::Hold,vf::Order::Move}) {
        auto cancel=sim;
        order(cancel,3,17,u.x+32,u.z,command);
        for (int i=0;i<40;++i) {
            step(cancel,"slot_interrupt",nullptr);
            const auto& v=cancel.units()[16];
            const bool redirect=command==vf::Order::Move;
            check(v.x==u.x+(redirect?32:0) && v.z==u.z && v.queue.empty() && v.detour.empty() &&
                  v.order==(redirect?vf::Order::Stop:command),"slot detour ignored interruption");
        }
    }
    bool visited=false;
    while (sim.tick()<1300) {
        step(sim,"slot_queue",nullptr);
        visited|=u.x==27264 && u.z==16256;
        if (!visited) check(u.goal_x==27264 && u.goal_z==16256 && u.queue.size()==1,
                            "slot detour skipped original destination");
    }
    check(visited && u.order==vf::Order::Stop && u.x==27008 && u.z==16256 && u.queue.empty(),
          "queued Move did not finish after slot detour");
}

void slot_clearance_step() {
    auto sim=passage_orders(20,0,1);
    while (sim.tick()<1058) step(sim,"slot_clearance_setup",nullptr);
    const auto& mover=sim.units()[2];
    const auto& ally=sim.units()[16];
    check(mover.z-ally.z==128 && mover.goal_z-ally.z==127 && ally.move_wait>=vf::kTicksPerSecond,
          "expected one-coordinate obstruction of the final step");
    for (auto command:{vf::Order::Stop,vf::Order::Hold,vf::Order::QueueMove}) {
        auto blocked=sim;
        const bool queued=command==vf::Order::QueueMove;
        order(blocked,2,queued?3:17,27008,16256,command);
        step(blocked,"slot_clearance_denied",nullptr);
        const auto& other=blocked.units()[16];
        check(other.x==ally.x && other.z==ally.z && blocked.units()[2].order==vf::Order::Move,
              "yield displaced a fixed blocker or served an intermediate leg early");
    }
    order(sim,2,17,27008,16256,vf::Order::QueueMove);
    step(sim,"slot_clearance",nullptr);
    check(mover.order==vf::Order::Stop && mover.x==mover.goal_x && mover.z==mover.goal_z &&
          ally.x==27508 && ally.z==16384 && ally.goal_z==16256 && ally.queue.size()==1,
          "final step failed to preserve the yielding ally's orders");
}

void crossing_detours_at_rank_slots() {
    // With two walkers these ordinary orders produced a 26-tick cycle.
    // With four, staggering the middle pair also disrupted a third walker.
    struct Case { uint32_t count; int pitch,offset; std::array<int,4> slots; };
    constexpr std::array<Case,5> cases{{
        {2,192,0,{1,0}}, // Both detours were replaced on the same tick.
        {2,191,0,{1,0}}, // The second replacement trailed the first by one tick.
        {2,141,-16,{1,0}}, // Timing alone disrupted an ordinarily successful pass.
        {4,144,0,{3,2,1,0}},
        {3,129,0,{0,2,1}} // The last walker orbited a two-coordinate-wide opening.
    }};
    for (uint32_t side:{0u,1u}) for (const auto& [count,pitch,offset,slots]:cases) {
        vf::Sim sim(1,count);
        const int start_x=side?sim.width()*vf::kScale-640:640;
        const int goal_x=side?sim.width()*vf::kScale-2304:2304;
        const auto first=side*count+1;
        for (uint32_t i=0;i<count;++i) order(sim,i+1,first+i,start_x,2432+128*i);
        while (sim.tick()<160) step(sim,"crossing_detours",nullptr);
        for (uint32_t i=0;i<count;++i) {
            const auto& u=sim.units()[first+i-1];
            check(u.x==start_x && u.z==2432+128*int(i),"crossing detour setup failed");
            order(sim,count+i+1,first+i,goal_x,2432+offset+pitch*slots[i]);
        }
        std::array<bool,4> arrived{};
        // The assisted pair and trio controls both issued orders at tick 380.
        const uint32_t deadline=count==4?760:380;
        while (sim.tick()<deadline) {
            step(sim,"crossing_detours",nullptr);
            for (uint32_t i=0;i<count;++i) {
                const auto& u=sim.units()[first+i-1];
                check(u.goal_x==goal_x && u.goal_z==2432+offset+pitch*slots[i] && u.queue.empty(),
                      "crossing detour changed its assigned slot");
                const bool settled=u.order==vf::Order::Stop && u.x==u.goal_x && u.z==u.goal_z;
                check(!arrived[i] || settled,"crossing detour displaced a settled walker");
                arrived[i]=settled;
            }
        }
        check(std::all_of(arrived.begin(),arrived.begin()+count,[](bool at_slot) { return at_slot; }),
              "crossing detours failed to reach every slot");
    }
}
// These two trios approach disjoint openings. Each last mover used to see
// the other only because its bucket straddled the local planning window.
void independent_slot_approaches() {
    for (int separation:{768,1344}) for (uint32_t side:{0u,1u}) {
        vf::Sim sim(42,6);
        const auto orient=[&](int x) { return side?sim.width()*vf::kScale-x:x; };
        const uint32_t first=6*side+1;
        constexpr std::array<int,3> slots{0,2,1};
        const auto row=[separation](uint32_t i) { return 2560+int(i/3)*separation; };
        for (uint32_t i=0;i<6;++i)
            order(sim,i+1,first+i,orient(640),row(i)+128*int(i%3));
        while (sim.tick()<200) step(sim,"independent_slots",nullptr);
        for (uint32_t i=0;i<6;++i) {
            const auto& u=sim.units()[first+i-1];
            check(u.x==orient(640) && u.z==row(i)+128*int(i%3),"independent slot setup missed");
            order(sim,7+i,first+i,orient(2304),row(i)+129*slots[i%3]);
        }
        std::array<bool,6> settled{};
        // The manual control paused the distant mover at tick 380.
        while (sim.tick()<380) {
            step(sim,"independent_slots",nullptr);
            for (uint32_t i=0;i<6;++i) {
                const auto& u=sim.units()[first+i-1];
                check(u.goal_x==orient(2304) && u.goal_z==row(i)+129*slots[i%3] &&
                      u.queue.empty() && u.hp==100,"independent slot order or health changed");
                const bool arrived=u.order==vf::Order::Stop && u.x==u.goal_x && u.z==u.goal_z;
                check(!settled[i] || arrived,"independent slot displaced a settled walker");
                settled[i]=arrived;
            }
        }
        check(std::all_of(settled.begin(),settled.end(),[](bool arrived){ return arrived; }),
              "distant traffic prevented a narrow slot approach");
    }
}
void moving_blocker(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,640,3500);
    for (int i=0;i<200;++i) {
        if (i==12) order(sim,2,2,2300,2688);
        step(sim,"moving_blocker",trace);
    }
    check(sim.units()[0].x==640 && sim.units()[0].z==3500,"moving blocker prevented arrival");
    check(sim.units()[1].x==2300 && sim.units()[1].z==2688,"moving blocker failed arrival");
}
void stop_and_retarget(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,640,3500);
    for (int i=0;i<80 && sim.units()[0].x==640;++i) step(sim,"detour_stop_retarget",trace);
    check(sim.units()[0].x!=640,"stop fixture never entered a detour");
    const auto at=sim.units()[0];
    order(sim,2,1,0,0,vf::Order::Stop);
    for (int i=0;i<40;++i) {
        step(sim,"detour_stop_retarget",trace);
        check(sim.units()[0].x==at.x && sim.units()[0].z==at.z,"detour survived Stop");
    }
    order(sim,3,1,2101,2117);
    for (int i=0;i<200;++i) step(sim,"detour_stop_retarget",trace);
    check(sim.units()[0].x==2101 && sim.units()[0].z==2117,"detour retained obsolete target");
}
void occupied_goal(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,640,2688);
    for (int i=0;i<160;++i) step(sim,"occupied_goal",trace);
    check(sim.units()[0].order==vf::Order::Move,"occupied goal reported arrival");
    check(sim.units()[1].x==640 && sim.units()[1].z==2688,"occupied goal moved its blocker");
    order(sim,2,2,2100,2688);
    for (int i=0;i<200;++i) step(sim,"occupied_goal",trace);
    check(sim.units()[0].x==640 && sim.units()[0].z==2688,"cleared goal remained unreachable");
}
void moving_attack_target(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,0,0,vf::Order::Hold);
    order(sim,2,2,900,2432);
    order(sim,1,3,2150,2530);
    for (int i=0;i<250;++i) step(sim,"moving_attack_target",trace);
    check(sim.units()[0].x==640 && sim.units()[1].x==900 && sim.units()[2].x==2150 &&
          sim.units()[2].z==2530,"moving-target fixture setup failed");
    order(sim,3,1,2150,3800,vf::Order::AttackMove);
    order(sim,2,3,2150,3800);
    bool detoured=false;
    for (int i=0;i<25;++i) {
        const auto enemy=sim.units()[2];
        step(sim,"moving_attack_target",trace);
        if (!sim.units()[0].detour.empty() && sim.units()[0].target_id==3 &&
            (enemy.x!=sim.units()[2].x || enemy.z!=sim.units()[2].z)) detoured=true;
    }
    check(detoured,"moving combat target continually invalidated avoidance");
}

void short_disjoint(std::ostream* trace) {
    vf::Sim sim(1,2);
    order(sim,1,1,1024,2560);
    order(sim,2,2,1624,2560);
    for (int i=0;i<200;++i) step(sim,"short_disjoint",trace);
    check(sim.units()[0].x==1024 && sim.units()[0].z==2560 &&
        sim.units()[1].x==1624 && sim.units()[1].z==2560,"disjoint setup failed");
    order(sim,3,1,1124,2560);
    order(sim,4,2,1524,2560);
    for (int i=0;i<40;++i) {
        const auto before=sim.units();
        step(sim,"short_disjoint",trace);
        check(sim.units()[0].z==2560 && sim.units()[1].z==2560,"disjoint short journeys diverted sideways");
        check(sim.units()[0].x>=before[0].x && sim.units()[1].x<=before[1].x,"disjoint short journeys moved backward");
    }
    check(sim.units()[0].x==1124 && sim.units()[1].x==1524,"disjoint short goals not reached");
}

void firing_then_target_leaves(std::ostream* trace) {
    vf::Sim sim(1,1);
    uint32_t sequences[2]{1,1};
    order(sim,sequences[0]++,1,1024,2560);
    order(sim,sequences[1]++,2,1792,2560);
    // Interrupt at first contact, before the shooter's first in-range tick.
    for (int i=0;i<250 && sim.units()[1].x!=1792;++i)
        step(sim,"firing_then_target_leaves",trace);
    check(sim.units()[0].x==1024 && sim.units()[0].z==2560 && sim.units()[1].x==1792 && sim.units()[1].z==2560 &&
        sim.units()[0].hp==100 && sim.units()[1].hp==100 && sim.units()[0].cooldown==0,
        "firing departure setup failed");
    const auto shooter=sim.units()[0];
    order(sim,sequences[0]++,1,2304,2560,vf::Order::AttackMove);
    order(sim,sequences[1]++,2,2200,2560);
    step(sim,"firing_then_target_leaves",trace);
    check(sim.units()[1].hp==92 && sim.units()[0].cooldown==10 && sim.units()[0].target_id==2,
        "departure fixture did not fire before target moved");
    check(sim.units()[1].x>1792 && sim.units()[0].x==shooter.x && sim.units()[0].z==shooter.z,
        "shooter yielded after firing as target left range");
}

void opposed_pause_retarget(vf::Order pause,const std::string& name,std::ostream* trace) {
    vf::Sim sim(1,2);
    check(sim.submit({0,1,0,vf::Order::Move,{1,2},7000,3000}),"first crossing order rejected");
    check(sim.submit({0,1,1,vf::Order::Move,{3,4},1000,3000}),"opposed crossing order rejected");
    for (int i=0;i<80;++i) step(sim,name,trace);
    check(sim.units()[0].order==vf::Order::Move,"pause fixture already arrived");
    const auto stopped=sim.units()[0];
    order(sim,2,1,0,0,pause);
    for (int i=0;i<40;++i) {
        step(sim,name,trace);
        check(sim.units()[0].x==stopped.x && sim.units()[0].z==stopped.z && sim.units()[0].order==pause,
            "opposed traffic displaced explicit Stop/Hold");
    }
    order(sim,3,1,1301,2107);
    for (int i=0;i<300;++i) {
        step(sim,name,trace);
        check(sim.units()[0].goal_x==1301 && sim.units()[0].goal_z==2107,"recovery replaced retarget goal");
    }
    check(sim.units()[0].x==1301 && sim.units()[0].z==2107 && sim.units()[0].order==vf::Order::Stop,
        "retarget retained obsolete crossing route");
}

void outer_channel_prefix(std::ostream* trace) {
    vf::Sim sim(1,2);
    const int z[4]{400,600,400,600};
    for (uint32_t id=1;id<=4;++id) order(sim,(id-1)%2+1,id,id<=2?1200:6800,z[id-1]);
    for (int i=0;i<200;++i) step(sim,"outer_channel_prefix",trace);
    for (const auto& u:sim.units())
        check(u.x==(u.id<=2?1200:6800) && u.z==z[u.id-1],"outer channel setup failed");
    for (uint32_t id=1;id<=4;++id) order(sim,(id-1)%2+3,id,id<=2?6800:1200,z[id-1]);
    for (int i=0;i<80;++i) {
        step(sim,"outer_channel_prefix",trace);
        for (const auto& u:sim.units()) {
            check(u.z<=704,"outer channel route diverted into central portal");
            if (i<40) check(u.z==z[u.id-1],"distant outer-channel journeys diverted prematurely");
        }
    }
    // Prefix eligibility only. This does not claim completion after contact.
}

void follower_chain(int direction,const std::string& name,std::ostream* trace) {
    vf::Sim sim(1,6);
    for (uint32_t id=1;id<=6;++id) order(sim,id,id,640,2432+128*(id-1));
    for (int i=0;i<160;++i) step(sim,name,trace);
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==640 && u.z==2432+128*static_cast<int>(u.id-1),"follower chain setup failed");
    for (uint32_t id=1;id<=6;++id)
        order(sim,6+id,id,640,2432+128*static_cast<int>(id-1)+direction*512);
    bool synchronized=true;
    for (int i=1;i<=16;++i) {
        step(sim,name,trace);
        for (const auto& u:sim.units()) if (u.id<=6) {
            const int start=2432+128*static_cast<int>(u.id-1);
            check(u.goal_x==640 && u.goal_z==start+direction*512,"follower chain goal replaced");
            synchronized &= u.x==640 && u.z==start+direction*32*i;
        }
    }
    // Equal velocities keep every tangent pair separated for the full tick.
    // There is no obstacle, turn, merge or occupied destination requiring a
    // stop. Keep the complete failed ledger when this desired behavior fails.
    check(synchronized,"unobstructed tangent followers stopped or diverted");
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.order==vf::Order::Stop,"follower chain did not finish exactly");
}

void goal_redistribution(std::ostream* trace) {
    vf::Sim sim(1,6);
    for (uint32_t id=1;id<=6;++id) order(sim,id,id,640,2432+128*(id-1));
    for (int i=0;i<160;++i) step(sim,"goal_redistribution",trace);
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==640 && u.z==2432+128*static_cast<int>(u.id-1),"redistribution setup failed");
    for (uint32_t id=1;id<=6;++id) order(sim,6+id,id,2304,2432+128*(6-id));
    for (int i=0;i<600;++i) {
        step(sim,"goal_redistribution",trace);
        for (const auto& u:sim.units()) if (u.id<=6)
            check(u.goal_x==2304 && u.goal_z==2432+128*static_cast<int>(6-u.id),"redistribution goal replaced");
    }
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==u.goal_x && u.z==u.goal_z && u.order==vf::Order::Stop,"same-stream reversed goals remained locked");
}

uint32_t enter_tangent_gap(uint32_t side) {
    // The two expanded post footprints touch along the goal's z coordinate.
    // A valid final approach remains on that boundary.
    vf::Sim sim(42,3);
    const auto orient=[&](vf::nav::Point p) { return vf::nav::Point{side?sim.width()*vf::kScale-p.x:p.x,p.z}; };
    const uint32_t mover=3*side+2;
    const auto first=orient({2304,2816}),second=orient({2304,3072}),goal=orient({2304,2944});
    uint32_t sequence=0;
    const auto place=[&](uint32_t id,vf::nav::Point point) {
        const auto& unit=sim.units()[id-1];
        order(sim,++sequence,id,point.x,point.z);
        const auto start=sim.tick();
        do { step(sim,"tangent_gap",nullptr); } while (unit.order!=vf::Order::Stop && sim.tick()-start<400);
        check(vf::nav::Point{unit.x,unit.z}==point,"tangent gap setup missed its post");
        order(sim,++sequence,id,0,0,vf::Order::Hold);
    };
    place(mover,orient({2448,2928}));
    place(mover-1,first);
    place(mover+1,second);
    const auto launch=sim.tick();
    order(sim,++sequence,mover,goal.x,goal.z);
    const auto& actor=sim.units()[mover-1];
    do {
        step(sim,"tangent_gap",nullptr);
        const auto& a=sim.units()[mover-2];
        const auto& b=sim.units()[mover];
        check(a.order==vf::Order::Hold && b.order==vf::Order::Hold &&
              vf::nav::Point{a.x,a.z}==first && vf::nav::Point{b.x,b.z}==second,"tangent gap displaced a post");
        check(vf::nav::Point{actor.goal_x,actor.goal_z}==goal,"tangent gap changed assigned goal");
    } while (actor.order!=vf::Order::Stop && sim.tick()-launch<64);
    check(actor.order==vf::Order::Stop && vf::nav::Point{actor.x,actor.z}==goal,"walker orbited the held posts");
    return sim.tick()-launch;
}

void simultaneous_gap_requests() {
    // Each trio has the same tight approach as tangent_gap, in a separate
    // arena. Keep reissuing the first sixteen movers' orders as soon as a
    // search has run, so low IDs compete with the original waiting requests.
    constexpr unsigned groups_per_side=24;
    vf::Sim sim(42,3*groups_per_side,vf::Map::Scale128);
    auto& units=const_cast<std::vector<vf::Unit>&>(sim.units());
    std::array<vf::nav::Point,2*groups_per_side> goals;
    std::array<unsigned,2*groups_per_side> first_service{};
    std::array<uint32_t,2> sequence{};
    for (unsigned g=0;g<goals.size();++g) {
        const unsigned index=g%groups_per_side;
        const int x=(g<groups_per_side?1800:21000)+int(index%4)*2000;
        const int z=1800+int(index/4)*2000;
        goals[g]={x,z};
        for (unsigned post=0;post<3;++post) {
            auto& u=units[3*g+post];
            u.x=u.goal_x=u.next_x=post==1?x+144:x;
            u.z=u.goal_z=u.next_z=z+(post==0?-128:post==2?128:-16);
            order(sim,++sequence[u.player],u.id,x,z,post==1?vf::Order::Move:vf::Order::Hold);
        }
    }
    for (unsigned t=1;t<=14;++t) {
        step(sim,"simultaneous_gap_requests",nullptr);
        unsigned serviced=0;
        for (unsigned g=0;g<goals.size();++g) {
            const auto& u=units[3*g+1];
            // A new route installed at the blocked start is observable one
            // tick before it moves. Later steps along that route do not count.
            if (u.x==goals[g].x+144 && u.z==goals[g].z-16 &&
                !u.detour.empty() && u.detour.back()==goals[g]) {
                ++serviced;
                if (!first_service[g]) first_service[g]=t;
                if (g<16 && t<=7) order(sim,++sequence[u.player],u.id,goals[g].x,goals[g].z);
            }
        }
        check(serviced<=8,"exceeded eight simultaneous group searches");
        if (t>=2 && t<=7) check(serviced==8,"unused group search capacity with waiting movers");
    }
    for (unsigned g=0;g<goals.size();++g) {
        const auto goal=goals[g];
        const auto& a=units[3*g]; const auto& mover=units[3*g+1]; const auto& b=units[3*g+2];
        check(first_service[g]==2+g/8,"an older request lost its turn to a retry");
        check(mover.order==vf::Order::Stop && vf::nav::Point{mover.x,mover.z}==goal,"deferred mover missed exact arrival");
        check(a.order==vf::Order::Hold && b.order==vf::Order::Hold &&
              a.x==goal.x && a.z==goal.z-128 && b.x==goal.x && b.z==goal.z+128,"group search displaced a post");
    }
}

void passing_units_at_rank_slots() {
    // An immediate group search can block a neighbor which is still filing
    // into its rank. These four ordinary Move sequences regressed when the
    // search schedule for quiet gaps was applied unchanged in moving traffic.
    struct Case { uint32_t side; std::array<int,6> slots; uint32_t deadline=760; };
    const std::array<Case,12> cases{{
        {0,{0,3,4,5,2,1}}, {0,{4,5,1,0,3,2}},
        {1,{4,0,1,5,3,2}}, {1,{4,3,5,1,0,2}},
        // Three walkers used to wait forever. The old recordings needed a
        // manual Hold at tick 380. Both plain Move streams must finish first.
        {0,{1,2,0,4,3,5},380}, {1,{1,2,0,4,3,5},380},
        // A premature yield while neighbors were passing stranded two walkers.
        {0,{3,1,4,5,2,0},380},
        // Identical 32-unit displacements made two unfinished walkers
        // repeat an 84-tick cycle throughout a 4,000-tick replay.
        {0,{2,0,3,5,4,1},760},
        // Delaying two blocked walkers while a third approached lost three slots.
        {0,{3,2,4,5,0,1}}, {1,{3,2,4,5,0,1}},
        // Ignoring a passing neighbor based only on its current position lost two slots.
        {0,{2,5,1,4,3,0}}, {1,{2,5,1,4,3,0}}
    }};
    for (const auto& c:cases) {
        vf::Sim sim(1,6);
        const auto orient=[&](int x) { return c.side?sim.width()*vf::kScale-x:x; };
        const auto first=1+6*c.side;
        for (uint32_t i=0;i<6;++i) order(sim,i+1,first+i,orient(640),2432+128*i);
        while (sim.tick()<160) step(sim,"rank_slots",nullptr);
        for (uint32_t i=0;i<6;++i) {
            const auto& u=sim.units()[first+i-1];
            check(u.x==orient(640) && u.z==2432+128*int(i),"rank setup missed a slot");
            order(sim,7+i,first+i,orient(2304),2432+128*c.slots[i]);
        }
        unsigned arrived=0;
        std::array<bool,6> settled{};
        while (arrived<6 && sim.tick()<c.deadline) {
            step(sim,"rank_slots",nullptr);
            arrived=0;
            for (uint32_t i=0;i<6;++i) {
                const auto& u=sim.units()[first+i-1];
                check(u.goal_x==orient(2304) && u.goal_z==2432+128*c.slots[i] && u.queue.empty(),
                      "rank recovery replaced or queued a goal");
                const bool at_slot=u.order==vf::Order::Stop && u.x==u.goal_x && u.z==u.goal_z;
                check(!settled[i] || at_slot,"rank recovery displaced a finished walker");
                settled[i]=at_slot;
                if (at_slot) ++arrived;
            }
        }
        check(arrived==6,"rank movement failed to settle every walker");
    }
}

void blocked_convoy(vf::Order pause,const std::string& name,std::ostream* trace) {
    vf::Sim sim(1,6);
    for (uint32_t id=1;id<=6;++id) order(sim,id,id,640,2432+128*(id-1));
    for (int i=0;i<160;++i) step(sim,name,trace);
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==640 && u.z==2432+128*static_cast<int>(u.id-1),"blocked convoy setup failed");
    for (uint32_t id=1;id<=5;++id) order(sim,6+id,id,640,2944+128*(id-1));
    order(sim,12,6,0,0,pause);
    for (int i=0;i<8;++i) {
        step(sim,name,trace);
        check(sim.units()[5].x==640 && sim.units()[5].z==3072 && sim.units()[5].order==pause,
            "blocked convoy displaced stationary leader");
        for (const auto& u:sim.units()) if (u.id<=5) {
            check(u.goal_x==640 && u.goal_z==2944+128*static_cast<int>(u.id-1),"blocked convoy goal replaced");
            if (i==0) check(u.x==640 && u.z==2432+128*static_cast<int>(u.id-1),
                "blocked convoy partially committed failed dependency");
        }
    }
    // Later local detours are allowed. This is rollback/immutability coverage,
    // not eventual progress through a permanently occupied destination.
}

void convoy_retarget(std::ostream* trace) {
    vf::Sim sim(1,6);
    for (uint32_t id=1;id<=6;++id) order(sim,id,id,640,2432+128*(id-1));
    for (int i=0;i<160;++i) step(sim,"convoy_retarget",trace);
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==640 && u.z==2432+128*static_cast<int>(u.id-1),"retarget convoy setup failed");
    for (uint32_t id=1;id<=6;++id) order(sim,6+id,id,640,2944+128*(id-1));
    for (int i=0;i<4;++i) step(sim,"convoy_retarget",trace);
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==640 && u.z==2560+128*static_cast<int>(u.id-1),"retarget convoy never advanced together");
    order(sim,13,3,1901,2816);
    for (int i=0;i<200;++i) {
        step(sim,"convoy_retarget",trace);
        if (i==0) check(sim.units()[2].x>640 && sim.units()[2].z==2816,"retarget convoy followed obsolete direction");
        for (const auto& u:sim.units()) if (u.id<=6)
            check(u.goal_x==(u.id==3?1901:640) && u.goal_z==(u.id==3?2816:2944+128*static_cast<int>(u.id-1)),
                "retarget convoy goal replaced");
    }
    for (const auto& u:sim.units()) if (u.id<=6)
        check(u.x==u.goal_x && u.z==u.goal_z && u.order==vf::Order::Stop,"retarget convoy failed exact arrival");
}
}
int main(int argc,char** argv) {
    std::ofstream trace;
    bool redistribution=false;
    const char* trace_path=nullptr;
    for (int i=1;i<argc;++i) {
        const std::string argument=argv[i];
        if (argument=="--cooperative") {} // Retained compatibility; coverage is now mandatory.
        else if (argument=="--redistribution") redistribution=true;
        else if (argument.starts_with("--") || trace_path) return 2;
        else trace_path=argv[i];
    }
    if (trace_path) { trace.open(trace_path); if (!trace) return 2; trace<<"case,tick,id,x,z,hp,order,target_id,detour_count,blocked_ticks,hash\n"; }
    auto* out=trace.is_open()? &trace:nullptr;
    int failed=0;
    const auto run=[&](const char* name,auto test) {
        try { test(); std::cout<<"PASS "<<name<<'\n'; }
        catch (const std::exception& e) { ++failed; std::cerr<<"FAIL "<<name<<": "<<e.what()<<'\n'; }
    };
    run("swept_oracle",[&] {
        check(enters(128,112,112,128,-128,-128,128,128),"swept oracle missed corner crossing");
        check(!enters(128,112,128,144,-128,-128,128,128),"swept oracle rejected tangent");
        check(enters(0,0,0,0,-128,-128,128,128),"swept oracle missed stationary overlap");
    });
    run("stationary_blocker",[&] { stationary("stationary_blocker",2,out); });
    run("stationary_chain",[&] { stationary("stationary_chain",6,out); });
    run("parked_ridge_turn",parked_ridge_turn);
    run("opposing_swap",[&] { swap(out); });
    run("opposing_walkers_at_passage",opposing_walkers_at_passage);
    run("three_walkers_at_passage_wall",three_walkers_at_passage_wall);
    run("three_walkers_circling_the_passage",three_walkers_circling_the_passage);
    run("opposing_groups_at_passage",[] { opposing_groups_at_passage(13); });
    run("dense_groups_at_passage",[] { opposing_groups_at_passage(15); });
    run("stale_turn_at_passage",[] { opposing_groups_at_passage(20,0,2); });
    run("compact_window_at_passage",[] { opposing_groups_at_passage(18,0,1); });
    run("return_through_settled_ranks",[] { opposing_groups_at_passage(24,8,0); });
    run("forward_window_at_passage",[] { opposing_groups_at_passage(25); });
    run("opposing_face_at_passage",[] { opposing_groups_at_passage(25,2,0); });
    run("offset_face_at_passage",[] { opposing_groups_at_passage(25,0,8); });
    run("offset_face_orders",offset_face_orders);
    run("approaching_face_at_passage",[] { opposing_groups_at_passage(28,1,0); });
    run("shifted_stagger_at_passage",[] { opposing_groups_at_passage(20,20,22); });
    run("host_late_contact",[] { opposing_groups_at_passage(19,1,0); });
    run("guest_late_contact",[] { opposing_groups_at_passage(24,0,1); });
    run("host_two_ticks_late",[] { opposing_groups_at_passage(24,2,0); });
    run("guest_two_ticks_late",[] { opposing_groups_at_passage(24,0,2); });
    run("friendly_slot_standoff",[] { opposing_groups_at_passage(20,0,1); });
    run("friendly_slot_orders",friendly_slot_orders);
    run("slot_clearance_step",slot_clearance_step);
    run("recover_formed_slot_block",[] { opposing_groups_at_passage(20,0,1,1077); });
    run("finish_circling_slot",[] { opposing_groups_at_passage(20,0,1,1075); });
    run("interrupt_passing_lanes",interrupt_passing_lanes);
    run("crossing_detours_at_rank_slots",crossing_detours_at_rank_slots);
    run("independent_slot_approaches",independent_slot_approaches);
    run("moving_blocker",[&] { moving_blocker(out); });
    run("detour_stop_retarget",[&] { stop_and_retarget(out); });
    run("occupied_goal",[&] { occupied_goal(out); });
    run("moving_attack_target",[&] { moving_attack_target(out); });
    run("short_disjoint",[&] { short_disjoint(out); });
    run("firing_then_target_leaves",[&] { firing_then_target_leaves(out); });
    run("opposed_stop_retarget",[&] { opposed_pause_retarget(vf::Order::Stop,"opposed_stop_retarget",out); });
    run("opposed_hold_retarget",[&] { opposed_pause_retarget(vf::Order::Hold,"opposed_hold_retarget",out); });
    run("outer_channel_prefix",[&] { outer_channel_prefix(out); });
    run("follower_chain_forward",[&] { follower_chain(1,"follower_chain_forward",out); });
    run("follower_chain_reverse",[&] { follower_chain(-1,"follower_chain_reverse",out); });
    run("convoy_stop",[&] { blocked_convoy(vf::Order::Stop,"convoy_stop",out); });
    run("convoy_hold",[&] { blocked_convoy(vf::Order::Hold,"convoy_hold",out); });
    run("convoy_retarget",[&] { convoy_retarget(out); });
    // Always exercise the reversed destinations in CTest. Preserve the
    // regular trace schema for callers which request the smaller ledger.
    if (redistribution || !out) run("goal_redistribution",[&] { goal_redistribution(out); });
    run("tangent_gap",[] {
        const auto travel=enter_tangent_gap(0);
        check(enter_tangent_gap(1)==travel,"mirrored tangent gap timings differed");
    });
    run("simultaneous_gap_requests",simultaneous_gap_requests);
    run("passing_units_at_rank_slots",passing_units_at_rank_slots);
    return failed?1:0;
}
