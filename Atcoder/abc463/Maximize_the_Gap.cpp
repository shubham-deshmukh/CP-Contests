#include <bits/stdc++.h>

using namespace std;

// #ifndef ONLINE_JUDGE
// #include "./debug.h"
// #else
// #define debug(x...)
// #endif

#define endl "\n"
#define fast ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0)

#include <ext/pb_ds/assoc_container.hpp> // Common file
#include <ext/pb_ds/tree_policy.hpp> // Including tree_order_statistics_node_update

using namespace __gnu_pbds;

template<class T> 
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag,tree_order_statistics_node_update>;
// X.find_by_order(k) return kth element. 0 indexed.
// X.order_of_key(k) returns count of elements strictly less than k.


const int MAX_N = 1e5;
const int mod = 1e9+7;

inline long long gcd(long long a, long long b) {long long r; while (b) {r = a % b; a = b; b = r;} return a;}
inline long long lcm(long long a, long long b) {return a / gcd(a, b) * b;}
/*

[l1...r1]  [l2....r2]   [l3...r3]
r1 + dist
1 + f()

ans >= K

*/
using pii = pair<long long, long long>;
const long long inf = 1e18;
void solve() {
    int n, K;
    cin >> n >> K;

    vector<pii> cloths(n);
    for(auto &c: cloths) cin >> c.first >> c.second;
    
    ranges::sort(cloths);

    long long l = 0, r = inf;
    auto getNext = [&](int index, long long dist)->int {
        
        int l = index, r = n;
        auto check = [&](int mid)->bool {
            return cloths[mid].first >= dist + cloths[index].second;
        };

        while(r-l>1) {
            int mid = l + (r-l) / 2;
            if(check(mid)) r = mid;
            else l = mid;
        }
        int j = r;
        
        return j;
    };


    
    
    
    auto check = [&](long long maxDist)-> bool {
        vector<int> dp(n,-1);

        auto f = [&](const auto &self, int i, long long maxDist)->int {
            if(i == n) return 0;
            auto &ans = dp[i];
            if(ans != -1) return ans;

            int c1 = self(self,i+1, maxDist);
            int j = getNext(i, maxDist);
            // assert(j != -1);
            int c2 = 1 + self(self,j, maxDist);
            return ans = max(c1,c2);
        };

        int cnt = f(f,0, maxDist);
        return cnt >= K;
    };
    
    
    while(r-l>1) {
        long long mid = l + (r-l) / 2;
        if(check(mid)) l = mid;
        else r = mid;
    }
    
    if(l == 0) l = -1;
    cout << l;

}
signed main() {
    // your code goes here
    fast;
    // #ifndef ONLINE_JUDGE
    //     freopen("./input.txt", "r", stdin);
    //     freopen("./output.txt", "w", stdout);
    //     freopen("./error.txt", "w", stderr);
    // #endif
    // int t; cin >> t; while(t--)
    solve();
    
    // cout<<fixed<<setprecision(10);
    // cerr<<"Time:"<<1000*((double)clock())/(double)CLOCKS_PER_SEC<<"ms\n";    
    return 0;
}
