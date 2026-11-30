#pragma once
#include <string>
#include <vector>
#include <utility>
#include <tuple>
#include <cstdint>

namespace daa {
struct SortStats { long long comparisons = 0, swaps = 0; };
void mergeSort(std::vector<int>& a, SortStats* stats = nullptr);
void quickSort(std::vector<int>& a, SortStats* stats = nullptr);
int binarySearchIterative(const std::vector<int>& a, int key);
int binarySearchRecursive(const std::vector<int>& a, int key);
int maximumSubarray(const std::vector<int>& a);
long long fastPower(long long x, unsigned int n, long long modulus = 1000000007LL);
int findCelebrity(const std::vector<std::vector<int>>& knows);
std::vector<std::vector<long long>> strassen2x2(const std::vector<std::vector<long long>>& a,
                                                const std::vector<std::vector<long long>>& b);
struct Interval { int start, end; };
std::vector<int> activitySelection(const std::vector<Interval>& intervals);
int intervalPartitioning(const std::vector<Interval>& intervals);
std::vector<std::pair<char, std::string>> huffmanCodes(const std::string& text);
std::vector<int> dijkstra(const std::vector<std::vector<std::pair<int, int>>>& graph, int source);
int primMST(const std::vector<std::vector<std::pair<int, int>>>& graph);
int kruskalMST(int vertices, std::vector<std::tuple<int,int,int>> edges);
int knapsack01(const std::vector<int>& weights, const std::vector<int>& values, int capacity);
long long matrixChainOrder(const std::vector<int>& dimensions);
int longestCommonSubsequence(const std::string& a, const std::string& b);
double optimalBST(const std::vector<double>& successProbabilities);
std::vector<long long> bellmanFord(int n, const std::vector<std::tuple<int,int,int>>& edges, int source);
std::vector<std::vector<int>> floydWarshall(std::vector<std::vector<int>> dist);
int tspHeldKarp(const std::vector<std::vector<int>>& cost);
int nQueens(int n);
bool subsetSum(std::vector<int> nums, int target);
enum class BoundPolicy { FIFO, LIFO, BestBound };
int branchAndBoundKnapsack(const std::vector<int>& weights, const std::vector<int>& values,
                           int capacity, BoundPolicy policy);
int fordFulkerson(std::vector<std::vector<int>> capacity, int source, int sink);
std::vector<int> bipartiteMatch(const std::vector<std::vector<int>>& adjacency, int rightSize);
long long chineseRemainder(const std::vector<int>& residues, const std::vector<int>& moduli);
std::vector<int> naiveSearch(const std::string& text, const std::string& pattern);
std::vector<int> rabinKarp(const std::string& text, const std::string& pattern);
std::vector<int> kmpSearch(const std::string& text, const std::string& pattern);
std::vector<int> finiteAutomatonSearch(const std::string& text, const std::string& pattern);
std::vector<int> parseNumbers(const std::string& text);
std::string join(const std::vector<int>& nums);
} // namespace daa
