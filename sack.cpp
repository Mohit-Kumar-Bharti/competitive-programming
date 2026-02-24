// dsu on tree
// IIT Roorkee ka contest mein use kiye the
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
const int N = 100003;
const int M = 1e9 + 7;
vi adj[N];
vi dest(N);
vi par(N);
map<pii, int> wt;
int n;
int ans = 0;
map<int, int> mp[N];
vi idx(N);
vi xo(N);
void merge(int cur, int ch)
{
    if (mp[idx[cur]].size() > mp[idx[ch]].size())
    {
        for (auto &val : mp[idx[ch]])
        {
            mp[idx[cur]][val.ff] += val.ss;
        }

        mp[idx[ch]].clear();
        idx[ch] = idx[cur];
    }
    else
    {
        for (auto &val : mp[idx[cur]])
            mp[idx[ch]][val.ff] += val.ss;
        mp[idx[cur]].clear();
        idx[cur] = idx[ch];
    }

    // deb(cur,mp[idx[cur]],idx[cur]);
}

void dfs2(int cur)
{
    mp[idx[cur]][xo[cur]]++;
    for (auto ch : adj[cur])
    {
        if (ch != par[cur])
        {
            dfs2(ch);

            merge(cur, ch);
        }
    }

    if (dest[cur])
    {
        int mx = 0;
        for (auto &val : mp[idx[cur]])
            mx = max(mx, val.second);
        ans += mx;
        // deb()
        mp[idx[cur]].clear();
    }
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
        int n;
        cin >> n;
        for (int i = 0; i < n; i++)
        {
            adj[i].clear();
            dest[i] = 0;
            par[i] = 0;
            wt.clear();
            mp[i].clear();
            idx[i] = i;
            ans = 0;
            xo[i] = 0;
        }

        for (int i = 0; i < n - 1; i++)
        {
            int a, b, val;
            cin >> a >> b >> val;
            --a;
            --b;
            adj[a].pb(b);
            adj[b].pb(a);
            wt[{a, b}] = wt[{b, a}] = val;
        }
        function<void(int, int)> dfs = [&](int cur, int p)
        {
            par[cur] = p;
            // int tem = 0;
            if (cur)
            {
                // if(destroy[cur] == 0)
                xo[cur] = xo[p] ^ wt[{cur, p}];
                // else
                // xo[cur] = wt[{cur,p}]
            }
            for (auto ch : adj[cur])
            {
                if (ch != p)
                {

                    dfs(ch, cur);
                }
            }
        };
        dfs(0, -1);
        xo[0] = 2e9;
        for (auto &val : wt)
        {
            if (val.ss == 0)
            {
                int a = val.ff.ff, b = val.ff.ss;
                if (par[a] == b)
                {
                    dest[a] = 1;
                }
                else
                {
                    dest[b] = 1;
                }
            }
        }
        dfs2(0);
        function<void(int, int)> dfs3 = [&](int cur, int p)
        {
            if (dest[cur])
                return;
            ans += (xo[cur] == 0);

            for (auto ch : adj[cur])
            {
                if (ch != p)
                {

                    dfs3(ch, cur);
                }
            }
        };
        dfs3(0, -1);
        // deb(mp[2]);
        // deb(xo[0]);
        // deb(xo[1]);
        // deb(xo[2]);
        // deb(xo[3]);
        cout << ans << endl;
    }

    return 0;
}
