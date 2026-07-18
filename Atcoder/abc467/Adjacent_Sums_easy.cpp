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
(ai + ai+1 + k) % m = bi
bi - 
1 4 1
 3 3

- current is changed, next can't be changed
- current is not changed, next must be changed



*/
void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> A(n);
    for(auto &a: A) cin >> a;

    vector<int> B(n-1);
    for(auto &b: B) cin >> b;

    // 1 2 3 4 0 
    // 5
    int minOp = 1e9; 
    for(int inc = 0; inc < m; inc++) {
        int op = inc;
        int prev = A[0] + inc;

        for(int i = 1; i < n; i++) {
            int req = B[i-1];
            int have = (prev + A[i]) % m;
            int diff = req - have;
            if(diff < 0) {
                op += diff + m;
                prev = A[i] + diff + m;
            }
            else {
                op += diff;
                prev = A[i] + diff;
            }
        }
        cerr << "inc: " << inc << " op: " << op << endl;
        minOp = min(minOp, op);
    }
    cout << minOp;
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
