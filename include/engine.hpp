#pragma once
#include <string>
#include <vector>

namespace restaurant {
enum class Scenario { Normal, Rush, Shortage };
enum class KitchenPolicy { FIFO, ShortestJobFirst, Priority };
enum class SeatPolicy { BestFitMatching, FirstFit };
struct Table {
    int id=0, seats=0, x=0, y=0;
    int reservationId=-1;
    bool outOfService=false;
};
struct Reservation {
    int id=0;std::string guest;
    int guests=0, bookedMinute=0, duration=30;
    bool vip=false;
    // Waiting, Seated, Completed, Cancelled
    std::string status="Waiting";
    int tableId=-1, seatedMinute=-1;
};
struct Order {
    int id=0,reservationId=0,tableId=0;
    std::string dish="";
    int prepTotal=0,remaining=0,priority=1,createdMinute=0,readyMinute=-1,chefId=-1;
    // Queued, Cooking, Ready, Served
    std::string status="Queued";
};
struct Metrics {
    int waiting=0,seated=0,completed=0,queue=0,cooking=0,served=0,activeTables=0,usableTables=0;
    int occupiedSeats=0,totalSeats=0;
    double averageWait=0,utilization=0;
    int revenue=0;
};
struct Comparison {
    Scenario scenario=Scenario::Normal;
    SeatPolicy seating=SeatPolicy::BestFitMatching;
    KitchenPolicy kitchen=KitchenPolicy::Priority;
    int served=0, completed=0, waiting=0;
    double averageWait=0, utilization=0;
};
class Engine {
public:
    Engine();
    void reset(Scenario scenario=Scenario::Normal);
    int addReservation(const std::string& guest,int guests,int arrivalMinute,int duration,bool vip);
    int addOrder(int reservationId,const std::string& dish,int minutes,int priority);
    bool cancelReservation(int id);
    void step(int minutes=1);
    void allocateTables();
    Metrics metrics() const;
    std::vector<Comparison> compare(int steps=140) const;
    std::vector<int> pathToTable(int tableId) const;
    int pathDistance(int tableId) const;
    const std::vector<Table>& tables() const {return tables_;}
    const std::vector<Reservation>& reservations() const {return reservations_;}
    const std::vector<Order>& orders() const {return orders_;}
    int minute() const {return minute_;}
    Scenario scenario() const {return scenario_;}
    KitchenPolicy kitchenPolicy() const {return kitchenPolicy_;}
    SeatPolicy seatPolicy() const {return seatPolicy_;}
    void setKitchenPolicy(KitchenPolicy policy) {kitchenPolicy_=policy;}
    void setSeatPolicy(SeatPolicy policy) {seatPolicy_=policy;}
    std::string scenarioName() const;
    static std::string scenarioName(Scenario scenario);
    void clearReservations();
    void restore(int minute,Scenario scenario,KitchenPolicy kitchen,SeatPolicy seating,
                 const std::vector<Table>& tables,const std::vector<Reservation>& reservations,
                 const std::vector<Order>& orders);
private:
    void releaseTables();
    void processKitchen();
    void seat(Reservation& reservation,Table& table);
    void seed(int count,int spacing,int vipModulo);
    int minute_=0,nextReservationId_=1,nextOrderId_=1;
    Scenario scenario_=Scenario::Normal;
    KitchenPolicy kitchenPolicy_=KitchenPolicy::Priority;
    SeatPolicy seatPolicy_=SeatPolicy::BestFitMatching;
    std::vector<Table>tables_;
    std::vector<Reservation>reservations_;
    std::vector<Order>orders_;
};
} // namespace restaurant
