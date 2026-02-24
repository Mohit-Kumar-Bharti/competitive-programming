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
vector<int> adj[200003];
template <typename T, class F = function<T(const T &, const T &)>>
class spa
{
public:
    int n;
    vector<vector<T>> mat;
    F func;

    spa(const vector<T> &a, const F &f) : func(f)
    {
        n = static_cast<int>(a.size());
        int max_log = 32 - __builtin_clz(n);
        mat.resize(max_log);
        mat[0] = a;
        for (int j = 1; j < max_log; j++)
        {
            mat[j].resize(n - (1 << j) + 1);
            for (int i = 0; i <= n - (1 << j); i++)
            {
                mat[j][i] = func(mat[j - 1][i], mat[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    T query(int from, int to) const
    {
        assert(0 <= from && from <= to && to <= n - 1);
        int lg = 32 - __builtin_clz(to - from + 1) - 1;
        return func(mat[lg][from], mat[lg][to - (1 << lg) + 1]);
    }
};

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
    int tc = 1;
    // cin >> tc;
    while (tc--)
    {
        int n;
        int q;
        cin >> n;
        cin >> q;
        for (int i = 0; i < n; i++)
            adj[i].clear();
        for (int i = 0; i < n - 1; i++)
        {
            int u, v;
            cin >> u >> v;
            --u;
            --v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> level(n);
        function<void(int, int)> dfs = [&](int cur, int p)
        {
            if (p != -1)
            {
                level[cur] = level[p] + 1;
            }
            for (auto ch : adj[cur])
            {
                if (ch != p)
                    dfs(ch, cur);
            }
        };

        dfs(0, -1);
        // deb(level);

        vector<int> euler;
        vector<int> time(n);
        euler.reserve(2 * n);

        function<void(int, int)> dfs2 = [&](int cur, int p)
        {
            time[cur] = euler.size();
            euler.push_back(cur);
            for (auto ch : adj[cur])
            {
                if (ch != p)
                {
                    dfs2(ch, cur);
                    euler.push_back(cur);
                }
            }
        };

        dfs2(0, -1);
        vector<pair<int, int>> depth_and_euler(euler.size());
        for (int i = 0; i < euler.size(); i++)
        {
            depth_and_euler[i] = {level[euler[i]], euler[i]};
        }

        spa<pair<int, int>> sp(depth_and_euler, [&](pair<int, int> a, pair<int, int> b)
                               { return min(a, b); });

        // int q;
        // cin >> q;
        while (q--)
        {
            int a, b;
            cin >> a >> b;
            --a;
            --b;
            if (time[a] > time[b])
                swap(a, b);
            // cout << sp.query(time[a],time[b]).second+1 << '\n';
            int lca = sp.query(time[a], time[b]).second;
            deb(lca);
            cout << level[a] + level[b] - 2 * level[lca] << endl;
        }
    }

    return 0;
}
