#include <climits>
#include <tuple>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

// Project 49: Restaurant Reservation Table and Kitchen Workflow Optimizer
struct Reservation { int id; string customer; int guests; int arrival; int duration; int priority; int table=-1; };
struct Table { int id; int seats; int availableAt=0; };
struct Order { int id; int reservationId; string item; int station; int prepMinutes; int priority; int start=0; int finish=0; };
struct Edge { int to, weight; };

namespace algo {
// Student-implemented sorting and searching algorithms.
template<class T> void mergeSort(vector<T>& a) {
 if(a.size()<2) return; size_t m=a.size()/2; vector<T> l(a.begin(),a.begin()+m),r(a.begin()+m,a.end()); mergeSort(l); mergeSort(r);
 size_t i=0,j=0,k=0; while(i<l.size()&&j<r.size()) a[k++]=(l[i]<r[j]?l[i++]:r[j++]); while(i<l.size())a[k++]=l[i++]; while(j<r.size())a[k++]=r[j++];
}
template<class T> void quickSort(vector<T>& a,int lo,int hi){ if(lo>=hi)return; T p=a[lo+(hi-lo)/2]; int i=lo,j=hi; while(i<=j){while(a[i]<p)i++;while(a[j]>p)j--;if(i<=j)swap(a[i++],a[j--]);}if(lo<j)quickSort(a,lo,j);if(i<hi)quickSort(a,i,hi); }
int binaryIter(const vector<int>& a,int x){int l=0,r=(int)a.size()-1;while(l<=r){int m=l+(r-l)/2;if(a[m]==x)return m;if(a[m]<x)l=m+1;else r=m-1;}return -1;}
int binaryRec(const vector<int>&a,int x,int l,int r){if(l>r)return -1;int m=l+(r-l)/2;if(a[m]==x)return m;return a[m]<x?binaryRec(a,x,m+1,r):binaryRec(a,x,l,m-1);}
long long fastPower(long long a,unsigned n){long long r=1;while(n){if(n&1)r*=a;a*=a;n>>=1;}return r;}
long long maxSubarray(const vector<int>&a){long long best=LLONG_MIN,cur=0;for(int x:a){cur=max<long long>(x,cur+x);best=max(best,cur);}return a.empty()?0:best;}
int celebrity(const vector<vector<int>>& knows){int n=knows.size();if(!n)return -1;int c=0;for(int i=1;i<n;i++)if(knows[c][i])c=i;for(int i=0;i<n;i++)if(i!=c&&(knows[c][i]||!knows[i][c]))return -1;return c;}
vector<int> dijkstra(const vector<vector<Edge>>&g,int s){const int INF=1e9;vector<int>d(g.size(),INF);priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>q;d[s]=0;q.push({0,s});while(!q.empty()){auto [du,u]=q.top();q.pop();if(du!=d[u])continue;for(auto e:g[u])if(e.weight>=0&&d[e.to]>du+e.weight){d[e.to]=du+e.weight;q.push({d[e.to],e.to});}}return d;}
vector<int> bellmanFord(int n,const vector<tuple<int,int,int>>&es,int s){const int INF=1e9;vector<int>d(n,INF);d[s]=0;for(int i=1;i<n;i++){bool change=false;for(auto [u,v,w]:es)if(d[u]!=INF&&d[v]>d[u]+w)d[v]=d[u]+w,change=true;if(!change)break;}for(auto [u,v,w]:es)if(d[u]!=INF&&d[v]>d[u]+w)throw runtime_error("Negative cycle detected");return d;}
vector<vector<int>> floydWarshall(vector<vector<int>>d){int n=d.size();for(int k=0;k<n;k++)for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(d[i][k]<100000000&&d[k][j]<100000000)d[i][j]=min(d[i][j],d[i][k]+d[k][j]);return d;}
// Kruskal MST; edges are (weight,u,v).
int kruskal(int n,vector<tuple<int,int,int>> e){sort(e.begin(),e.end());vector<int>p(n),sz(n,1);iota(p.begin(),p.end(),0);function<int(int)>f=[&](int x){return p[x]==x?x:p[x]=f(p[x]);};int total=0;for(auto [w,u,v]:e){u=f(u);v=f(v);if(u!=v){if(sz[u]<sz[v])swap(u,v);p[v]=u;sz[u]+=sz[v];total+=w;}}return total;}
// Greedy interval scheduling: returns number of non-overlapping tasks.
int activitySelection(vector<pair<int,int>> a){sort(a.begin(),a.end(),[](auto x,auto y){return x.second<y.second;});int count=0,last=INT_MIN;for(auto [s,e]:a)if(s>=last){count++;last=e;}return count;}
// 0/1 knapsack dynamic programming.
int knapsack01(const vector<int>&w,const vector<int>&v,int cap){vector<int>dp(cap+1);for(size_t i=0;i<w.size();i++)for(int c=cap;c>=w[i];c--)dp[c]=max(dp[c],dp[c-w[i]]+v[i]);return dp[cap];}
int lcs(string a,string b){vector<vector<int>>d(a.size()+1,vector<int>(b.size()+1));for(size_t i=1;i<=a.size();i++)for(size_t j=1;j<=b.size();j++)d[i][j]=a[i-1]==b[j-1]?d[i-1][j-1]+1:max(d[i-1][j],d[i][j-1]);return d.back().back();}
vector<int> kmpPrefix(const string&p){vector<int>pi(p.size());for(int i=1,j=0;i<(int)p.size();i++){while(j&&p[i]!=p[j])j=pi[j-1];if(p[i]==p[j])j++;pi[i]=j;}return pi;}
vector<int> kmp(const string&s,const string&p){vector<int>out;if(p.empty())return out;auto pi=kmpPrefix(p);for(int i=0,j=0;i<(int)s.size();i++){while(j&&s[i]!=p[j])j=pi[j-1];if(s[i]==p[j])j++;if(j==(int)p.size()){out.push_back(i-j+1);j=pi[j-1];}}return out;}
vector<int> naiveMatch(const string&s,const string&p){vector<int>o;if(p.empty())return o;for(int i=0;i+(int)p.size()<=(int)s.size();i++)if(s.compare(i,p.size(),p)==0)o.push_back(i);return o;}
// Rabin-Karp with verification to protect against hash collisions.
vector<int> rabinKarp(const string&s,const string&p){vector<int>o;int n=s.size(),m=p.size();if(!m||m>n)return o;const long long mod=1000000007,base=257;long long ph=0,sh=0,pow=1;for(int i=0;i<m;i++){ph=(ph*base+(unsigned char)p[i])%mod;sh=(sh*base+(unsigned char)s[i])%mod;if(i<m-1)pow=pow*base%mod;}for(int i=0;i<=n-m;i++){if(ph==sh&&s.compare(i,m,p)==0)o.push_back(i);if(i<n-m){sh=((sh-(unsigned char)s[i]*pow%mod+mod)%mod*base+(unsigned char)s[i+m])%mod;}}return o;}
// N-Queens count (small n); sum-of-subsets and backtracking knapsack helpers.
long long nQueens(int n){long long count=0;function<void(int,int,int,int)>dfs=[&](int r,int cols,int d1,int d2){if(r==n){count++;return;}for(int c=0;c<n;c++)if(!(cols>>c&1)&&!(d1>>(r-c+n-1)&1)&&!(d2>>(r+c)&1))dfs(r+1,cols|1<<c,d1|1<<(r-c+n-1),d2|1<<(r+c));};if(n>=1&&n<=14)dfs(0,0,0,0);return count;}
bool sumSubset(const vector<int>&a,int target,int i=0){if(target==0)return true;if(i==(int)a.size()||target<0)return false;return sumSubset(a,target-a[i],i+1)||sumSubset(a,target,i+1);}
// Chinese remainder theorem for pairwise coprime positive moduli.
long long egcd(long long a,long long b,long long&x,long long&y){if(!b){x=1;y=0;return a;}long long x1,y1,g=egcd(b,a%b,x1,y1);x=y1;y=x1-(a/b)*y1;return g;}
long long crt(const vector<long long>&r,const vector<long long>&m){if(r.size()!=m.size()||r.empty())throw runtime_error("CRT input mismatch");long long M=1;for(auto x:m){if(x<=1||M>LLONG_MAX/x)throw runtime_error("Invalid/overflowing CRT modulus");M*=x;}long long ans=0;for(size_t i=0;i<m.size();i++){long long Mi=M/m[i],x,y;if(egcd(Mi,m[i],x,y)!=1)throw runtime_error("Moduli must be pairwise coprime");ans=(ans+((r[i]%m[i]+m[i])%m[i])*((x%m[i]+m[i])%m[i])%M*Mi)%M;}return (ans%M+M)%M;}
}

