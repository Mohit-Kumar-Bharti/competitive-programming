// spoj ka digit sum ka problem ka solution
// bs last mein idx == n mein jo return karte hain wahin important hai
// ussi ka sum baar baar calculate na ho isliye karte hain
//  jaise 14... mein 14 ka sum 5 ek baar chala gaya mtlb
// ab dp[idx=3][3][f] mtlb idx 3 se sum 5 jitne baar aaye uska sum aise socho
//  isme f aur idx 3 pe kya kya possible hai ye number se chhota ho ispe depend karega

#pragma GCC target("avx2")
#pragma GCC optimization("O3")
#pragma GCC optimization("unroll-loops")
#include <bits/stdc++.h>
using namespace std;

void __print(int x) { cerr << x; }
void __print(long x) { cerr << x; }
void __print(long long x) { cerr << x; }
void __print(unsigned x) { cerr << x; }
void __print(unsigned long x) { cerr << x; }
void __print(unsigned long long x) { cerr << x; }
void __print(float x) { cerr << x; }
void __print(double x) { cerr << x; }
void __print(long double x) { cerr << x; }
void __print(char x) { cerr << '\'' << x << '\''; }
void __print(const char *x) { cerr << '\"' << x << '\"'; }
void __print(const string &x) { cerr << '\"' << x << '\"'; }
void __print(bool x) { cerr << (x ? "true" : "false"); }

template <typename T, typename V>
void __print(const pair<T, V> &x)
{
    cerr << '{';
    __print(x.first);
    cerr << ',';
    __print(x.second);
    cerr << '}';
}
template <typename T>
void __print(const T &x)
{
    int f = 0;
    cerr << '{';
    for (auto &i : x)
        cerr << (f++ ? "," : ""), __print(i);
    cerr << "}";
}
void _print() { cerr << "]\n"; }
template <typename T, typename... V>
void _print(T t, V... v)
{
    __print(t);
    if (sizeof...(v))
        cerr << ", ";
    _print(v...);
}
#ifndef ONLINE_JUDGE
#define deb(x...)                 \
    cerr << "[" << #x << "] = ["; \
    _print(x)
#else
#define deb(x...)
#endif

#define fast ios_base::sync_with_stdio(false), cin.tie(NULL), cout.tie(NULL)
#define pb push_back
#define endl "\n"
typedef long long int ll;
typedef long long LL;
typedef pair<int, int> pii;
typedef pair<LL, LL> pll;
typedef pair<string, string> pss;
typedef vector<int> vi;
typedef vector<vi> vvi;
typedef vector<pii> vii;
typedef vector<ll> vl;
typedef vector<pll> vll;
typedef vector<vl> vvl;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define mem(a, x) memset(a, x, sizeof(a))

#define ff first
#define ss second

#define w(t)  \
    int t;    \
    cin >> t; \
    while (t--)
#define maxe *max_element
#define mine *min_element
#define sz(x) (int)(x).size()
#define lb lower_bound
#define ub upper_bound
#define setbits(x) __builtin_popcountll(x)
#define zrobits(x) __builtin_ctzll(x)
const long long INFF = 1e18;
const int INF = INT_MAX;
const int N = 50001;
const int M = 1e9 + 7;
ll dp[18][180][3];
vi v;
int n;
void make(ll tem)
{
    v.clear();
    while (tem)
    {
        v.pb(tem % 10);
        tem /= 10;
    }
    if (!sz(v))
        v.pb(0);
    reverse(all(v));
    n = sz(v);
}
ll fun(int idx, int sum, int f)
{
    if (idx == n)
        return sum;
    if (dp[idx][sum][f] != -1)
        return dp[idx][sum][f];

    int limit = 9;
    if (f)
        limit = v[idx];
    ll res = 0;
    for (int i = 0; i <= limit; i++)
    {
        int cur_f = 0;
        if (i == limit and f)
            cur_f = 1;
        res += fun(idx + 1, sum + i, cur_f);
    }
    return dp[idx][sum][f] = res;
}

int32_t main()
{
    /****************************************/
    /****************************************/
    fast;
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output 2.txt", "w", stdout);
#endif
#ifndef ONLINE_JUDGE
    freopen("output2.txt", "w", stderr);
#endif
    /****************************************/
    /****************************************/
    w(t)
    {
        ll a, b;
        cin >> a >> b;
        mem(dp, -1);
        make(b);
        // deb(v);
        ll tem1 = fun(0, 0, 1);
        a = max(a - 1, 0ll);
        mem(dp, -1);
        make(a);
        ll tem2 = fun(0, 0, 1);
        cout << tem1 - tem2 << endl;
    }

    return 0;
}
