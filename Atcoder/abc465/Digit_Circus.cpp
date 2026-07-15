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
// const int mod = 1e9+7;

inline long long gcd(long long a, long long b) {long long r; while (b) {r = a % b; a = b; b = r;} return a;}
inline long long lcm(long long a, long long b) {return a / gcd(a, b) * b;}
const int mod = 998244353;
void add(int &a, int b) {
    a += b;
    if(a >= mod) a -= mod;
}

int dp[501][2][2][2][3][2][1025];

void solve() {
    string r;
    cin >> r;

    string l = to_string(1);
    l = string(r.size()-l.size(), '0') + l;
    memset(dp, -1, sizeof(dp));

    auto f = [&](const auto &self, int i, int lb, int rb, int isStarted, int rem, int isThree, int freq)->int {
        if(i == r.size()) {
            int sat = isThree;
            sat += (rem == 0);
            sat += (__builtin_popcount(freq) == 3);
            return isStarted and sat == 1;
        }

        auto &ans = dp[i][lb][rb][isStarted][rem][isThree][freq];
        if(ans != -1) return ans;

        int start = 0;
        if(lb) start = l[i]-'0';
        int end = 9;
        if(rb) end = r[i]-'0';

        int ways = 0;
        for(int d = start; d <= end; d++) {
            int newLb = lb, newRb = rb, newIsStarted = isStarted;

            
            if(d != l[i]-'0') newLb = 0;
            if(d != r[i]-'0') newRb = 0;

            if(!isStarted and d > 0) newIsStarted = 1;

            int newRem = (rem * 10 + d) % 3;
            int newIsThree = (isThree or (d == 3));
            int newFreq = (freq | (1<<d));

            if(newIsStarted) {
                add(ways, self(self,i+1,newLb,newRb,newIsStarted,newRem,newIsThree,newFreq)); 
            }
            else {
                add(ways, self(self,i+1,newLb,newRb,0,0,0,0));
            }    
            
        }
        return ans = ways;
    };

    int ans = f(f,0,1,1,0,0,0,0);
    cout << ans;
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
