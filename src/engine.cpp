#include "engine.hpp"
#include "algorithms.hpp"
#include <algorithm>
#include <numeric>
#include <random>
#include <stdexcept>
#include <queue>
#include <climits>
#include <cmath>

namespace restaurant {
Engine::Engine(){reset();}
std::string Engine::scenarioName(Scenario s){
    switch(s){case Scenario::Normal:return "Normal Service";case Scenario::Rush:return "Peak Hour Rush";case Scenario::Shortage:return "Capacity Shortage";}
    return "Unknown";
}
std::string Engine::scenarioName() const{return scenarioName(scenario_);}
void Engine::reset(Scenario scenario){
    scenario_=scenario;minute_=0;nextReservationId_=1;nextOrderId_=1;
    reservations_.clear();orders_.clear();tables_.clear();
    // Mixed floor capacities make naive physical-order first-fit meaningfully
    // different from capacity-aware maximum matching in congested workloads.
    const int capacities[]={8,2,4,6,2,4,8,4,6,4,6,4};
    for(int i=0;i<12;++i){Table t;t.id=i+1;t.seats=capacities[i];
        t.x=90+(i%4)*175;t.y=88+(i/4)*155;
        t.outOfService=(scenario==Scenario::Shortage&&(i==2||i==5||i==8||i==11));
        tables_.push_back(t);}
    if(scenario==Scenario::Normal)seed(18,7,6);
    else if(scenario==Scenario::Rush)seed(44,2,7);
    else seed(31,3,5);
    allocateTables();
}
void Engine::seed(int count,int spacing,int vipModulo){
    const std::vector<std::string>names={"Aarav Mehta","Riya Sharma","Kabir Singh","Ananya Roy","Vihaan Shah",
        "Isha Kapoor","Aditya Jain","Neha Patel","Dev Malhotra","Sara Khan","Arjun Rao","Meera Gupta",
        "Rahul Sethi","Diya Nair","Karan Bhat","Tara Verma","Yash Kapoor","Simran Gill"};
    for(int i=0;i<count;++i){
        int guests=(i%9==0?8:(i%6==0?6:(i%4==0?2:3+(i%3))));
        int at=(i/3)*spacing+(i%3)*(scenario_==Scenario::Rush?0:2);
        if(i<4)at=0;
        addReservation(names[i%names.size()]+(i>=(int)names.size()?" #"+std::to_string(i+1):""),
                       guests,at,20+(i%4)*8,i%vipModulo==0);
    }
}
int Engine::addReservation(const std::string& name,int guests,int arrival,int duration,bool vip){
    if(name.empty()||guests<1||guests>16||arrival<0||duration<1)
        throw std::invalid_argument("Name, 1..16 guests, time >= 0, and duration >= 1 required");
    Reservation r;r.id=nextReservationId_++;r.guest=name;r.guests=guests;
    r.bookedMinute=arrival;r.duration=duration;r.vip=vip;reservations_.push_back(r);
    return r.id;
}
void Engine::seat(Reservation& r,Table& t){
    t.reservationId=r.id;r.tableId=t.id;r.seatedMinute=minute_;r.status="Seated";
    const std::vector<std::string>dishes={"Paneer Tikka","Veg Biryani","Pasta Alfredo",
        "Dal Makhani","Masala Dosa","Hakka Noodles","Thali Combo"};
    int duration=5+(r.guests*2)+(r.id%9);
    addOrder(r.id,dishes[(r.id-1)%dishes.size()],duration,r.vip?3:1);
}
void Engine::allocateTables(){
    std::vector<int>waiting,free;
    for(size_t i=0;i<reservations_.size();++i){const auto& r=reservations_[i];
        if(r.status=="Waiting"&&r.bookedMinute<=minute_)waiting.push_back((int)i);}
    for(size_t i=0;i<tables_.size();++i){const auto& t=tables_[i];
        if(t.reservationId<0&&!t.outOfService)free.push_back((int)i);}
    std::stable_sort(waiting.begin(),waiting.end(),[&](int a,int b){
        auto& A=reservations_[a];auto& B=reservations_[b];
        if(A.vip!=B.vip)return A.vip>B.vip;
        if(A.bookedMinute!=B.bookedMinute)return A.bookedMinute<B.bookedMinute;
        return A.id<B.id;
    });
    if(seatPolicy_==SeatPolicy::FirstFit){
        // Valid baseline: oldest / VIP first, first available capacity-sufficient table.
        for(int ri:waiting)for(int ti:free){
            if(tables_[ti].reservationId<0&&tables_[ti].seats>=reservations_[ri].guests){
                seat(reservations_[ri],tables_[ti]);break;
            }
        }
        return;
    }
    // Maximum bipartite matching with capacity-feasible edges. Adjacent tables ordered
    // by seat waste so augmenting paths prefer a snug fit where feasible.
    std::vector<std::vector<int>>adj(waiting.size());
    for(size_t i=0;i<waiting.size();++i){
        for(size_t j=0;j<free.size();++j)if(tables_[free[j]].seats>=reservations_[waiting[i]].guests)
            adj[i].push_back((int)j);
        std::stable_sort(adj[i].begin(),adj[i].end(),[&](int a,int b){
            return tables_[free[a]].seats<tables_[free[b]].seats;});
    }
    auto match=daa::bipartiteMatch(adj,(int)free.size());
    for(size_t i=0;i<match.size();++i)if(match[i]>=0)
        seat(reservations_[waiting[i]],tables_[free[match[i]]]);
}
int Engine::addOrder(int reservationId,const std::string& dish,int minutes,int priority){
    if(dish.empty()||minutes<1||minutes>240||priority<1||priority>5)
        throw std::invalid_argument("Dish, prep 1..240 min, priority 1..5 required");
    auto it=std::find_if(reservations_.begin(),reservations_.end(),[&](auto& r){return r.id==reservationId&&r.status=="Seated";});
    if(it==reservations_.end())throw std::invalid_argument("Order requires a seated reservation");
    Order o;o.id=nextOrderId_++;o.reservationId=reservationId;o.tableId=it->tableId;
    o.dish=dish;o.prepTotal=minutes;o.remaining=minutes;o.priority=priority;o.createdMinute=minute_;
    orders_.push_back(o);return o.id;
}
bool Engine::cancelReservation(int id){
    auto it=std::find_if(reservations_.begin(),reservations_.end(),[&](auto& r){return r.id==id;});
    if(it==reservations_.end()||it->status=="Completed"||it->status=="Cancelled")return false;
    for(auto& t:tables_)if(t.reservationId==id)t.reservationId=-1;
    for(auto& o:orders_)if(o.reservationId==id&&o.status!="Served"){
        // Cancelled jobs are removed; no chef remains reserved.
        o.status="Served";o.readyMinute=minute_;}
    it->status="Cancelled";it->tableId=-1;allocateTables();return true;
}
void Engine::clearReservations(){
    reservations_.clear();orders_.clear();for(auto& t:tables_)t.reservationId=-1;
    nextReservationId_=1;nextOrderId_=1;
}
void Engine::releaseTables(){
    for(auto& r:reservations_)if(r.status=="Seated"&&minute_>=r.seatedMinute+r.duration){
        r.status="Completed";
        for(auto& t:tables_)if(t.reservationId==r.id)t.reservationId=-1;
        // Orders may continue after a customer leaves; remove from kitchen queue for consistency.
        for(auto& o:orders_)if(o.reservationId==r.id&&o.status!="Served")o.status="Served";
    }
}
void Engine::processKitchen(){
    // Three chefs; each chef processes one job simultaneously.
    for(auto& o:orders_)if(o.status=="Cooking"){
        if(--o.remaining<=0){o.remaining=0;o.status="Ready";o.readyMinute=minute_;o.chefId=-1;}}
    for(auto& o:orders_)if(o.status=="Ready"&&minute_-o.readyMinute>=2)o.status="Served";
    int active=0;for(auto& o:orders_)if(o.status=="Cooking")++active;
    while(active<3){
        auto best=orders_.end();
        for(auto it=orders_.begin();it!=orders_.end();++it){if(it->status!="Queued")continue;
            if(best==orders_.end()){best=it;continue;}
            if(kitchenPolicy_==KitchenPolicy::ShortestJobFirst){
                if(it->remaining<best->remaining||
                   (it->remaining==best->remaining&&it->createdMinute<best->createdMinute))best=it;
            }else if(kitchenPolicy_==KitchenPolicy::Priority){
                if(it->priority>best->priority||
                   (it->priority==best->priority&&it->createdMinute<best->createdMinute))best=it;
            }else if(it->createdMinute<best->createdMinute)best=it;
        }
        if(best==orders_.end())break;
        best->status="Cooking";best->chefId=active+1;++active;
    }
}
void Engine::step(int minutes){
    if(minutes<0||minutes>5000)throw std::invalid_argument("Step must be 0..5000 minutes");
    for(int m=0;m<minutes;++m){++minute_;releaseTables();allocateTables();processKitchen();}
}
Metrics Engine::metrics() const{
    Metrics m;int waitTotal=0,count=0;
    for(const auto& t:tables_)if(!t.outOfService){++m.usableTables;m.totalSeats+=t.seats;
        if(t.reservationId!=-1){++m.activeTables;auto r=std::find_if(reservations_.begin(),reservations_.end(),[&](auto& rr){return rr.id==t.reservationId;});
            if(r!=reservations_.end())m.occupiedSeats+=r->guests;}}
    for(const auto& r:reservations_){
        if(r.status=="Waiting"&&r.bookedMinute<=minute_){++m.waiting;waitTotal+=minute_-r.bookedMinute;++count;}
        if(r.status=="Seated")++m.seated;
        if(r.status=="Completed")++m.completed;
        if(r.seatedMinute>=0){waitTotal+=r.seatedMinute-r.bookedMinute;++count;}
    }
    for(const auto& o:orders_){if(o.status=="Queued")++m.queue;
        if(o.status=="Cooking")++m.cooking;
        if(o.status=="Served"){
            // Orders of cancelled reservations are not revenue.
            auto r=std::find_if(reservations_.begin(),reservations_.end(),[&](auto& rr){return rr.id==o.reservationId;});
            if(r!=reservations_.end()&&r->status!="Cancelled"&&o.remaining==0){++m.served;m.revenue+=220+o.prepTotal*12;}
        }}
    m.averageWait=count?(double)waitTotal/count:0.;
    m.utilization=m.usableTables?100.0*m.activeTables/m.usableTables:0.;
    return m;
}
std::vector<Comparison> Engine::compare(int steps)const{
    std::vector<Comparison>results;
    for(auto sc:{Scenario::Normal,Scenario::Rush,Scenario::Shortage})
    for(auto seat:{SeatPolicy::FirstFit,SeatPolicy::BestFitMatching})
    for(auto kitchen:{KitchenPolicy::FIFO,KitchenPolicy::ShortestJobFirst,KitchenPolicy::Priority}){
        Engine test;test.reset(sc);test.setSeatPolicy(seat);test.setKitchenPolicy(kitchen);
        test.clearReservations(); // Re-seed under the selected strategy to compare equivalent initial states.
        if(sc==Scenario::Normal)test.seed(18,7,6);
        else if(sc==Scenario::Rush)test.seed(44,2,7);
        else test.seed(31,3,5);
        test.allocateTables();test.step(steps);auto m=test.metrics();
        results.push_back({sc,seat,kitchen,m.served,m.completed,m.waiting,m.averageWait,m.utilization});
    }return results;
}
std::vector<int> Engine::pathToTable(int tableId)const{
    // Restaurant service graph: 0 kitchen, 1 central aisle, 2 west aisle,
    // 3 east aisle, 4..15 tables (intermediate nodes). All edge weights positive.
    if(tableId<1||tableId>(int)tables_.size())return {};
    int n=4+(int)tables_.size();std::vector<std::vector<std::pair<int,int>>>g(n);
    auto edge=[&](int a,int b,int w){g[a].push_back({b,w});g[b].push_back({a,w});};
    edge(0,1,4);edge(1,2,6);edge(1,3,6);edge(2,3,8);
    for(const auto& t:tables_){int node=3+t.id;
        int corridor=(t.id%4==1||t.id%4==2)?2:3;
        edge(corridor,node,3+((t.id-1)/4)*4+std::abs((t.id-1)%4-1)*2);
        if(t.id>=5)edge(node,node-4,7);
    }
    int target=tableId+3;std::vector<int>dist(n,INT_MAX),prev(n,-1);
    using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    dist[0]=0;q.push({0,0});
    while(!q.empty()){auto [du,u]=q.top();q.pop();if(du!=dist[u])continue;
        for(auto [v,w]:g[u])if(dist[v]>du+w){dist[v]=du+w;prev[v]=u;q.push({dist[v],v});}}
    std::vector<int>path;for(int at=target;at!=-1;at=prev[at])path.push_back(at);
    std::reverse(path.begin(),path.end());return path;
}
int Engine::pathDistance(int tableId)const{
    auto path=pathToTable(tableId);if(path.empty())return -1;
    // Match edge weights in pathToTable, including optional vertical table connectors.
    int distance=0;
    for(size_t i=1;i<path.size();++i){int a=path[i-1],b=path[i];
        if((a==0&&b==1)||(a==1&&b==0))distance+=4;
        else if((a==1&&(b==2||b==3))||(b==1&&(a==2||a==3)))distance+=6;
        else if((a==2&&b==3)||(a==3&&b==2))distance+=8;
        else if(a>=4&&b>=4)distance+=7;
        else {int t=(a>=4?a-3:b-3);distance+=3+((t-1)/4)*4+std::abs((t-1)%4-1)*2;}
    }return distance;
}
void Engine::restore(int minute,Scenario sc,KitchenPolicy kitchen,SeatPolicy seating,
                     const std::vector<Table>& t,const std::vector<Reservation>& r,
                     const std::vector<Order>& o){
    if(minute<0||t.size()>200||r.size()>10000||o.size()>20000)throw std::invalid_argument("Invalid session");
    for(const auto& table:t)if(table.seats<1||table.id<1)throw std::invalid_argument("Invalid table");
    minute_=minute;scenario_=sc;kitchenPolicy_=kitchen;seatPolicy_=seating;
    tables_=t;reservations_=r;orders_=o;
    nextReservationId_=1;nextOrderId_=1;
    for(const auto& x:r)nextReservationId_=std::max(nextReservationId_,x.id+1);
    for(const auto& x:o)nextOrderId_=std::max(nextOrderId_,x.id+1);
}
} // namespace restaurant
