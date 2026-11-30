#include "algorithms.hpp"
#include "engine.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>
#include <string>
#include <climits>

static int checks=0;
#define CHECK(cond) do { ++checks; if(!(cond)) { std::cerr << "CHECK FAILED at " << __FILE__ << ":" << __LINE__ << ": " << #cond << "\n"; return 1; } } while(0)

int main(){
    using namespace daa;
    std::mt19937 rng(42);std::uniform_int_distribution<int>dist(-10000,10000);
    for(int length=0;length<=150;++length){
        std::vector<int>a(length);for(int& x:a)x=dist(rng);auto expected=a;
        std::sort(expected.begin(),expected.end());auto merge=a,quick=a;
        mergeSort(merge);quickSort(quick);
        CHECK(merge==expected);CHECK(quick==expected);
        for(int i=0;i<length;++i){CHECK(binarySearchIterative(merge,merge[i])>=0);
            CHECK(binarySearchRecursive(merge,merge[i])>=0);}
        CHECK(binarySearchIterative(merge,INT_MAX)==-1);
        CHECK(binarySearchRecursive(merge,INT_MAX)==-1);
    }
    CHECK(maximumSubarray({-2,1,-3,4,-1,2,1,-5,4})==6);
    CHECK(maximumSubarray({-7,-3,-9})==-3);
    CHECK(fastPower(2,10,1000000007)==1024);
    CHECK(findCelebrity({{0,1,1},{0,0,0},{1,1,0}})==1);
    auto C=strassen2x2({{1,2},{3,4}},{{5,6},{7,8}});
    CHECK(C[0][0]==19&&C[0][1]==22&&C[1][0]==43&&C[1][1]==50);
    CHECK(activitySelection({{1,3},{2,5},{3,7},{6,9},{8,10}}).size()==3);
    CHECK(intervalPartitioning({{0,5},{1,3},{2,6},{4,8}})==3);
    CHECK(huffmanCodes("BANANA").size()==3);
    std::vector<std::vector<std::pair<int,int>>>g(3);
    g[0]={{1,5},{2,10}};g[1]={{0,5},{2,2}};g[2]={{0,10},{1,2}};
    CHECK(dijkstra(g,0)[2]==7);CHECK(primMST(g)==7);
    CHECK(kruskalMST(3,{{5,0,1},{10,0,2},{2,1,2}})==7);
    CHECK(knapsack01({1,3,4,5},{1,4,5,7},7)==9);
    CHECK(matrixChainOrder({10,30,5,60})==4500);
    CHECK(longestCommonSubsequence("AGGTAB","GXTXAYB")==4);
    CHECK(optimalBST({0.15,0.1,0.05,0.1,0.2})>0);
    auto bf=bellmanFord(4,{{0,1,3},{1,2,-2},{2,3,4}},0);
    CHECK(bf[3]==5);
    auto fw=floydWarshall({{0,3,100000000},{100000000,0,2},{4,100000000,0}});
    CHECK(fw[0][2]==5);
    CHECK(tspHeldKarp({{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}})==80);
    CHECK(nQueens(4)==2);CHECK(nQueens(8)==92);
    CHECK(subsetSum({3,34,4,12,5,2},9));CHECK(!subsetSum({3,34,4,12,5,2},30));
    for(auto mode:{BoundPolicy::FIFO,BoundPolicy::LIFO,BoundPolicy::BestBound})
        CHECK(branchAndBoundKnapsack({1,3,4,5},{1,4,5,7},7,mode)==9);
    CHECK(fordFulkerson({{0,16,13,0,0,0},{0,0,10,12,0,0},
        {0,4,0,0,14,0},{0,0,9,0,0,20},{0,0,0,7,0,4},{0,0,0,0,0,0}},0,5)==23);
    auto match=bipartiteMatch({{0,1},{0},{1,2},{2}},3);
    CHECK(std::count_if(match.begin(),match.end(),[](int x){return x>=0;})==3);
    CHECK(chineseRemainder({2,3,2},{3,5,7})==23);
    for(const std::string& text:{"bananana","aaaaaaaaaa","abcabcabc","a","","AbCabc"}){
        for(const std::string& pattern:{"ana","aa","abc","a","Ab","nope"}){
            auto target=naiveSearch(text,pattern);
            CHECK(kmpSearch(text,pattern)==target);
            CHECK(rabinKarp(text,pattern)==target);
            CHECK(finiteAutomatonSearch(text,pattern)==target);
        }
    }
    {
        restaurant::Engine e;
        CHECK(e.tables().size()==12);CHECK(e.reservations().size()==18);
        auto m=e.metrics();CHECK(m.seated>0);CHECK(m.activeTables<=12);
        CHECK(e.pathToTable(9).front()==0);CHECK(e.pathToTable(9).back()==12);
        CHECK(e.pathDistance(9)>0);
        e.step(30);auto m30=e.metrics();CHECK(m30.completed>0||m30.seated>0);
        e.reset(restaurant::Scenario::Shortage);
        auto shortm=e.metrics();CHECK(shortm.usableTables==8);
        e.step(100);CHECK(e.metrics().completed>0);
        e.reset(restaurant::Scenario::Normal);
        e.clearReservations();
        CHECK(e.reservations().empty());
        int id=e.addReservation("Test Guest",4,0,10,true);e.allocateTables();
        CHECK(e.reservations()[0].status=="Seated");
        CHECK(e.cancelReservation(id));CHECK(e.metrics().seated==0);
        e.setSeatPolicy(restaurant::SeatPolicy::FirstFit);
        for(int i=0;i<12;++i)e.addReservation("Guest",2,0,25,false);
        e.allocateTables();CHECK(e.metrics().seated==12);
        CHECK(e.metrics().activeTables==12);
    }
    {
        restaurant::Engine e;auto comparisons=e.compare(90);
        CHECK(comparisons.size()==18);
        for(const auto& c:comparisons){CHECK(c.averageWait>=0);
            CHECK(c.utilization>=0&&c.utilization<=100);}
    }
    std::cout << "PASS: " << checks << " deterministic checks, including "
              << "algorithms, capacity, kitchen, shortest paths and 18 scenario runs.\n";
    return 0;
}