class RestaurantSystem {
 vector<Table> tables; vector<Reservation> reservations; vector<Order> orders; int nextRes=1,nextOrder=1;
public:
 void addTable(int id,int seats){if(id<=0||seats<=0)throw runtime_error("Table id and seats must be positive");for(auto&t:tables)if(t.id==id)throw runtime_error("Duplicate table id");tables.push_back({id,seats,0});}
 void addReservation(string name,int guests,int arrival,int duration,int priority){if(name.empty()||guests<=0||arrival<0||duration<=0||priority<1||priority>5)throw runtime_error("Invalid reservation: check name, guests, time, duration and priority (1-5)");reservations.push_back({nextRes++,name,guests,arrival,duration,priority,-1});}
 void addOrder(int rid,string item,int station,int prep,int priority){bool exists=false;for(auto&r:reservations)if(r.id==rid)exists=true;if(!exists||item.empty()||station<1||prep<=0||priority<1||priority>5)throw runtime_error("Invalid order or reservation ID");orders.push_back({nextOrder++,rid,item,station,prep,priority,0,0});}
 void schedule(){for(auto&r:reservations){int best=-1,bestWait=INT_MAX;for(int i=0;i<(int)tables.size();i++)if(tables[i].seats>=r.guests){int start=max(r.arrival,tables[i].availableAt),wait=start-r.arrival;if(wait<bestWait){best=i;bestWait=wait;}}if(best>=0){r.table=tables[best].id;tables[best].availableAt=max(r.arrival,tables[best].availableAt)+r.duration;} }
 // Per kitchen station, high-priority orders first; ties use arrival-independent order ID for determinism.
 unordered_map<int,int> stationFree;vector<int>idx(orders.size());iota(idx.begin(),idx.end(),0);stable_sort(idx.begin(),idx.end(),[&](int a,int b){if(orders[a].priority!=orders[b].priority)return orders[a].priority>orders[b].priority;return orders[a].id<orders[b].id;});for(int i:idx){auto&o=orders[i];o.start=stationFree[o.station];o.finish=o.start+o.prepMinutes;stationFree[o.station]=o.finish;}}
 void show()const{cout<<"\n=== RESTAURANT RESERVATIONS ===\n";cout<<"ID  Customer             Guests Arrival Duration Priority Table Status\n";for(auto&r:reservations)cout<<r.id<<"   "<<r.customer<<string(max(1,20-(int)r.customer.size()),' ')<<r.guests<<"     "<<r.arrival<<"      "<<r.duration<<"       "<<r.priority<<"       "<<(r.table<0?"NONE":to_string(r.table))<<"   "<<(r.table<0?"WAITLIST":"SEATED")<<"\n";cout<<"\n=== KITCHEN WORKFLOW ===\n";cout<<"Order Reservation Item Station Start Finish\n";for(auto&o:orders)cout<<o.id<<"     "<<o.reservationId<<"          "<<o.item<<"   "<<o.station<<"       "<<o.start<<"     "<<o.finish<<"\n";}
 void exportCsv(const string&path)const{ofstream f(path);if(!f)throw runtime_error("Cannot open CSV output");f<<"reservation_id,customer,guests,arrival,duration,priority,table,status\n";for(auto&r:reservations)f<<r.id<<",\""<<r.customer<<"\","<<r.guests<<","<<r.arrival<<","<<r.duration<<","<<r.priority<<","<<(r.table<0?"":to_string(r.table))<<","<<(r.table<0?"WAITLIST":"SEATED")<<"\n";f<<"\norder_id,reservation_id,item,station,start,finish\n";for(auto&o:orders)f<<o.id<<","<<o.reservationId<<",\""<<o.item<<"\","<<o.station<<","<<o.start<<","<<o.finish<<"\n";}
 void demo(){addTable(1,2);addTable(2,4);addTable(3,6);addReservation("Asha",2,0,60,3);addReservation("Kabir",4,5,50,5);addReservation("Meera",5,10,45,2);addReservation("Dev",3,15,40,4);addOrder(1,"Soup",1,8,2);addOrder(1,"Pasta",2,18,3);addOrder(2,"Thali",1,20,5);addOrder(3,"Salad",2,7,1);addOrder(4,"Pizza",1,15,4);schedule();}
};

