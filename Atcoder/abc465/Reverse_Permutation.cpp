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

1 2 3 4 5 6 7
2 1 3 4
4 3 1 2 5 6
6 5 2 1 3 4 7
*/
void solve() {
    // front ... back
    // 1 2
    // 2 1
    int n;
    cin >> n;

    string s;
    cin >> s;

    deque<int> dq;

    dq.push_back(1);
    int flag = 0;
    auto add = [&](int val)->void {
        if(flag == 0) {
            dq.push_back(val);
        } 
        else {
            dq.push_front(val);
        }
    };

    for(int i = 2; i <= n; i++) {
        add(i);
        if(s[i-1] == 'o') { // reverse
            flag ^= 1;
        }
    }
    if(flag) {
        while(!dq.empty()) {
            cout << dq.back() << " ";
            dq.pop_back();
        }
    }
    else {
        while(!dq.empty()) {
            cout << dq.front() << " ";
            dq.pop_front();
        }        
    }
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
