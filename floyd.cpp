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
void floyd(vvl &adj)
{
    int n = adj.size();
    // deb(n);
    for (int i = 0; i < n; i++)
        adj[i][i] = 0;
    for (int k = 0; k < n; ++k)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (adj[i][k] < INFF && adj[k][j] < INFF)
                    adj[i][j] = min(adj[i][j], adj[i][k] + adj[k][j]);
            }
        }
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
    int n, m, q;
    cin >> n;
    vvl adj(n, vl(n, INFF));
    cin >> m;
    cin >> q;
    while (m--)
    {
        int u, v, wt;
        cin >> u >> v >> wt;
        u--;
        v--;
        adj[u][v] = min((ll)wt, adj[u][v]);
        adj[v][u] = min((ll)wt, adj[u][v]);
    }
    floyd(adj);

    while (q--)
    {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        cout << (adj[v][u] == INFF ? -1 : adj[v][u]) << endl;
        // deb(9);
    }

    return 0;
}

//adj reference se pass krna
//input same edge ka 2 baar aa skta hai min lena
//i i ke liye 0 daalne
//input ka value daalna wt adj mein
//adj basically dis[i][j] hai jo hai i se j ka dis
//adj[i][j] equal hoga adj[j][i] ke agr bidirectionla road hai toh