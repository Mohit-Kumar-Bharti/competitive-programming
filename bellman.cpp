//isme normal adj lo input directed ya indirected jaise input lunga waisa result
//cycle hai toh -1 nhi toh dis array aa gya
//normal jahan dfs fail wahan ye use
//isme konsa index pe cycle bna ye sab nhi ho paayega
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

#define ff first
#define ss second
const long long INFF = 1e18;
const int INF = INT_MAX;
const int N = 50001;
const int M = 1e9 + 7;
vector<vll> adj;
vl dis;
int nn;

bool spfa(int s)
{
    int n = adj.size();
    // dis.assign(n, INF);
    vector<int> cnt(n, 0);
    vector<bool> inqueue(n, false);
    queue<int> q;

    dis[s] = 0;
    q.push(s);
    inqueue[s] = true;
    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        inqueue[v] = false;

        for (auto edge : adj[v])
        {
            int to = edge.ss;
            ll len = edge.ff;

            if (dis[v] + len < dis[to])
            {
                dis[to] = dis[v] + len;
                if (!inqueue[to])
                {
                    q.push(to);
                    inqueue[to] = true;
                    cnt[to]++;
                    if (cnt[to] > n)
                        return false; // negative cycle
                }
            }
        }
    }
    return true;
}

int main()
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
    nn = n;
    int m;
    cin >> m;
    adj.resize(n);
    dis.resize(n, INFF);
    while (m--)
    {
        int u, v, wt;
        cin >> u >> v >> wt;
        u--;
        v--;
        adj[u].pb({-wt, v});
        adj[v].pb({-wt, u});
    }
    if (spfa(0))
        cout << abs(dis[n - 1]) << endl;
    else
        cout << -1 << endl;

    return 0;
}

//ye edge input lena hoga
//ye directed mein edge ek le liye
//undirected mein edge  a b aur b aur a dono lena hoga
//isliye edge ka array mm=2*m
//aur kaam dfs ya reverse krke dfs dfs -ve wt daalna ye sab dekh lena
//isme last ka loop check krta hai -ve cycle hai kya
//usse index bhi aa jaayega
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

#define ff first
#define ss second
const long long INFF = 1e18;
const int INF = INT_MAX;
const int N = 50001;
const int M = 1e9 + 7;
// set<int> st;
struct edge
{
    int a, b;
    ll wt;
};
vector<vi> adj;
vector<int> vis;

int nn, mm;
vector<edge> e;
// const int INF = 1000000000;

ll solve(int v = 0)
{
    vector<ll> d(nn, INFF);
    d[v] = 0;
    for (int i = 0; i < nn - 1; ++i)
        for (int j = 0; j < mm; ++j)
            if (d[e[j].a] < INFF)
                d[e[j].b] = min(d[e[j].b], d[e[j].a] + e[j].wt);
    for (int i = 0; i < 1; ++i)
        for (int j = 0; j < mm; ++j)
            if (d[e[j].a] < INFF)
            {
                ll tem = d[e[j].b];
                d[e[j].b] = min(d[e[j].b], d[e[j].a] + e[j].wt);
                if (tem != d[e[j].b] && vis[e[j].b] == 1)
                    return -1;
            }
    return -d[nn - 1];
    // display d, for example, on the screen
}

void dfs(int src)
{
    vis[src] = 1;
    for (auto val : adj[src])
        if (vis[val] == 0)
        {
            vis[val] = 1;
            dfs(val);
        }
}
int main()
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
    int n, m;
    cin >> n >> m;
    nn = n;
    mm = m;
    adj.resize(n);
    e.resize(mm);
    vis.resize(n);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        int wt;
        cin >> wt;
        e[i].a = u;
        e[i].b = v;
        e[i].wt = -wt;
        adj[v].pb(u);
    }
    dfs(n - 1);
    cout << solve() << endl;

    return 0;
}