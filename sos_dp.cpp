// sos dp time(2^n * n)
// check kar lena code
// ini matlab initially mask kya hai
// jaise 3 ka intial value kya hai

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
    int n;
    cin >> n;
    vi v(n);
    for (auto &val : v)
        cin >> val;
    vi ini(1 << n);
    for (int i = 0; i < (1 << n); i++)
    {
        int sum = 0;
        for (int j = 0; j < n; j++)
            if ((1 << j) & i)
                sum += v[j];
        ini[i] = sum;
    }

    vvi dp((1 << n), vi(n));
    // dp[i][0] : ith number mein 0th bit tak change kar sakte
    // dp[mask][j] : matlab mask mein jth bit tak change kar skate
    // 2 case agar jth bit set hua toh usko set karke rakho aur unko unsert karke rakho
    //  ini[0]=2;
    for (int i = 0; i < (1 << n); i++)
    {
        dp[i][0] = ini[i];
        if (i & 1)
        {
            dp[i][0] += dp[i ^ 1][0];
        }
    }
    // deb(dp);

    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < (1 << n); j++)
        {
            dp[j][i] += dp[j][i - 1];
            if ((j & (1 << i)))
            {
                dp[j][i] += dp[j ^ (1 << i)][i - 1];
            }
        }
    }

    deb(dp[3][n - 1]);
    deb(ini);

    return 0;
}