void algorithmsMenu(){using namespace algo;cout<<"\n=== DAA ALGORITHM WORKBENCH ===\n";cout<<"1 Sorting/searching benchmark\n2 String matching comparison\n3 Graph shortest paths demo\n4 Dynamic programming/backtracking demo\n5 CRT utility demo\nChoice: ";int c;if(!(cin>>c)){cin.clear();cin.ignore(10000,'\n');return;}if(c==1){vector<int>a={9,2,8,3,7,4,6,1,5};auto b=a;auto t=chrono::steady_clock::now();mergeSort(a);auto t2=chrono::steady_clock::now();quickSort(b,0,(int)b.size()-1);auto t3=chrono::steady_clock::now();cout<<"Merge sort: ";for(int x:a)cout<<x<<' ';cout<<" time(us)="<<chrono::duration_cast<chrono::microseconds>(t2-t).count()<<"\nQuick sort: ";for(int x:b)cout<<x<<' ';cout<<" time(us)="<<chrono::duration_cast<chrono::microseconds>(t3-t2).count()<<"\nSearch 7 iterative index="<<binaryIter(a,7)<<", recursive index="<<binaryRec(a,7,0,a.size()-1)<<"\n";}else if(c==2){string s="reservation soup pasta soup salad soup",p="soup";for(auto pair:vector<pair<string,vector<int>>>{{"Naive",naiveMatch(s,p)},{"Rabin-Karp",rabinKarp(s,p)},{"KMP",kmp(s,p)}}){cout<<pair.first<<" positions: ";for(int x:pair.second)cout<<x<<' ';cout<<"\n";}cout<<"Finite automaton: implement as DFA transition table; see report for design and complexity.\n";}else if(c==3){vector<vector<Edge>>g(5);auto add=[&](int u,int v,int w){g[u].push_back({v,w});g[v].push_back({u,w});};add(0,1,4);add(0,2,2);add(2,1,1);add(1,3,5);add(2,3,8);add(3,4,2);auto d=dijkstra(g,0);cout<<"Distances from kitchen node 0: ";for(int x:d)cout<<(x>=100000000?-1:x)<<' ';cout<<"\nMST cost (Kruskal): "<<kruskal(5,{{4,0,1},{2,0,2},{1,2,1},{5,1,3},{8,2,3},{2,3,4}})<<"\n";}else if(c==4){cout<<"0/1 knapsack max value="<<knapsack01({2,3,4},{4,5,7},5)<<"\nLCS(restaurant, restraint)="<<lcs("restaurant","restraint")<<"\nN-Queens solutions n=8: "<<nQueens(8)<<"\nSubset {3,4,7,9}, target 11: "<<(sumSubset({3,4,7,9},11)?"true":"false")<<"\nMax subarray sum [-2,3,-1,4,-5]="<<maxSubarray({-2,3,-1,4,-5})<<"\n";}else if(c==5){cout<<"CRT x=2 mod 3, x=3 mod 5, x=2 mod 7 -> "<<crt({2,3,2},{3,5,7})<<"\n";}else cout<<"Invalid choice.\n";}
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);RestaurantSystem app;while(true){cout<<"\n===============================================\n PROJECT 49: RESTAURANT RESERVATION & KITCHEN OPTIMIZER\n===============================================\n1. Load built-in demo data and schedule\n2. Run DAA algorithm workbench\n3. Export last demo schedule to CSV\n0. Exit\nChoice: ";int choice;if(!(cin>>choice))break;try{if(choice==0)break;if(choice==1){app.demo();app.show();cout<<"\nDemo schedule created.\n";}else if(choice==2)algorithmsMenu();else if(choice==3){app.exportCsv("restaurant_schedule.csv");cout<<"Exported restaurant_schedule.csv in the current directory.\n";}else cout<<"Invalid option. Choose 0-3.\n";}catch(const exception&e){cerr<<"Error: "<<e.what()<<"\n";}}cout<<"Good luck with Project 49!\n";return 0;}
