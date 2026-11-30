#include "algorithms.hpp"
#include <algorithm>
#include <cmath>
#include <climits>
#include <cstdlib>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <unordered_map>

namespace daa {
void mergeSort(std::vector<int>& a, SortStats* s) {
    std::vector<int> temp(a.size());
    std::function<void(int,int)> rec = [&](int l, int r) {
        if (r-l <= 1) return;
        int m=(l+r)/2; rec(l,m); rec(m,r);
        int i=l,j=m,k=l;
        while(i<m && j<r) {
            if(s) ++s->comparisons;
            temp[k++] = (a[i]<=a[j] ? a[i++] : a[j++]);
            if(s) ++s->swaps;
        }
        while(i<m) { temp[k++]=a[i++]; if(s) ++s->swaps; }
        while(j<r) { temp[k++]=a[j++]; if(s) ++s->swaps; }
        for(int t=l;t<r;++t) a[t]=temp[t];
    };
    rec(0,(int)a.size());
}
void quickSort(std::vector<int>& a, SortStats* s) {
    if(a.empty()) return;
    std::function<void(int,int)> rec = [&](int l,int r) {
        if(l>=r) return;
        int pivot=a[l+(r-l)/2], i=l,j=r;
        while(i<=j) {
            while(i<=r) { if(s) ++s->comparisons; if(a[i]>=pivot)break; ++i; }
            while(j>=l) { if(s) ++s->comparisons; if(a[j]<=pivot)break; --j; }
            if(i<=j) { std::swap(a[i++],a[j--]); if(s) ++s->swaps; }
        }
        if(l<j)rec(l,j); if(i<r)rec(i,r);
    };
    rec(0,(int)a.size()-1);
}
int binarySearchIterative(const std::vector<int>& a,int key) {
    int l=0,r=(int)a.size()-1;
    while(l<=r) {int m=l+(r-l)/2; if(a[m]==key)return m; if(a[m]<key)l=m+1;else r=m-1;}
    return -1;
}
int binarySearchRecursive(const std::vector<int>& a,int key) {
    std::function<int(int,int)> f=[&](int l,int r)->int {
        if(l>r)return -1; int m=l+(r-l)/2;
        if(a[m]==key)return m;
        return a[m]<key?f(m+1,r):f(l,m-1);
    };
    return f(0,(int)a.size()-1);
}
int maximumSubarray(const std::vector<int>& a) {
    if(a.empty())return 0;
    // Divide-and-conquer recurrence T(n) = 2T(n/2) + O(n).
    std::function<int(int,int)> solve=[&](int l,int r)->int{
        if(r-l==1)return a[l];
        int m=(l+r)/2;
        int left=INT_MIN,right=INT_MIN,sum=0;
        for(int i=m-1;i>=l;--i){sum+=a[i];left=std::max(left,sum);}
        sum=0;
        for(int i=m;i<r;++i){sum+=a[i];right=std::max(right,sum);}
        return std::max({solve(l,m),solve(m,r),left+right});
    };
    return solve(0,(int)a.size());
}
long long fastPower(long long x,unsigned int n,long long mod) {
    if(mod<=0)throw std::invalid_argument("Modulus must be positive");
    long long ans=1%mod; x=(x%mod+mod)%mod;
    while(n){if(n&1)ans=ans*x%mod;x=x*x%mod;n>>=1;}
    return ans;
}
int findCelebrity(const std::vector<std::vector<int>>& k) {
    int n=(int)k.size(); if(!n)return -1;
    for(auto& row:k)if((int)row.size()!=n)throw std::invalid_argument("Square knows matrix required");
    int c=0;for(int i=1;i<n;++i)if(k[c][i])c=i;
    for(int i=0;i<n;++i)if(i!=c&&(k[c][i]||!k[i][c]))return -1;
    return c;
}
std::vector<std::vector<long long>> strassen2x2(const std::vector<std::vector<long long>>& a,
                                                const std::vector<std::vector<long long>>& b) {
    if(a.size()!=2||b.size()!=2||a[0].size()!=2||a[1].size()!=2||b[0].size()!=2||b[1].size()!=2)
        throw std::invalid_argument("Strassen demo requires 2 x 2 matrices");
    long long A=a[0][0],B=a[0][1],C=a[1][0],D=a[1][1];
    long long E=b[0][0],F=b[0][1],G=b[1][0],H=b[1][1];
    long long p1=A*(F-H),p2=(A+B)*H,p3=(C+D)*E,p4=D*(G-E),
        p5=(A+D)*(E+H),p6=(B-D)*(G+H),p7=(A-C)*(E+F);
    return {{p5+p4-p2+p6,p1+p2},{p3+p4,p1+p5-p3-p7}};
}
std::vector<int> activitySelection(const std::vector<Interval>& ints) {
    std::vector<int> ord(ints.size());std::iota(ord.begin(),ord.end(),0);
    std::stable_sort(ord.begin(),ord.end(),[&](int a,int b){return ints[a].end<ints[b].end;});
    std::vector<int> chosen;int last=INT_MIN;
    for(int i:ord)if(ints[i].start>=last){chosen.push_back(i);last=ints[i].end;}
    return chosen;
}
int intervalPartitioning(const std::vector<Interval>& ints) {
    auto v=ints;std::sort(v.begin(),v.end(),[](auto a,auto b){return a.start<b.start;});
    std::priority_queue<int,std::vector<int>,std::greater<int>> active;int mx=0;
    for(auto x:v){while(!active.empty()&&active.top()<=x.start)active.pop();active.push(x.end);mx=std::max(mx,(int)active.size());}
    return mx;
}
std::vector<std::pair<char,std::string>> huffmanCodes(const std::string& text) {
    struct Node {int freq;int ch;int left,right;};
    std::vector<Node> nodes;int freq[256]{};
    for(unsigned char c:text)freq[c]++;
    using Elem=std::pair<int,int>;
    std::priority_queue<Elem,std::vector<Elem>,std::greater<Elem>> q;
    for(int i=0;i<256;++i)if(freq[i]){nodes.push_back({freq[i],i,-1,-1});q.push({freq[i],(int)nodes.size()-1});}
    if(q.empty())return {};
    while(q.size()>1){auto [f,a]=q.top();q.pop();auto [g,b]=q.top();q.pop();
        nodes.push_back({f+g,-1,a,b});q.push({f+g,(int)nodes.size()-1});}
    int root=q.top().second;std::vector<std::pair<char,std::string>> out;
    std::function<void(int,std::string)> visit=[&](int id,std::string code){
        const auto& n=nodes[id];if(n.ch>=0){out.push_back({(char)n.ch,code.empty()?"0":code});return;}
        visit(n.left,code+"0");visit(n.right,code+"1");
    };visit(root,"");
    std::sort(out.begin(),out.end(),[](auto a,auto b){return (unsigned char)a.first<(unsigned char)b.first;});return out;
}
std::vector<int> dijkstra(const std::vector<std::vector<std::pair<int,int>>>& g,int source) {
    int n=(int)g.size();if(source<0||source>=n)throw std::invalid_argument("Invalid source");
    std::vector<int>d(n,INT_MAX);d[source]=0;
    using P=std::pair<int,int>;std::priority_queue<P,std::vector<P>,std::greater<P>> pq;pq.push({0,source});
    while(!pq.empty()){
        auto [dist,u]=pq.top();pq.pop();if(dist!=d[u])continue;
        for(auto [v,w]:g[u]){if(v<0||v>=n||w<0)throw std::invalid_argument("Dijkstra requires nonnegative valid edges");
            if(dist<=INT_MAX-w&&d[v]>dist+w){d[v]=dist+w;pq.push({d[v],v});}}
    }return d;
}
int primMST(const std::vector<std::vector<std::pair<int,int>>>& g){
    if(g.empty())return 0;
    std::vector<bool>vis(g.size(),false);using P=std::pair<int,int>;
    std::priority_queue<P,std::vector<P>,std::greater<P>>q;q.push({0,0});int count=0,total=0;
    while(!q.empty()){
        auto [w,u]=q.top();q.pop();if(vis[u])continue;vis[u]=true;total+=w;++count;
        for(auto [v,c]:g[u])if(v>=0&&v<(int)g.size()&&!vis[v])q.push({c,v});
    }
    return count==(int)g.size()?total:-1;
}
int kruskalMST(int n,std::vector<std::tuple<int,int,int>> edges){
    if(n<0)throw std::invalid_argument("Negative vertex count"); if(n==0)return 0;
    std::vector<int>p(n),rank(n,0);std::iota(p.begin(),p.end(),0);
    std::function<int(int)>root=[&](int x)->int{return p[x]==x?x:p[x]=root(p[x]);};
    std::sort(edges.begin(),edges.end());int total=0,used=0;
    for(auto [w,u,v]:edges){if(u<0||v<0||u>=n||v>=n)throw std::invalid_argument("Invalid edge");
        u=root(u);v=root(v);if(u==v)continue;
        if(rank[u]<rank[v])std::swap(u,v);p[v]=u;if(rank[u]==rank[v])++rank[u];total+=w;++used;}
    return used==n-1?total:-1;
}
int knapsack01(const std::vector<int>& w,const std::vector<int>& v,int cap) {
    if(cap<0||w.size()!=v.size())throw std::invalid_argument("Invalid knapsack input");
    std::vector<int>dp(cap+1,0);
    for(size_t i=0;i<w.size();++i){if(w[i]<0)throw std::invalid_argument("Negative weight");
        for(int c=cap;c>=w[i];--c)dp[c]=std::max(dp[c],dp[c-w[i]]+v[i]);}
    return dp[cap];
}
long long matrixChainOrder(const std::vector<int>& dim) {
    int n=(int)dim.size()-1;if(n<=0)return 0;
    std::vector<std::vector<long long>>dp(n,std::vector<long long>(n,0));
    for(int len=2;len<=n;++len)for(int i=0;i+len<=n;++i){
        int j=i+len-1;dp[i][j]=LLONG_MAX/4;
        for(int k=i;k<j;++k)dp[i][j]=std::min(dp[i][j],dp[i][k]+dp[k+1][j]+1LL*dim[i]*dim[k+1]*dim[j+1]);}
    return dp[0][n-1];
}
int longestCommonSubsequence(const std::string& a,const std::string& b){
    std::vector<int>dp(b.size()+1,0);
    for(char x:a){int diag=0;for(size_t j=1;j<=b.size();++j){int prior=dp[j];dp[j]=(x==b[j-1])?diag+1:std::max(dp[j],dp[j-1]);diag=prior;}}
    return dp[b.size()];
}
double optimalBST(const std::vector<double>& p) {
    int n=(int)p.size();if(!n)return 0;
    std::vector<std::vector<double>>dp(n,std::vector<double>(n,0));
    std::vector<double>prefix(n+1,0);for(int i=0;i<n;++i)prefix[i+1]=prefix[i]+p[i];
    for(int len=1;len<=n;++len)for(int i=0;i+len<=n;++i){
        int j=i+len-1;double best=std::numeric_limits<double>::infinity();
        for(int r=i;r<=j;++r)best=std::min(best,(r>i?dp[i][r-1]:0)+(r<j?dp[r+1][j]:0));
        dp[i][j]=best+prefix[j+1]-prefix[i];
    }return dp[0][n-1];
}
std::vector<long long> bellmanFord(int n,const std::vector<std::tuple<int,int,int>>& edges,int src){
    if(n<=0||src<0||src>=n)throw std::invalid_argument("Invalid graph");
    const long long INF=LLONG_MAX/4;std::vector<long long>d(n,INF);d[src]=0;
    for(int i=1;i<n;++i){bool changed=false;
        for(auto [u,v,w]:edges){if(u<0||u>=n||v<0||v>=n)throw std::invalid_argument("Invalid edge");
            if(d[u]!=INF&&d[v]>d[u]+w){d[v]=d[u]+w;changed=true;}}
        if(!changed)break;
    }
    for(auto [u,v,w]:edges)if(d[u]!=INF&&d[v]>d[u]+w)throw std::runtime_error("Negative cycle detected");
    return d;
}
std::vector<std::vector<int>> floydWarshall(std::vector<std::vector<int>> d){
    int n=(int)d.size();for(auto& row:d)if((int)row.size()!=n)throw std::invalid_argument("Square graph matrix required");
    const int INF=100000000;
    for(int k=0;k<n;++k)for(int i=0;i<n;++i)for(int j=0;j<n;++j){
        if(d[i][k]<INF&&d[k][j]<INF)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);}
    for(int i=0;i<n;++i)if(d[i][i]<0)throw std::runtime_error("Negative cycle detected");
    return d;
}
int tspHeldKarp(const std::vector<std::vector<int>>& cost){
    int n=(int)cost.size();if(n==0)return 0;if(n>11)throw std::invalid_argument("TSP demo limited to 11 nodes");
    for(auto& row:cost)if((int)row.size()!=n)throw std::invalid_argument("Square cost matrix required");
    int masks=1<<n,INF=INT_MAX/4;
    std::vector<std::vector<int>>dp(masks,std::vector<int>(n,INF));dp[1][0]=0;
    for(int mask=1;mask<masks;mask+=2)for(int u=0;u<n;++u)if(dp[mask][u]<INF)
        for(int v=1;v<n;++v)if(!(mask&(1<<v)))
            dp[mask|(1<<v)][v]=std::min(dp[mask|(1<<v)][v],dp[mask][u]+cost[u][v]);
    int ans=INF;for(int i=0;i<n;++i)if(dp[masks-1][i]<INF)ans=std::min(ans,dp[masks-1][i]+cost[i][0]);
    return ans==INF?-1:ans;
}
int nQueens(int n){
    if(n<0||n>12)throw std::invalid_argument("N-Queens size must be 0..12");
    if(n==0)return 1;
    int count=0;std::function<void(int,int,int,int)>rec=[&](int row,int col,int diag1,int diag2){
        if(row==n){++count;return;}
        int available=((1<<n)-1)&~(col|diag1|diag2);
        while(available){int bit=available&-available;available-=bit;
            rec(row+1,col|bit,((diag1|bit)<<1)&((1<<n)-1),(diag2|bit)>>1);}
    };rec(0,0,0,0);return count;
}
bool subsetSum(std::vector<int> nums,int target){
    std::sort(nums.rbegin(),nums.rend());std::vector<int>suffix(nums.size()+1,0);
    for(int i=(int)nums.size()-1;i>=0;--i)suffix[i]=suffix[i+1]+std::max(0,nums[i]);
    std::function<bool(int,int)>rec=[&](int i,int sum){
        if(sum==target)return true;if(i==(int)nums.size())return false;
        if(sum>=0&&target>=0&&sum>target)return false;
        if(sum+suffix[i]<target)return false;
        return rec(i+1,sum+nums[i])||rec(i+1,sum);
    };return rec(0,0);
}
int branchAndBoundKnapsack(const std::vector<int>& w,const std::vector<int>& val,int cap,BoundPolicy policy){
    if(w.size()!=val.size()||cap<0)throw std::invalid_argument("Invalid knapsack input");
    struct Item{int w,v;double density;};std::vector<Item>items;
    for(size_t i=0;i<w.size();++i){if(w[i]<=0||val[i]<0)throw std::invalid_argument("Positive weights and nonnegative values required");items.push_back({w[i],val[i],(double)val[i]/w[i]});}
    std::sort(items.begin(),items.end(),[](auto a,auto b){return a.density>b.density;});
    struct Node{int level,weight,profit;double bound;};
    auto bound=[&](Node a){if(a.weight>cap)return -1.;double estimate=a.profit;int remain=cap-a.weight;
        for(int i=a.level;i<(int)items.size()&&remain>0;++i){int take=std::min(remain,items[i].w);
            estimate+=take*items[i].density;remain-=take;}return estimate;};
    Node root{0,0,0,0};root.bound=bound(root);int best=0;
    std::vector<Node>pending{root};
    while(!pending.empty()){
        size_t index=0;
        if(policy==BoundPolicy::LIFO)index=pending.size()-1;
        else if(policy==BoundPolicy::BestBound)for(size_t i=1;i<pending.size();++i)if(pending[i].bound>pending[index].bound)index=i;
        Node node=pending[index];pending.erase(pending.begin()+index);
        if(node.level==(int)items.size()||node.bound<=best)continue;
        auto it=items[node.level];
        Node left{node.level+1,node.weight+it.w,node.profit+it.v,0};left.bound=bound(left);
        if(left.weight<=cap)best=std::max(best,left.profit);
        if(left.bound>best)pending.push_back(left);
        Node right{node.level+1,node.weight,node.profit,0};right.bound=bound(right);
        if(right.bound>best)pending.push_back(right);
    }return best;
}
int fordFulkerson(std::vector<std::vector<int>> capacity,int s,int t){
    int n=(int)capacity.size();if(s<0||t<0||s>=n||t>=n||s==t)throw std::invalid_argument("Invalid source/sink");
    for(auto& row:capacity)if((int)row.size()!=n)throw std::invalid_argument("Square capacity matrix required");
    int flow=0;std::vector<int>parent(n);
    while(true){std::fill(parent.begin(),parent.end(),-1);parent[s]=s;std::queue<int>q;q.push(s);
        while(!q.empty()&&parent[t]==-1){int u=q.front();q.pop();for(int v=0;v<n;++v)
            if(parent[v]==-1&&capacity[u][v]>0){parent[v]=u;q.push(v);}}
        if(parent[t]==-1)break;int aug=INT_MAX;
        for(int v=t;v!=s;v=parent[v])aug=std::min(aug,capacity[parent[v]][v]);
        for(int v=t;v!=s;v=parent[v]){capacity[parent[v]][v]-=aug;capacity[v][parent[v]]+=aug;}
        flow+=aug;
    }return flow;
}
std::vector<int> bipartiteMatch(const std::vector<std::vector<int>>& adj,int rightSize){
    if(rightSize<0)throw std::invalid_argument("Negative right size");
    std::vector<int>owner(rightSize,-1);
    std::function<bool(int,std::vector<char>&)>dfs=[&](int left,std::vector<char>& seen){
        for(int right:adj[left]){if(right<0||right>=rightSize)continue;
            if(seen[right])continue;seen[right]=1;
            if(owner[right]<0||dfs(owner[right],seen)){owner[right]=left;return true;}}
        return false;
    };
    for(int i=0;i<(int)adj.size();++i){std::vector<char>seen(rightSize,0);dfs(i,seen);}
    std::vector<int>assignment(adj.size(),-1);
    for(int right=0;right<rightSize;++right)if(owner[right]>=0)assignment[owner[right]]=right;
    return assignment;
}
static long long extendedGcd(long long a,long long b,long long& x,long long& y){
    if(b==0){x=1;y=0;return a;}long long u,v;long long g=extendedGcd(b,a%b,u,v);x=v;y=u-(a/b)*v;return g;
}
long long chineseRemainder(const std::vector<int>& r,const std::vector<int>& m){
    if(r.empty()||r.size()!=m.size())throw std::invalid_argument("Residues/moduli mismatch");
    long long a=0,prod=1;
    for(size_t i=0;i<r.size();++i){if(m[i]<=1)throw std::invalid_argument("Moduli > 1 required");
        long long x,y,g=extendedGcd(prod,m[i],x,y);
        if(g!=1)throw std::invalid_argument("Moduli must be pairwise coprime");
        long long wanted=((long long)r[i]-a)%m[i];if(wanted<0)wanted+=m[i];
        long long k=(wanted*((x%m[i]+m[i])%m[i]))%m[i];
        if(prod>LLONG_MAX/m[i])throw std::overflow_error("CRT modulus product overflow");
        a+=prod*k;prod*=m[i];a%=prod;
    }return a;
}
std::vector<int> naiveSearch(const std::string& text,const std::string& pattern){
    std::vector<int>out;if(pattern.empty())return out;
    for(size_t i=0;i+pattern.size()<=text.size();++i)if(text.compare(i,pattern.size(),pattern)==0)out.push_back((int)i);
    return out;
}
std::vector<int> rabinKarp(const std::string& text,const std::string& pattern){
    std::vector<int>out;size_t n=text.size(),m=pattern.size();if(!m||m>n)return out;
    constexpr long long MOD=1000000007,BASE=257;long long p=0,t=0,h=1;
    for(size_t i=1;i<m;++i)h=h*BASE%MOD;
    for(size_t i=0;i<m;++i){p=(p*BASE+(unsigned char)pattern[i])%MOD;t=(t*BASE+(unsigned char)text[i])%MOD;}
    for(size_t i=0;i+m<=n;++i){if(p==t&&text.compare(i,m,pattern)==0)out.push_back((int)i);
        if(i+m<n){t=(t-((unsigned char)text[i])*h%MOD+MOD)%MOD;t=(t*BASE+(unsigned char)text[i+m])%MOD;}}
    return out;
}
std::vector<int> kmpSearch(const std::string& text,const std::string& pattern){
    std::vector<int>out;int m=(int)pattern.size();if(!m)return out;
    std::vector<int>lps(m,0);
    for(int i=1,j=0;i<m;){if(pattern[i]==pattern[j])lps[i++]=++j;
        else if(j)j=lps[j-1];else lps[i++]=0;}
    for(int i=0,j=0;i<(int)text.size();){if(text[i]==pattern[j]){++i;++j;
            if(j==m){out.push_back(i-m);j=lps[j-1];}}
        else if(j)j=lps[j-1];else ++i;}
    return out;
}
std::vector<int> finiteAutomatonSearch(const std::string& text,const std::string& pattern){
    std::vector<int>out;int m=(int)pattern.size();if(m==0)return out;
    // DFA transition function via the longest suffix that is also a prefix.
    std::vector<std::vector<int>>dfa(m+1,std::vector<int>(256,0));
    for(int state=0;state<=m;++state)for(int ch=0;ch<256;++ch){
        std::string candidate=pattern.substr(0,state)+(char)ch;
        for(int k=std::min(m,(int)candidate.size());k>0;--k){
            if(candidate.compare(candidate.size()-k,k,pattern,0,k)==0){dfa[state][ch]=k;break;}}
    }
    int state=0;for(size_t i=0;i<text.size();++i){state=dfa[state][(unsigned char)text[i]];
        if(state==m)out.push_back((int)i-m+1);}
    return out;
}
std::vector<int> parseNumbers(const std::string& text){
    std::string s=text;for(char& c:s)if(c==','||c==';'||c=='|')c=' ';
    std::istringstream in(s);std::vector<int>out;int x;while(in>>x)out.push_back(x);return out;
}
std::string join(const std::vector<int>& nums){std::ostringstream out;
    for(size_t i=0;i<nums.size();++i){if(i)out<<", ";out<<nums[i];}return out.str();}
} // namespace daa
