#include "voidfront_sim.hpp"
#include <algorithm>
#include <array>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
using namespace vf;
namespace {
void check(bool ok,const char* message) { if (!ok) throw std::runtime_error(message); }
Command command(const Sim& s,uint32_t sequence,Order order,std::vector<uint32_t> units,int x=0,int z=0) { return {s.tick(),sequence,0,order,std::move(units),x,z}; }
int total(const Sim& s) {
    int result=s.salvage(0)+s.salvage(1)+s.flux(0)+s.flux(1);
    for (const auto& d:s.deposits()) result+=d.remaining;
    for (const auto& u:s.units()) result+=u.cargo;
    for (const auto& b:s.structures()) if (b.kind==StructureKind::Foundry) result+=kFoundryCost;
    return result;
}
void gather(Sim& s,uint32_t sequence=1,std::vector<uint32_t> workers={1,2,3}) {
    const auto d=s.deposits()[0];
    check(s.submit(command(s,sequence,Order::Gather,std::move(workers),d.x,d.z)),"gather submit");
}
void step(Sim& s,int count) { for (int i=0;i<count;++i) s.step(); }
void funded(Sim& s) {
    gather(s); step(s,4000);
    check(s.salvage(0)>=kFoundryCost,"workers did not return enough salvage");
    check(total(s)==6000,"mining failed conservation");
    check(s.submit(command(s,2,Order::Stop,{1,2,3})),"stop workers"); s.step();
}
nav::Point site(const Sim& s) {
    for (int z=3;z<21;++z) for (int x=3;x<14;++x) if (s.can_build(0,x*kScale+128,z*kScale+128)) return {x*kScale+128,z*kScale+128};
    throw std::runtime_error("no valid construction site");
}
void validation() {
    Sim s(42,6,Map::Economy);
    check(s.units().size()==6 && s.structures().size()==2 && s.deposits().size()==4,"initial economy entities");
    check(s.width()==64 && s.height()==48 && s.salvage(0)==0,"initial economy map/resources");
    auto c=command(s,1,Order::Gather,{4},s.deposits()[0].x,s.deposits()[0].z);
    check(!s.submit(c),"foreign gather accepted");
    c.units={1}; auto bytes=serialize_command(c); Command decoded;
    check(deserialize_command(bytes,decoded) && decoded.order==Order::Gather,"economy wire roundtrip");
    check(s.submit(c),"own gather accepted"); s.step(); check(!s.submit(c),"stale economy input accepted");
    const auto p=site(s);
    check(s.submit(command(s,2,Order::Build,{2},p.x,p.z)),"future semantic failure rejected at submit"); s.step();
    check(s.command_result(0)==CommandResult::InsufficientSalvage && s.structures().size()==2 && s.salvage(0)==0,"unfunded build changed state");
    check(!s.can_build(0,s.structures()[0].x,s.structures()[0].z),"anchor overlap accepted");
    check(!s.can_build(0,s.deposits()[0].x,s.deposits()[0].z),"deposit overlap accepted");
    check(!s.can_build(0,16*kScale,5*kScale),"terrain overlap accepted");
    check(!s.can_build(0,27*kScale,18*kScale),"enemy anchor linkage accepted");
    check(!s.can_build(0,0,0),"edge placement accepted");
    // Structures keep a two-cell worker lane: centers 3 cells from the anchor leave a one-cell gap.
    check(!s.can_build(0,s.structures()[0].x+3*kScale,s.structures()[0].z),"one-cell structure gap accepted");
    check(s.can_build(0,s.structures()[0].x+4*kScale,s.structures()[0].z),"two-cell structure gap rejected");
}
void interruption_and_depletion() {
    Sim s(42,3,Map::Economy); gather(s,1,{1});
    for (int i=0;i<500 && s.units()[0].cargo<3;++i) s.step();
    check(s.units()[0].cargo>0,"worker never extracted");
    const auto cargo=s.units()[0].cargo;
    check(s.submit(command(s,2,Order::Stop,{1})),"stop mining submit"); step(s,30);
    check(s.units()[0].cargo==cargo && s.salvage(0)==0,"stop discarded/deposited cargo");
    check(s.submit(command(s,3,Order::ReturnCargo,{1})),"explicit return submit"); step(s,500);
    check(s.units()[0].cargo==0 && s.salvage(0)==cargo && s.units()[0].order==Order::Stop,"explicit return did not terminate");
    check(total(s)==6000,"interruption conservation");
    // A small remaining reserve isolates competing final extraction without a long economic run.
    auto& deposits=const_cast<std::vector<Deposit>&>(s.deposits()); deposits[0].remaining=7;
    const int baseline=total(s); gather(s,4); step(s,1500);
    check(s.deposits()[0].remaining==0,"deposit did not deplete");
    check(total(s)==baseline,"simultaneous final extraction created salvage");
    check(std::all_of(s.units().begin(),s.units().begin()+3,[](const Unit& u){return u.cargo==0 && u.order==Order::Stop;}),"depleted workers did not return and stop");
}
void join_working_miners() {
    Sim group(42,3,Map::Economy);
    gather(group);
    step(group,480);
    check(group.submit(command(group,2,Order::TrainWorker,{1})),"join fixture worker purchase rejected");
    step(group,230);
    check(group.units().size()==7 && group.units().back().kind==UnitKind::Worker,"join fixture recruit missing");
    auto alone=group;
    auto reissue=group;
    auto switched=group;
    const auto cargo=reissue.units()[1].cargo;
    check(reissue.units()[1].work_ticks>1,"join fixture lacks active extraction");
    gather(reissue,3);
    reissue.step();
    check(reissue.units()[1].work_ticks==1 && reissue.units()[1].cargo==cargo,"explicit group reissue did not restart extraction");
    gather(group,3,{1,2,3,7});
    gather(alone,3,{7});
    std::array<int,4> payments{};
    constexpr std::array<uint32_t,4> ids{1,2,3,7};
    for (int i=0;i<1200;++i) {
        std::array<int,4> before{};
        for (size_t j=0;j<ids.size();++j) before[j]=group.units()[ids[j]-1].cargo;
        group.step(); alone.step();
        check(group.state_hash()==alone.state_hash(),"joining a recruit interrupted existing miners");
        for (size_t j=0;j<ids.size();++j) if (group.units()[ids[j]-1].cargo<before[j]) ++payments[j];
    }
    check(*std::min_element(payments.begin(),payments.end())>=2,"joined workers did not all keep delivering");

    const auto flux=switched.deposits()[2];
    check(switched.submit(command(switched,3,Order::Gather,{1},flux.x,flux.z)),"first flux assignment rejected");
    check(switched.submit(command(switched,4,Order::QueueMove,{3},2304,3072)) &&
          switched.submit(command(switched,5,Order::QueueMove,{3},2560,3072)),"queued worker setup rejected");
    switched.step();
    check(switched.units()[0].returning && switched.units()[1].cargo>0 && switched.units()[2].queue.size()==1,
          "retarget fixture needs mixed cargo and a queued mover");
    auto only_switchers=switched;
    check(switched.submit(command(switched,6,Order::Gather,{1,2,3},flux.x,flux.z)) &&
          only_switchers.submit(command(only_switchers,6,Order::Gather,{2,3},flux.x,flux.z)),"group flux retarget rejected");
    switched.step(); only_switchers.step();
    check(switched.state_hash()==only_switchers.state_hash() && switched.units()[1].resource_id==flux.id &&
          switched.units()[1].returning && switched.units()[2].resource_id==flux.id && switched.units()[2].queue.empty(),
          "joining flux lost the incumbent return, mixed cargo or Gather's queue replacement");
}
std::array<int,4> sustained_recruit_payments(uint8_t player,uint32_t purchase,uint32_t assign) {
    Sim sim(42,3,Map::Economy);
    const auto& field=sim.deposits()[player];
    const uint32_t first=1+3*player;
    const auto& anchor=sim.structures()[player];
    check(sim.submit({0,1,player,Order::Gather,{first,first+1,first+2},field.x,field.z}),"opening Gather rejected");
    step(sim,purchase);
    check(sim.submit({sim.tick(),2,player,Order::TrainWorker,{anchor.id}}),"opening recruit purchase rejected");
    step(sim,assign-purchase);
    check(sim.units().size()==7 && sim.units().back().player==player,"opening recruit missing");
    const std::array<uint32_t,4> ids{first,first+1,first+2,sim.units().back().id};
    check(sim.submit({sim.tick(),3,player,Order::Gather,{ids.back()},field.x,field.z}),"opening recruit Gather rejected");
    std::array<int,4> payments{};
    for (int t=0;t<2000;++t) {
        std::array<int,4> before{};
        for (size_t i=0;i<ids.size();++i) before[i]=sim.units()[ids[i]-1].cargo;
        const int bank=sim.salvage(player);
        sim.step();
        int income=0;
        for (size_t i=0;i<ids.size();++i) {
            const auto& miner=sim.units()[ids[i]-1];
            if (miner.cargo>=before[i]) continue;
            check(before[i]==kCargoCapacity && miner.cargo==0,"incomplete load in sustained recruit return");
            income+=before[i];
            if (t>=1200) ++payments[i];
        }
        check(sim.salvage(player)==bank+income,"recruit delivery missing from anchor");
    }
    return payments;
}
std::vector<uint32_t> recruit_miners(Sim& sim,uint8_t player,
        std::initializer_list<std::pair<uint32_t,uint32_t>> purchase_and_join_ticks) {
    const auto& field=sim.deposits()[player];
    const uint32_t first=1+3*player;
    const auto anchor=sim.structures()[player].id;
    std::vector<uint32_t> crew{first,first+1,first+2};
    uint32_t sequence=0;
    const auto assign=[&] {
        check(sim.submit({sim.tick(),++sequence,player,Order::Gather,crew,field.x,field.z}),
              "crew Gather rejected");
    };
    assign();
    for (const auto [purchase,join]:purchase_and_join_ticks) {
        step(sim,purchase-sim.tick());
        check(sim.submit({sim.tick(),++sequence,player,Order::TrainWorker,{anchor}}),"crew purchase rejected");
        step(sim,join-purchase);
        const auto& recruit=sim.units().back();
        check(recruit.player==player && recruit.id==crew.size()+4,"crew recruit missing");
        crew.push_back(recruit.id);
        assign();
    }
    return crew;
}
std::array<std::vector<uint32_t>,5> five_miner_deliveries(uint8_t player,uint32_t second_purchase,uint32_t second_join) {
    Sim sim(42,3,Map::Economy);
    const auto crew=recruit_miners(sim,player,{{480,710},{second_purchase,second_join}});
    std::array<std::vector<uint32_t>,5> receipts;
    while (sim.tick()<9000) {
        std::array<int,5> cargo;
        for (size_t i=0;i<crew.size();++i) cargo[i]=sim.units()[crew[i]-1].cargo;
        sim.step();
        for (size_t i=0;i<crew.size();++i) {
            const auto& miner=sim.units()[crew[i]-1];
            if (miner.cargo<cargo[i]) {
                check(miner.cargo==0 && cargo[i]==kCargoCapacity,"five-miner opening lost part of a load");
                receipts[i].push_back(sim.tick());
            }
        }
    }
    for (const auto& times:receipts) {
        check(std::count_if(times.begin(),times.end(),[](uint32_t t){return t>=8000;})>=2,
              "a five-miner crew member stopped delivering");
    }
    return receipts;
}
std::array<std::vector<uint32_t>,6> six_miners_empty_home_deposit(uint8_t player) {
    Sim sim(42,3,Map::Economy);
    const int stock=sim.deposits()[player].remaining;
    const auto crew=recruit_miners(sim,player,{{480,710},{2399,2883},{4051,4411}});
    std::array<std::vector<uint32_t>,6> late_payments;
    std::array<int,6> cargo;
    for (size_t i=0;i<crew.size();++i) cargo[i]=sim.units()[crew[i]-1].cargo;
    const int expected_bank=stock-3*kWorkerCost;
    while (sim.salvage(player)<expected_bank && sim.tick()<16000) {
        const int prior_bank=sim.salvage(player);
        sim.step();
        int paid=0,carried=0;
        for (size_t i=0;i<crew.size();++i) {
            const auto& miner=sim.units()[crew[i]-1];
            if (miner.cargo<cargo[i]) {
                check(miner.cargo==0,"six-miner deposit split a return payment");
                paid+=cargo[i];
                if (prior_bank>=expected_bank-stock/4) late_payments[i].push_back(sim.tick());
            }
            cargo[i]=miner.cargo;
            carried+=miner.cargo;
        }
        check(sim.salvage(player)==prior_bank+paid,"six-miner return missing from anchor");
        check(sim.salvage(player)+carried+sim.deposits()[player].remaining==expected_bank,
              "six-miner opening lost salvage");
    }
    for (const auto& times:late_payments)
        check(times.size()>=2,"one of six miners stopped returning cargo");
    check(sim.salvage(player)==expected_bank,"six-miner crew failed to deliver the final load");
    return late_payments;
}
void construction_and_routes() {
    Sim s(42,3,Map::Economy); funded(s); const auto p=site(s); const auto balance=s.salvage(0);
    check(s.submit(command(s,3,Order::Build,{1},p.x,p.z)),"build submit"); s.step();
    check(s.structures().size()==3 && s.salvage(0)==balance-kFoundryCost,"build debit/creation");
    check(s.structures().back().build_ticks==0,"construction teleported progress");
    check(s.submit(command(s,4,Order::Stop,{1})),"interrupt build submit"); step(s,150);
    check(s.structures().back().build_ticks==0,"unattended site constructed");
    check(s.submit(command(s,5,Order::Build,{1},p.x,p.z)),"resume build submit"); step(s,1500);
    check(s.structures().back().build_ticks==kBuildTicks && s.salvage(0)==balance-kFoundryCost,"resume failed or double charged");
    check(total(s)==6000,"construction conservation");
    check(!s.can_build(0,p.x,p.z),"duplicate completed site accepted");
    // March another worker across the newly blocked site, retaining full swept clearance.
    auto& units=const_cast<std::vector<Unit>&>(s.units());
    units[1].x=p.x-2*kScale; units[1].z=p.z; units[1].order=Order::Stop;
    const nav::Rect expanded{p.x-kScale-64,p.z-kScale-64,p.x+kScale+64,p.z+kScale+64};
    check(s.submit(command(s,6,Order::Move,{2},p.x+2*kScale,p.z)),"cross-foundation move submit");
    for (int i=0;i<600;++i) {
        const nav::Point before{units[1].x,units[1].z}; s.step();
        check(nav::segment_clear(before,{units[1].x,units[1].z},expanded),"dynamic structure crossed by unit sweep");
    }
    check(units[1].x==p.x+2*kScale && units[1].z==p.z,"worker did not route around foundation");
}
void occupied_service_goal() {
    Sim s(42,3,Map::Economy); gather(s,1,{1}); s.step();
    const nav::Point prior{s.units()[0].goal_x,s.units()[0].goal_z};
    // Freeze another friendly unit in the allocated service slot after the order.
    // Other slots remain accessible, so the harvester must recover on its own.
    auto& units=const_cast<std::vector<Unit>&>(s.units());
    units[1].x=prior.x; units[1].z=prior.z; units[1].order=Order::Hold;
    units[1].goal_x=prior.x; units[1].goal_z=prior.z;
    step(s,800);
    check(s.salvage(0)>0,"occupied harvest slot permanently stalled worker");
    check(units[1].x==prior.x && units[1].z==prior.z,"service recovery displaced held blocker");
    check(total(s)==6000,"service-slot recovery changed resource total");
}

// Three ordinary orders from an untouched start. From the middle worker's
// anchor slot, integer steps toward the far salvage field graze the central flux.
nav::World stationary_clearance(const Sim& sim,const Unit& mover,uint32_t other_mover=0) {
    // Reconstruct clearance independently of the worker's cached waypoints.
    auto obstacles=map_terrain(sim.map());
    const auto footprint=[&](int x,int z,int half_extent) {
        obstacles.push_back({x-half_extent,z-half_extent,x+half_extent,z+half_extent});
    };
    for (const auto& b:sim.structures()) footprint(b.x,b.z,kScale);
    for (const auto& d:sim.deposits()) footprint(d.x,d.z,kScale/2);
    for (const auto& u:sim.units()) if (u.id!=mover.id && u.id!=other_mover) footprint(u.x,u.z,64);
    return nav::World({kScale,kScale,(sim.width()-1)*kScale,(sim.height()-1)*kScale},std::move(obstacles),64);
}
std::array<uint32_t,2> gather_across_flux(uint8_t player) {
    Sim sim(42,3,Map::Economy);
    const auto& miner=sim.units()[3*player+1];
    const auto& patch=sim.deposits()[1-player];
    const auto& anchor=sim.structures()[player];
    const auto home=sim.service_slots(miner,{anchor.x,anchor.z},kScale).front();
    const auto mine=sim.service_slots(miner,{patch.x,patch.z},kScale/2).front();
    const nav::Point scout{patch.x+(player?3:-3)*kScale,patch.z};
    const auto world=stationary_clearance(sim,miner);
    const auto position=[&]{return nav::Point{miner.x,miner.z};};
    const auto advance=[&] {
        const auto before=position();
        sim.step();
        const auto after=position();
        const int dx=after.x-before.x,dz=after.z-before.z;
        check(dx*dx+dz*dz<=32*32,"cross-field worker exceeded movement speed");
        check(world.clear(before,after),"cross-field worker swept through an obstacle or idle worker");
    };
    const auto travel=[&](uint32_t sequence,Order order,nav::Point target,nav::Point arrival) {
        check(sim.submit({sim.tick(),sequence,player,order,{miner.id},target.x,target.z}),"cross-field setup order rejected");
        const auto start=sim.tick();
        do { advance(); } while (miner.order!=Order::Stop && sim.tick()-start<1000);
        check(miner.order==Order::Stop && position()==arrival,"cross-field setup failed to arrive");
    };
    travel(1,Order::Move,scout,scout);
    check(sim.visibility(player,patch.x/kScale,patch.z/kScale)==2,"scout failed to see far salvage");
    travel(2,Order::ReturnCargo,{},home);

    const int initial_reserve=patch.remaining;
    check(sim.submit({sim.tick(),3,player,Order::Gather,{miner.id},patch.x,patch.z}),"cross-field Gather rejected");
    std::array<uint32_t,2> deliveries{};
    for (auto& delivery:deliveries) {
        const int bank=sim.salvage(player);
        const auto start=sim.tick();
        do {
            const int load=miner.cargo;
            advance();
            check(miner.order==Order::Gather && miner.resource_id==patch.id,"cross-field Gather lost its target");
            if (miner.cargo>load)
                check(position()==mine && miner.cargo==load+1 && miner.cargo_kind==0,"worker mined outside its salvage slot");
            check(patch.remaining+miner.cargo+sim.salvage(player)==initial_reserve,"cross-field salvage was lost or created");
            if (sim.salvage(player)>bank)
                check(position()==home && load==kCargoCapacity && miner.cargo==0,"worker paid outside its anchor slot");
        } while (sim.salvage(player)==bank && sim.tick()-start<1500);
        check(sim.salvage(player)==bank+kCargoCapacity,"one Gather failed to deliver a full load past the flux field");
        delivery=sim.tick();
    }
    return deliveries;
}
struct MiningApproach { nav::Point staging,post,slot; int gather_tick; };
std::array<uint32_t,2> return_past_parked_worker(uint8_t player,nav::Point post) {
    Sim sim(42,3,Map::Economy);
    if (player) post={sim.width()*kScale-post.x,sim.height()*kScale-post.z};
    const auto& miner=sim.units()[3*player];
    const auto& holder=sim.units()[3*player+2];
    const auto& field=sim.deposits()[player];
    const auto& anchor=sim.structures()[player];
    const auto home=sim.service_slots(miner,{anchor.x,anchor.z},kScale).front();
    check(sim.submit({0,1,player,Order::Move,{holder.id},post.x,post.z}),"home post Move rejected");
    step(sim,120);
    check(nav::Point{holder.x,holder.z}==post,"home post was not reached");
    check(sim.submit({sim.tick(),2,player,Order::Gather,{miner.id},field.x,field.z}),"home Gather rejected");
    const auto world=stationary_clearance(sim,miner);
    const int reserve=field.remaining;
    std::array<uint32_t,2> deliveries{};
    for (auto& delivery:deliveries) {
        const int bank=sim.salvage(player);
        while (sim.tick()<1200 && sim.salvage(player)==bank) {
            const nav::Point before{miner.x,miner.z};
            const auto load=miner.cargo;
            sim.step();
            const nav::Point after{miner.x,miner.z};
            const int dx=after.x-before.x,dz=after.z-before.z;
            check(dx*dx+dz*dz<=32*32 && world.clear(before,after),"blocked return crossed a footprint or exceeded speed");
            check(holder.order==Order::Stop && nav::Point{holder.x,holder.z}==post,"blocked return displaced its neighbor");
            check(miner.order==Order::Gather && miner.resource_id==field.id,"blocked return lost its Gather order");
            check(field.remaining+miner.cargo+sim.salvage(player)==reserve,"blocked return lost salvage");
            if (sim.salvage(player)>bank)
                check(after==home && load==kCargoCapacity && miner.cargo==0,"blocked return paid outside the anchor slot");
        }
        check(sim.salvage(player)==bank+kCargoCapacity,"loaded miner failed to deliver past a parked worker");
        delivery=sim.tick();
    }
    return deliveries;
}

std::array<std::array<uint32_t,2>,2> gather_together_past_post(uint8_t player,nav::Point post) {
    Sim sim(42,3,Map::Economy);
    const auto& first=sim.units()[3*player];
    const auto& second=sim.units()[3*player+1];
    const auto& holder=sim.units()[3*player+2];
    if (player) post={sim.width()*kScale-post.x,sim.height()*kScale-post.z};
    const auto& anchor=sim.structures()[player];
    const auto& field=sim.deposits()[player];
    check(sim.submit({0,1,player,Order::Move,{holder.id},post.x,post.z}),"two-worker post Move rejected");
    step(sim,120);
    check(nav::Point{holder.x,holder.z}==post,"two-worker post was not reached");
    check(sim.submit({sim.tick(),2,player,Order::Gather,{first.id,second.id},field.x,field.z}),"two-worker Gather rejected");
    const auto world=stationary_clearance(sim,first,second.id);
    const std::array<const Unit*,2> miners{&first,&second};
    std::array<std::array<uint32_t,2>,2> receipts{};
    std::array<int,2> payments{};
    const int reserve=field.remaining;
    while (sim.tick()<1200 && std::min(payments[0],payments[1])<2) {
        const std::array<nav::Point,2> before{{{first.x,first.z},{second.x,second.z}}};
        const std::array<int,2> cargo{first.cargo,second.cargo};
        const int bank=sim.salvage(player);
        sim.step();
        const nav::Point old_relative{before[1].x-before[0].x,before[1].z-before[0].z};
        const nav::Point relative{second.x-first.x,second.z-first.z};
        check(nav::segment_clear(old_relative,relative,{-128,-128,128,128}),"two miners crossed on their way to service");
        int paid=0;
        for (size_t i=0;i<miners.size();++i) {
            const auto& u=*miners[i];
            const nav::Point after{u.x,u.z};
            const int dx=after.x-before[i].x,dz=after.z-before[i].z;
            check(dx*dx+dz*dz<=32*32 && world.clear(before[i],after),"two-worker route crossed a footprint or exceeded speed");
            check(u.order==Order::Gather && u.resource_id==field.id,"two-worker Gather lost its target");
            if (u.cargo<cargo[i]) {
                const auto home=sim.service_slots(u,{anchor.x,anchor.z},kScale).front();
                check(after==home && cargo[i]==kCargoCapacity && u.cargo==0,"two-worker return paid outside its anchor slot");
                if (payments[i]<2) receipts[i][payments[i]]=sim.tick();
                ++payments[i];
                paid+=cargo[i];
            }
        }
        check(sim.salvage(player)==bank+paid && field.remaining+first.cargo+second.cargo+sim.salvage(player)==reserve,
              "two-worker Gather lost salvage");
        check(holder.order==Order::Stop && nav::Point{holder.x,holder.z}==post,"two-worker Gather displaced its neighbor");
    }
    check(std::min(payments[0],payments[1])>=2,"one selected worker failed to deliver twice past a parked neighbor");
    return receipts;
}

std::array<uint32_t,2> gather_past_parked_worker(uint8_t player,const MiningApproach& approach) {
    Sim sim(42,3,Map::Economy);
    const auto rotate=[&](nav::Point p) {
        return player?nav::Point{sim.width()*kScale-p.x,sim.height()*kScale-p.z}:p;
    };
    const auto& miner=sim.units()[3*player];
    const auto& guard=sim.units()[5-3*player];
    const auto& field=sim.deposits()[1-player];
    const auto& anchor=sim.structures()[player];
    const auto stage=rotate(approach.staging),post=rotate(approach.post),slot=rotate(approach.slot);
    const auto home=sim.service_slots(miner,{anchor.x,anchor.z},kScale).front();
    check(sim.submit({0,1,player,Order::Move,{miner.id},stage.x,stage.z}),"miner staging order rejected");
    check(sim.submit({0,1,guard.player,Order::Move,{guard.id},post.x,post.z}),"guard staging order rejected");
    step(sim,approach.gather_tick);
    check(nav::Point{guard.x,guard.z}==post && nav::Point{miner.x,miner.z}==stage,"mining approach setup incomplete");
    check(sim.visibility(player,field.x/kScale,field.z/kScale)==2,"contested deposit hidden at Gather");
    check(sim.submit({sim.tick(),2,player,Order::Gather,{miner.id},field.x,field.z}),"contested Gather rejected");
    const auto world=stationary_clearance(sim,miner);
    const int reserve=field.remaining;
    uint32_t arrival=0;
    while (sim.salvage(player)==0 && sim.tick()<1800) {
        const nav::Point before{miner.x,miner.z};
        const auto cargo=miner.cargo;
        sim.step();
        const nav::Point after{miner.x,miner.z};
        const int dx=after.x-before.x,dz=after.z-before.z;
        check(dx*dx+dz*dz<=32*32 && world.clear(before,after),"miner crossed terrain or parked footprint");
        check(guard.order==Order::Stop && nav::Point{guard.x,guard.z}==post,"miner displaced parked enemy");
        check(miner.order==Order::Gather && miner.resource_id==field.id,"obstructed Gather lost its target");
        if (after==slot && !arrival) arrival=sim.tick();
        if (miner.cargo>cargo) check(after==slot && miner.cargo==cargo+1,"miner extracted outside service slot");
        check(field.remaining+miner.cargo+sim.salvage(player)==reserve,"contested salvage failed conservation");
        if (sim.salvage(player)>0)
            check(after==home && cargo==kCargoCapacity && miner.cargo==0,"miner deposited outside its anchor service slot");
    }
    check(arrival && sim.salvage(player)==kCargoCapacity && sim.salvage(guard.player)==0,
          "one Gather failed to deliver past the parked enemy");
    return {arrival,sim.tick()};
}
uint32_t pass_held_workers(uint8_t player) {
    Sim sim(42,3,Map::Economy);
    const auto rotate=[&](nav::Point p) {
        return player?nav::Point{sim.width()*kScale-p.x,sim.height()*kScale-p.z}:p;
    };
    const auto& first=sim.units()[3*player];
    const auto& miner=sim.units()[3*player+1];
    const auto& second=sim.units()[3*player+2];
    const auto west=rotate({7488,5888}),east=rotate({7616,5760}),goal=rotate({14464,10144});
    uint32_t sequence=0;
    const auto order=[&](const Unit& unit,Order type,nav::Point target) {
        check(sim.submit({sim.tick(),++sequence,player,type,{unit.id},target.x,target.z}),"two-holder order rejected");
    };
    const auto place=[&](const Unit& unit,nav::Point point) {
        order(unit,Order::Move,point);
        const auto start=sim.tick();
        do { sim.step(); } while (unit.order!=Order::Stop && sim.tick()-start<1000);
        check(nav::Point{unit.x,unit.z}==point,"two-holder setup did not reach its post");
        order(unit,Order::Hold,{});
    };
    place(miner,rotate({1152,2848}));
    place(first,west);
    place(second,east);
    const auto world=stationary_clearance(sim,miner);
    order(miner,Order::Move,goal);
    const auto start=sim.tick();
    do {
        const nav::Point before{miner.x,miner.z};
        sim.step();
        const int dx=miner.x-before.x,dz=miner.z-before.z;
        check(dx*dx+dz*dz<=32*32 && world.clear(before,{miner.x,miner.z}),"two-holder worker sweep failed");
        check(first.order==Order::Hold && second.order==Order::Hold &&
              nav::Point{first.x,first.z}==west && nav::Point{second.x,second.z}==east,"held worker displaced");
        check(nav::Point{miner.goal_x,miner.goal_z}==goal,"two-holder move lost its destination");
    } while (miner.order!=Order::Stop && sim.tick()-start<1000);
    check(miner.order==Order::Stop && nav::Point{miner.x,miner.z}==goal,"worker stalled between held units and flux");
    return sim.tick()-start;
}
void competing_purchases() {
    Sim s(42,3,Map::Economy);
    auto& reserves=const_cast<std::vector<Deposit>&>(s.deposits()); reserves[0].remaining=kFoundryCost;
    gather(s); step(s,4000);
    check(s.salvage(0)==kFoundryCost,"competing purchase fixture funding");
    const auto first=site(s);
    const nav::Point second{10*kScale+128,14*kScale+128};
    check(s.can_build(0,second.x,second.z),"second purchase fixture placement");
    const auto total_before=total(s);
    check(s.submit(command(s,2,Order::Build,{1},first.x,first.z)),"first purchase submit");
    check(s.submit(command(s,3,Order::Build,{2},second.x,second.z)),"competing purchase submit");
    s.step();
    check(s.structures().size()==3 && s.salvage(0)==0,"same-tick purchases overdrew salvage");
    check(s.structures().back().x==first.x && s.structures().back().z==first.z,"purchase command order was unstable");
    check(s.command_result(0)==CommandResult::InsufficientSalvage && s.result_sequence(0)==3,"competing purchase result missing");
    check(total(s)==total_before,"competing purchases violated conservation");
}
void replay_and_apply_time() {
    Sim early(91,3,Map::Economy),late(91,3,Map::Economy);
    gather(early); gather(late);
    auto future=command(early,2,Order::Build,{1},4*kScale+128,4*kScale+128); future.tick=1000;
    check(early.submit(future),"early future accepted");
    for (int t=0;t<1800;++t) {
        if (t==900) check(late.submit(future),"late future accepted");
        early.step(); late.step();
        check(early.state_hash()==late.state_hash(),"arrival time affected authoritative economy state");
    }
    check(early.hash()==late.hash(),"economy replay diverged");
    std::cout<<"economy deterministic hash "<<early.hash()<<'\n';
}

void worker_replacement(int survivors,int prepaid,int starting_salvage) {
    Sim sim(42,3,Map::Economy);
    std::array<uint32_t,2> sequences{};
    // Mine the bank with one worker on each side. Preserve these balances and any
    // paid anchor work when applying the same casualties to the rotated bases.
    for (uint8_t p=0;p<2;++p) {
        const auto& mine=sim.deposits()[p];
        check(sim.submit({sim.tick(),++sequences[p],p,Order::Gather,{3u*p+1},mine.x,mine.z}),"replacement funding order failed");
    }
    while (sim.salvage(0)<starting_salvage && sim.tick()<8000) sim.step();
    for (uint8_t p=0;p<2;++p) {
        check(sim.salvage(p)==starting_salvage,"replacement fixture did not earn the starting bank");
        for (int i=0;i<prepaid;++i)
            check(sim.submit({sim.tick(),++sequences[p],p,Order::TrainWorker,{sim.structures()[p].id}}),"prepaid worker order failed");
    }
    const size_t starting_roster=sim.units().size();
    for (auto& u:const_cast<std::vector<Unit>&>(sim.units()))
        if (!survivors || u.id!=3u*u.player+2) u.hp=0;
    sim.step();
    for (uint8_t p=0;p<2;++p)
        check(sim.population_used(p)==survivors && sim.structures()[p].production_queue==prepaid &&
            sim.salvage(p)==starting_salvage-prepaid*kWorkerCost,"casualties changed the bank or paid anchor work");

    auto replay=sim;
    std::array<int,2> purchases{};
    std::array<bool,2> recruit_delivered{};
    const bool stranded=survivors==0 && prepaid==0 && starting_salvage<kWorkerCost;
    for (int tick=0;tick<(stranded?200:3500);++tick) {
        std::array<uint32_t,2> returning_recruit{};
        for (const auto& u:sim.units())
            if (u.id>starting_roster && u.kind==UnitKind::Worker && u.order==Order::Gather &&
                u.returning && u.cargo>0 && u.cargo_kind==0) returning_recruit[u.player]=u.id;
        const std::array<int,2> previous_bank{sim.salvage(0),sim.salvage(1)};
        for (uint8_t p=0;p<2;++p) {
            int planned_spending=0;
            for (const auto& c:make_ai_commands(sim,p,sequences[p])) {
                if (c.order==Order::TrainWorker) {
                    check(previous_bank[p]>=kWorkerCost,"AI ordered an unfunded worker");
                    check(++purchases[p]<=3-survivors-prepaid,"AI purchased workers already alive or reserved");
                    check(c.units==std::vector<uint32_t>{sim.structures()[p].id},"AI trained at the wrong anchor");
                    planned_spending+=kWorkerCost;
                } else if (c.order==Order::Build) {
                    const bool resuming=std::any_of(sim.structures().begin(),sim.structures().end(),[&](const Structure& b) {
                        return b.player==p && b.hp>0 && b.kind==StructureKind::Foundry && b.x==c.x && b.z==c.z;
                    });
                    if (!resuming) planned_spending+=kFoundryCost;
                } else if (c.order==Order::TrainStrider || c.order==Order::TrainLancer) {
                    planned_spending+=c.order==Order::TrainStrider?kStriderCost:kLancerCost;
                }
                Command decoded;
                check(c.player==p && deserialize_command(serialize_command(c),decoded) &&
                    sim.submit(c) && replay.submit(decoded),"replacement command wire replay failed");
            }
            check(planned_spending<=previous_bank[p],"AI allocated the same salvage to multiple purchases");
        }
        sim.step(); replay.step();
        check(sim.state_hash()==replay.state_hash(),"worker replacement replay diverged");
        check(purchases[0]==purchases[1] && sim.salvage(0)==sim.salvage(1) &&
            sim.structures()[0].production_queue==sim.structures()[1].production_queue,
            "mirrored worker replacement diverged");
        for (uint8_t p=0;p<2;++p) {
            const auto id=returning_recruit[p];
            if (id && sim.units()[id-1].cargo==0 && sim.salvage(p)>previous_bank[p]) recruit_delivered[p]=true;
        }
        if (recruit_delivered[0] && recruit_delivered[1] && purchases[0]==3-survivors-prepaid &&
            sim.structures()[0].production_queue==0) break;
    }
    for (uint8_t p=0;p<2;++p) {
        if (stranded) {
            check(!purchases[p] && sim.units().size()==starting_roster && sim.salvage(p)==starting_salvage,
                "unfunded, wiped economy created workers or income");
        } else {
            const auto living=std::count_if(sim.units().begin(),sim.units().end(),[p](const Unit& u) {
                return u.player==p && u.hp>0 && u.kind==UnitKind::Worker;
            });
            check(living==3 && purchases[p]==3-survivors-prepaid && !sim.structures()[p].production_queue,
                "funded AI failed to restore three workers through the anchor queue");
            check(recruit_delivered[p],"AI recruit never mined and delivered salvage");
        }
    }
    std::cout<<"worker recovery survivors="<<survivors<<" prepaid="<<prepaid<<" bank="<<starting_salvage
             <<" purchases="<<purchases[0]<<"/"<<purchases[1]<<" tick="<<sim.tick()<<" hash="<<sim.state_hash()<<'\n';
}

// There are two salvage deposits on the Economy map. Test each orientation
// separately so the other anchor's deposit can still hold salvage after we
// exhaust our own. Enemy workers stay at their starting positions.
enum class PriorSight { Unseen, Stocked, Empty };
Sim depleted_base(uint8_t player,int survivors,PriorSight prior,bool foundry,uint32_t& sequence,int remnant=0,bool paid_army=false) {
    Sim sim(42,3,Map::Economy);
    auto& deposits=const_cast<std::vector<Deposit>&>(sim.deposits());
    auto& home=deposits[player];
    auto& remote=deposits[1-player];
    const int target_bank=kWorkerCost+(foundry?kFoundryCost:0)+(paid_army?kStriderCost:0);
    home.remaining=target_bank+remnant;
    remote.remaining=prior==PriorSight::Empty?0:100;
    const uint32_t miner=3u*player+1;
    check(sim.submit({sim.tick(),++sequence,player,Order::Gather,{miner},home.x,home.z}),"finite map funding order failed");
    if (prior!=PriorSight::Unseen) {
        const int side=player==0?-1:1;
        check(sim.submit({sim.tick(),++sequence,player,Order::Move,{miner+1},remote.x+side*2*kScale,remote.z}),
            "preliminary scout order failed");
    }
    const auto sight=[&]{ return sim.visibility(player,remote.x/kScale,remote.z/kScale); };
    for (int i=0;i<8000 && (sim.salvage(player)<target_bank || (prior!=PriorSight::Unseen && sight()!=2));++i) sim.step();
    check(home.remaining==remnant && sim.salvage(player)==target_bank,"finite map did not earn its opening bank");
    if (remnant) check(sim.submit({sim.tick(),++sequence,player,Order::Stop,{miner}}),"remnant fixture stop rejected");
    check(sight()==(prior==PriorSight::Unseen?0:2),"fixture did not establish the requested scouting history");
    if (foundry) {
        const auto& anchor=sim.structures()[player];
        const int side=player==0?1:-1;
        check(sim.submit({sim.tick(),++sequence,player,Order::Build,{miner+2},
            anchor.x+side*5*kScale,anchor.z+side*3*kScale}),"finite map foundry order failed");
        step(sim,500);
        check(sim.structures().size()==3 && sim.structures().back().build_ticks==kBuildTicks,"finite map foundry unavailable");
        if (paid_army) check(sim.submit({sim.tick(),++sequence,player,Order::TrainStrider,{sim.structures().back().id}}),
            "paid scout fixture failed to enqueue Strider");
    }
    for (auto& u:const_cast<std::vector<Unit>&>(sim.units()))
        if (u.player==player && u.id>=miner+survivors) u.hp=0;
    do { sim.step(); } while (sim.tick()%20);
    check(sim.salvage(player)==kWorkerCost && sight()==(prior==PriorSight::Unseen?0:1),
        "finite map must start with last worker cost and remote site outside current sight");
    return sim;
}

struct SearchTimes {
    uint32_t sight=0,mine=0,delivery=0;
    bool operator==(const SearchTimes&) const = default;
};
SearchTimes finite_salvage_search(uint8_t player,bool survivor,PriorSight prior) {
    uint32_t sequence=0;
    auto sim=depleted_base(player,survivor,prior,false,sequence);
    auto replay=sim;
    auto dry=sim;
    uint32_t dry_sequence=sequence;
    // A hidden opponent could have emptied the patch after the scout died.
    // Both worlds must produce byte-identical decisions until sight returns.
    const uint32_t remote_index=1-player;
    const_cast<std::vector<Deposit>&>(dry.deposits())[remote_index].remaining=0;
    const auto& patch=sim.deposits()[remote_index];
    const auto sight=[&](const Sim& s){ return s.visibility(player,patch.x/kScale,patch.z/kScale); };
    SearchTimes times;
    uint32_t first_miner=0;
    int search_moves=0,search_recruits=0;
    bool bought_at_patch=false;
    for (int i=0;i<5000 && !times.delivery;++i) {
        const bool searching=!times.sight && sight(sim)<2;
        auto commands=make_ai_commands(sim,player,sequence);
        if (searching) {
            check(sight(sim)==sight(dry),"scouts gained different sight before reaching the hidden deposit");
            auto other=make_ai_commands(dry,player,dry_sequence);
            check(commands.size()==other.size(),"hidden salvage amount changed the number of AI orders");
            for (size_t j=0;j<other.size();++j) {
                check(serialize_command(commands[j])==serialize_command(other[j]),"hidden salvage amount changed AI order bytes");
                check(dry.submit(other[j]),"dry search command rejected");
            }
        } else if (!times.sight) {
            times.sight=sim.tick();
            check(sight(dry)==2,"empty patch was not rediscovered by the same scout");
        }
        for (const auto& c:commands) {
            if (searching) {
                check(c.order!=Order::Gather,"worker ordered to gather at unresolved hidden patch");
                if (c.order==Order::Move) ++search_moves;
                if (c.order==Order::TrainWorker) ++search_recruits;
            }
            if (c.order==Order::TrainWorker && sight(sim)==2) bought_at_patch=true;
            Command decoded;
            check(c.player==player && deserialize_command(serialize_command(c),decoded) &&
                sim.submit(c) && replay.submit(decoded),"finite salvage wire order rejected");
        }
        std::vector<int> cargo;
        for (const auto& u:sim.units()) cargo.push_back(u.cargo);
        const int old_bank=sim.salvage(player),old_reserve=patch.remaining;
        sim.step(); replay.step(); if (searching) dry.step();
        check(sim.state_hash()==replay.state_hash(),"finite salvage replay diverged");
        for (const auto& u:sim.units()) {
            if (u.player!=player || u.hp<=0 || u.kind!=UnitKind::Worker || u.resource_id!=patch.id) continue;
            if (u.id>cargo.size() || u.cargo_kind!=0) continue;
            const int previous=cargo[u.id-1];
            if (!times.mine && patch.remaining<old_reserve && u.cargo==previous+1) {
                times.mine=sim.tick();
                first_miner=u.id;
            }
            if (u.id==first_miner && previous>0 && !u.cargo && sim.salvage(player)==old_bank+previous)
                times.delivery=sim.tick();
        }
    }
    check(times.sight && times.mine>times.sight && times.delivery>times.mine,"last-50 economy never scouted, mined and returned fresh salvage");
    check(search_recruits==(survivor?0:1),"AI spent the last 50 on the wrong number of speculative workers");
    check(search_moves==1,"scout search requires a single uninterrupted approach order");
    check(!survivor || bought_at_patch,"surviving scout failed to use saved funds after sighting fresh salvage");
    for (int i=0;i<200;++i) {
        for (const auto& c:make_ai_commands(dry,player,dry_sequence)) {
            check(c.order!=Order::Gather && c.order!=Order::TrainWorker && c.order!=Order::Move,
                "AI kept searching or hiring after discovering the alternate was empty");
            check(dry.submit(c),"dry scout command rejected");
        }
        dry.step();
    }
    check(dry.salvage(player)==(survivor?kWorkerCost:0) && !dry.population_reserved(player),
        "discovering a dry patch changed the remaining scout budget");
    std::cout<<"finite search player="<<int(player)<<" survivor="<<survivor<<" remembered="<<(prior==PriorSight::Stocked)
             <<" sight="<<times.sight<<" mined="<<times.mine<<" delivered="<<times.delivery<<" hash="<<sim.state_hash()<<'\n';
    return times;
}

void exhausted_salvage(uint8_t player,bool foundry) {
    uint32_t sequence=0;
    auto sim=depleted_base(player,false,PriorSight::Empty,foundry,sequence);
    for (int i=0;i<200;++i) {
        for (const auto& c:make_ai_commands(sim,player,sequence)) {
            check(c.order!=Order::TrainWorker && c.order!=Order::Gather,"confirmed dry map consumed worker budget");
            check(sim.submit(c),"dry map command rejected");
        }
        sim.step();
    }
    const auto army=std::count_if(sim.units().begin(),sim.units().end(),[&](const Unit& u){
        return u.player==player && u.hp>0 && u.kind==UnitKind::Strider;
    });
    check(army==(foundry?1:0) && sim.salvage(player)==(foundry?0:kWorkerCost) && !sim.population_reserved(player),
        "confirmed exhaustion did not preserve cash or produce the affordable military unit");
    std::cout<<"finite exhausted player="<<int(player)<<" foundry="<<foundry<<" striders="<<army
             <<" bank="<<sim.salvage(player)<<" tick="<<sim.tick()<<" hash="<<sim.state_hash()<<'\n';
}

void visible_remnant_spending(uint8_t player,int survivors,int remnant,bool hire,PriorSight prior=PriorSight::Unseen) {
    uint32_t sequence=0;
    auto sim=depleted_base(player,survivors,prior,true,sequence,remnant);
    const auto& anchor=sim.structures()[player];
    const auto& foundry=sim.structures().back();
    for (const auto& c:make_ai_commands(sim,player,sequence)) check(sim.submit(c),"remnant AI command rejected");
    sim.step();
    check(sim.salvage(player)==0 && anchor.production_queue==uint32_t(hire) && foundry.production_queue==uint32_t(!hire),
        "AI spent its last worker cost without accounting for visible salvage and existing miners");
    if (survivors) return;
    int workers_bought=hire?1:0;
    bool earned=false,fielded_strider=false;
    // If this is the last known patch, a worker must be able to pay for
    // the military unit we could have fielded immediately with our last 50.
    for (int i=0;i<3000;++i) {
        for (const auto& c:make_ai_commands(sim,player,sequence)) {
            if (c.order==Order::TrainWorker) ++workers_bought;
            check(sim.submit(c),"final-remnant follow-up order rejected");
        }
        sim.step();
        earned=earned || sim.salvage(player)>0;
        fielded_strider=sim.units().back().player==player && sim.units().back().kind==UnitKind::Strider;
        if ((prior==PriorSight::Empty && fielded_strider) || (prior==PriorSight::Unseen && earned)) break;
    }
    check(workers_bought==(hire?1:0),"extra worker bought with only a final remnant left");
    if (prior==PriorSight::Empty) {
        check(fielded_strider && sim.salvage(player)==0 && !sim.population_reserved(player) &&
            sim.deposits()[player].remaining==(hire?0:remnant) && earned==hire,
            "last recoverable income did not field a Strider or preserve the unaffordable remnant");
    } else {
        check(earned && sim.units().back().kind==UnitKind::Worker && sim.salvage(player)==std::min(remnant,kCargoCapacity) &&
            sim.deposits()[player].remaining==remnant-sim.salvage(player),"scout recruit did not bank the visible remnant");
    }
    std::cout<<"finite final remnant player="<<int(player)<<" remote_dry_known="<<(prior==PriorSight::Empty)
             <<" stock="<<remnant<<" bought_workers="<<workers_bought<<" fielded_strider="<<fielded_strider
             <<" reserve_left="<<sim.deposits()[player].remaining<<" bank="<<sim.salvage(player)<<" tick="<<sim.tick()<<'\n';
}

void paid_army_scout(uint8_t player) {
    uint32_t sequence=0;
    auto sim=depleted_base(player,0,PriorSight::Unseen,true,sequence,0,true);
    const auto& remote=sim.deposits()[1-player];
    check(sim.structures().back().production_queue==1,"army scout should already be paid");
    // Occupy every exit in a copy. The finished but trapped Strider cannot
    // supply sight, so the anchor must use the last 50 to recruit a scout.
    auto blocked=sim;
    auto& blockers=const_cast<std::vector<Unit>&>(blocked.units());
    const auto& foundry=blocked.structures().back();
    for (int dx=-1;dx<=1;++dx) for (int dz=-1;dz<=1;++dz) if (dx || dz) {
        Unit u;
        u.id=static_cast<uint32_t>(blockers.size()+1); u.player=1-player; u.kind=UnitKind::Worker; u.order=Order::Hold;
        u.x=u.goal_x=u.next_x=foundry.x+dx*(kScale+64+32);
        u.z=u.goal_z=u.next_z=foundry.z+dz*(kScale+64+32);
        blockers.push_back(u);
    }
    step(blocked,kProductionTicks);
    check(foundry.spawn_blocked && foundry.production_queue==1,"reserved army did not reach the blocked exit");
    auto blocked_sequence=sequence;
    for (const auto& c:make_ai_commands(blocked,player,blocked_sequence)) check(blocked.submit(c),"blocked scout fallback rejected");
    blocked.step();
    check(foundry.spawn_blocked && blocked.salvage(player)==0 && blocked.structures()[player].production_queue==1,
        "trapped army prevented the last funded worker from scouting");
    bool fielded=false,recruited=false;
    for (int i=0;i<3000 && !recruited;++i) {
        const bool saw_patch=sim.visibility(player,remote.x/kScale,remote.z/kScale)==2;
        for (const auto& c:make_ai_commands(sim,player,sequence)) {
            if (c.order==Order::TrainWorker) {
                check(saw_patch,"AI spent its reserve before the army found salvage");
                recruited=true;
            }
            check(sim.submit(c),"army scout command rejected");
        }
        sim.step();
        if (!recruited) check(sim.salvage(player)==kWorkerCost,"AI used the worker's reserve while its army scouted");
        fielded=fielded || sim.units().back().kind==UnitKind::Strider;
    }
    check(fielded && recruited && sim.salvage(player)==0 && sim.structures()[player].production_queue==1,
        "paid army did not scout salvage and leave enough for the first recruit");
    std::cout<<"finite paid army scout player="<<int(player)<<" recruit_tick="<<sim.tick()<<" hash="<<sim.state_hash()<<'\n';
}

void gather_through_fog(uint8_t player) {
    Sim sim(42,3,Map::Economy);
    const uint32_t miner=3u*player+1,scout=miner+1;
    const auto& patch=sim.deposits()[1-player];
    const auto sight=[&](const Sim& s){ return s.visibility(player,patch.x/kScale,patch.z/kScale); };
    const auto exhaust=[&](Sim& s){ const_cast<std::vector<Deposit>&>(s.deposits())[1-player].remaining=0; };
    const auto gather_at_patch=[&](Sim& s,uint32_t seq){
        check(s.submit({s.tick(),seq,player,Order::Gather,{miner},patch.x,patch.z}),"remote gather rejected at submission");
        s.step();
    };
    const auto check_blind_gather=[&](const Sim& source,uint32_t seq) {
        auto stocked=source,dry=source;
        exhaust(dry);
        for (auto* world:{&stocked,&dry}) {
            gather_at_patch(*world,seq);
            check(world->command_result(player)==CommandResult::Accepted && world->units()[miner-1].order==Order::Gather,
                "blind Gather result disclosed hidden depletion");
        }
    };
    const auto check_until_visible=[&](Sim& stocked,Sim& dry) {
        const uint32_t start=stocked.tick();
        while (sight(stocked)<2 && stocked.tick()-start<3000) {
            const auto& a=stocked.units()[miner-1];
            const auto& b=dry.units()[miner-1];
            check(sight(dry)==sight(stocked) && a.order==Order::Gather && b.order==a.order &&
                a.x==b.x && a.z==b.z && a.goal_x==b.goal_x && a.goal_z==b.goal_z &&
                a.cargo==b.cargo && a.returning==b.returning && stocked.salvage(player)==dry.salvage(player),
                "active Gather disclosed depletion while its target was dark");
            stocked.step(); dry.step();
        }
        check(stocked.tick()>start && sight(stocked)==2 && sight(dry)==2,"assigned miner did not regain team sight");
        stocked.step(); dry.step();
        check(dry.units()[miner-1].order==Order::Stop && stocked.units()[miner-1].order==Order::Gather,
            "assigned miner failed to react to observed exhaustion");
    };
    check(sight(sim)==0,"remote patch unexpectedly visible on opening");
    check_blind_gather(sim,1);
    const int side=player==0?-1:1;
    check(sim.submit({0,1,player,Order::Move,{scout},patch.x+side*2*kScale,patch.z}),"scout order rejected");
    for (int i=0;i<2000 && sight(sim)!=2;++i) sim.step();
    check(sight(sim)==2,"preliminary scout failed to reveal the remote deposit");
    gather_at_patch(sim,2);
    const_cast<std::vector<Unit>&>(sim.units())[scout-1].hp=0;
    sim.step();
    check(sight(sim)==1,"scout loss did not darken the remote deposit");
    check_blind_gather(sim,3);
    auto dry=sim;
    exhaust(dry);
    check_until_visible(sim,dry);
    gather_at_patch(dry,3);
    check(dry.command_result(player)==CommandResult::InvalidTarget,"observably empty Gather target accepted");

    for (int i=0;i<2000 && !(sim.units()[miner-1].returning && sight(sim)==1);++i) sim.step();
    check(sight(sim)==1 && sim.units()[miner-1].cargo==kCargoCapacity,"returning miner failed to leave sight with a full load");
    dry=sim;
    exhaust(dry);
    const int old_bank=sim.salvage(player);
    check_until_visible(sim,dry);
    check(sim.salvage(player)==old_bank+kCargoCapacity && dry.salvage(player)==sim.salvage(player),
        "hidden depletion interrupted cargo delivery or the subsequent trip");
    std::cout<<"fog Gather player="<<int(player)<<" second_sighting="<<sim.tick()<<" delivered="<<kCargoCapacity
             <<" stocked_hash="<<sim.state_hash()<<" dry_hash="<<dry.state_hash()<<'\n';
}
}
int main() {
    try {
        validation(); interruption_and_depletion(); join_working_miners(); construction_and_routes(); occupied_service_goal(); competing_purchases(); replay_and_apply_time();
        for (const auto [purchase,assign]:{std::pair{480u,700u},std::pair{640u,960u}}) {
            const auto pays=sustained_recruit_payments(0,purchase,assign);
            check(*std::min_element(pays.begin(),pays.end())>=2,"field traffic stopped one of four workers delivering");
            check(sustained_recruit_payments(1,purchase,assign)==pays,"recruit traffic differed by spawn");
        }
        for (const auto [purchase,join]:{std::pair{2399u,2883u},std::pair{1841u,2277u}}) {
            const auto five=five_miner_deliveries(0,purchase,join);
            check(five_miner_deliveries(1,purchase,join)==five,"five-miner delivery ticks differed by spawn");
        }
        const auto six=six_miners_empty_home_deposit(0);
        check(six_miners_empty_home_deposit(1)==six,"six-miner delivery ticks differed by spawn");
        const auto deliveries=gather_across_flux(0);
        check(gather_across_flux(1)==deliveries,"cross-field salvage delivery timings differed by spawn");
        for (const nav::Point post: {nav::Point{1600,3072},nav::Point{1456,1912}}) {
            const auto shared=gather_together_past_post(0,post);
            check(gather_together_past_post(1,post)==shared,"shared Gather receipts differed by spawn");
        }
        for (const nav::Point post: {nav::Point{699,2816},nav::Point{704,2816},nav::Point{992,2747}}) {
            const auto returns=return_past_parked_worker(0,post);
            check(return_past_parked_worker(1,post)==returns,"blocked cargo return differed by spawn");
        }
        const std::array<MiningApproach,2> contested{{
            {{13696,10624},{14247,10331},{14464,10144},457}, // Intermediate turn at the deposit.
            {{13696,10240},{14247,10235},{14240,10368},490}  // Direct final leg to its west slot.
        }};
        for (const auto& approach:contested) {
            const auto delivery=gather_past_parked_worker(0,approach);
            check(gather_past_parked_worker(1,approach)==delivery,"parked enemy changed delivery timings by spawn");
        }
        const auto travel=pass_held_workers(0);
        check(pass_held_workers(1)==travel,"two-holder journey timings differed by spawn");
        worker_replacement(0,0,kWorkerCost);
        worker_replacement(1,1,3*kWorkerCost);
        worker_replacement(1,0,kWorkerCost-kCargoCapacity);
        worker_replacement(0,0,kWorkerCost-kCargoCapacity);
        for (auto sight:{PriorSight::Unseen,PriorSight::Stocked}) for (bool survivor:{true,false}) {
            const auto first=finite_salvage_search(0,survivor,sight);
            check(first==finite_salvage_search(1,survivor,sight),"rotated AI scouting, extraction or delivery timing differed");
        }
        for (uint8_t player=0;player<2;++player) {
            exhausted_salvage(player,false);
            exhausted_salvage(player,true);
            gather_through_fog(player);
            visible_remnant_spending(player,0,1,true);
            visible_remnant_spending(player,0,kWorkerCost,true);
            visible_remnant_spending(player,0,1,false,PriorSight::Empty);
            visible_remnant_spending(player,0,kWorkerCost,true,PriorSight::Empty);
            visible_remnant_spending(player,1,49,false);
            visible_remnant_spending(player,1,50,true);
            visible_remnant_spending(player,2,99,false);
            visible_remnant_spending(player,2,100,true);
            paid_army_scout(player);
        }
        std::cout<<"economy tests passed\n";
    }
    catch (const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
