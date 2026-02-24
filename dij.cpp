void dij(int src)
{
  dis[src] = 0;
  // priority_queue<pair<ll,ll>> s;
  priority_queue<pll, vector<pll>, greater<pll>> mpq;

  mpq.push({0, src});
  while (!mpq.empty())
  {
    auto it = mpq.top();
    // s.erase(s.begin());
    mpq.pop();
    if (vis[it.ss] == 0)
      for (auto ch : adj[it.ss])
      {
        if (dis[it.ss] + ch.ff < dis[ch.ss])
        {

          dis[ch.ss] = dis[it.ss] + ch.ff;
          mpq.push({dis[ch.ss], ch.ss});
        }
      }
    vis[it.ss] = 1;
  }
}

//without using vis
void dij(int src)
{
  dis[src] = 0;
  set<pair<ll, ll>> s;
  s.insert({0, src});
  while (!s.empty())
  {
    auto it = *s.begin();
    s.erase(s.begin());
    for (auto ch : adj[it.ss])
    {
      if (dis[it.ss] + ch.ff < dis[ch.ss])
      {
        if (s.find({dis[ch.ss], ch.ff}) != s.end())
          s.erase({dis[ch.ss], ch.ff});
        dis[ch.ss] = dis[it.ss] + ch.ff;
        s.insert({dis[ch.ss], ch.ss});
      }
    }
  }
}

// using vis array

void dij(int src)
{
  dis[src] = 0;
  set<pair<ll, ll>> s;
  s.insert({0, src});
  while (!s.empty())
  {
    auto it = *s.begin();
    s.erase(s.begin());
    if (vis[it.ss] == 0)
      for (auto ch : adj[it.ss])
      {
        if (dis[it.ss] + ch.ff < dis[ch.ss])
        {

          dis[ch.ss] = dis[it.ss] + ch.ff;
          s.insert({dis[ch.ss], ch.ss});
        }
      }
    vis[it.ss] = 1;
  }
}

//k shortest path cses
//vis bhi k ka
//dis bhi 2 d array
//dis INFF se na ki INF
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
#define deb(x...)               \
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
int nn;
int k;
vector<vll> adj;
vector<vl> dis;
vi vis;
void dij(int src)
{
  dis[src][0] = 0;
  // priority_queue<pair<ll,ll>> s;
  priority_queue<pll, vector<pll>, greater<pll>> mpq;

  mpq.push({0, src});
  while (!mpq.empty())
  {
    auto it = mpq.top();
    // s.erase(s.begin());
    mpq.pop();
    if (vis[it.ss] <= k)
      for (auto ch : adj[it.ss])
      {
        if (it.ff + ch.ff < dis[ch.ss][k - 1])
        {

          dis[ch.ss][k - 1] = it.ff + ch.ff;
          mpq.push({dis[ch.ss][k - 1], ch.ss});
          sort(all(dis[ch.ss]));
        }
      }
    vis[it.ss]++;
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
  cin >> n >> m >> k;
  nn = n;
  adj.resize(n);
  vis.resize(n);
  dis.resize(n);
  for (int i = 0; i < n; i++)
    dis[i].resize(k, INFF);
  for (int i = 0; i < m; i++)
  {
    int u, v, wt;
    cin >> u >> v >> wt;
    u--;
    v--;
    adj[u].pb({wt, v});
  }
  dij(0);
  deb(dis[n - 1]);
  for (auto val : dis[n - 1])
    cout << val << " ";
  cout << endl;

  return 0;
}