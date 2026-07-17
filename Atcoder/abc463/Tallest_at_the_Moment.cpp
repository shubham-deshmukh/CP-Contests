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

using pii = pair<int,int>;
void solve() {
    int n;
    cin >> n;

    vector<int> height(n), exitTime(n);
    for(int i = 0; i < n; i++) {
        cin >> height[i] >> exitTime[i];
    }

    vector<int> order(n);
    ranges::iota(order,0);

    ranges::sort(order, [&](int i, int j){
        return exitTime[i] < exitTime[j];
    });


    int Q;
    cin >> Q;
    vector<pii> queries(Q);
    for(int q = 0; q < Q; q++) {
        int val;
        cin >> val;
        queries[q] = pii{val,q};
    }

    vector<int> ans(Q);
    ranges::sort(queries);

    multiset<pii> st; // height, index
    for(int i = 0; i < n; i++) {
        st.insert(pii{height[i],i});
    }

    
    int i = 0;
    for(auto &[t, idx]: queries) {
        while(i < n and exitTime[order[i]] <= t) {
            int j = order[i];
            st.erase(st.find(pii{height[j],j}));
            i += 1;
        }
        
        ans[idx] = st.rbegin()->first;
    }

    for(auto &a: ans) cout << a << "\n";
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
