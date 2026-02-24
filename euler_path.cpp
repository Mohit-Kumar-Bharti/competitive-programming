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

vi vis(26);
vi ind(26);
vi out(26);
vi adj[26];

void dfs(int ch)
{
    vis[ch] = 1;
    for (auto val : adj[ch])
    {
        if (!vis[val])
            dfs(val);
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
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        fill(all(ind), 0);
        fill(all(out), 0);
        fill(all(vis), 0);
        for (int i = 0; i < 26; i++)
            adj[i].clear();
        vi pre(26);
        for (int i = 0; i < n; i++)
        {
            string s;
            cin >> s;
            int fi = s[0] - 'a';
            int la = s[s.size() - 1] - 'a';
            pre[fi] = pre[la] = 1;
            adj[fi].pb(la);
            ind[la]++;
            out[fi]++;
        }

        int ans = 1;
        bool dfs_done = false;
        for (int i = 0; i < 26; i++)
            if (pre[i] && ind[i] < out[i])
            {
                dfs(i);
                // ;
                dfs_done = true;
                break;
            }

        if (!dfs_done)
        {
            for (int i = 0; i < 26; i++)
                if (pre[i])
                {
                    dfs(i);
                    break;
                }
        }

        for (int i = 0; i < 26; i++)
        {
            if (pre[i])
            {
                if (!vis[i]) //and i has some edges because if i has 0 then ////it is okay
                {
                    ans = 0;
                    break;
                }
            }
        }

        int cti = 0, cto = 0;
        if (ans)
            for (int i = 0; i < 26; i++)
            {
                cti += max(0, ind[i] - out[i]);
                cto += max(0, out[i] - ind[i]);
            }

        if (ans)
        {
            if (cti == 0 && cto == 0)
                ;
            else if (cti == 1 && cto == 1)
                ;
            else
                ans = 0;
        }

        cout << (ans ? "Ordering is possible."
                     : "The door cannot be opened.")
             << endl;
    }

    return 0;
}

//Tanya and password codeforces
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

vvi adj(3844);
vi vis(3844);
vi ind(3844);
vi out(3844);

void dfs1(int ch)
{

    vis[ch] = 1;
    for (auto val : adj[ch])
    {
        if (!vis[val])
            dfs1(val);
    }
}

vi ord;

void dfs2(int ch)
{

    // deb(9867);
    unordered_map<int, int> edge_count;

    for (int i = 0; i < adj.size(); i++)
    {
        //find the count of edges to keep track
        //of unused edges
        edge_count[i] = adj[i].size();
    }

    if (!adj.size())
        return; //empty graph

    // Maintain a stack to keep vertices
    stack<int> curr_path;

    // start from any vertex
    curr_path.push(ch);
    int curr_v = ch; // Current vertex

    while (!curr_path.empty())
    {
        if (edge_count[curr_v])
        {
            // Push the vertex
            curr_path.push(curr_v);

            // Find the next vertex using an edge
            int next_v = adj[curr_v].back();

            // and remove that edge
            edge_count[curr_v]--;
            adj[curr_v].pop_back();

            curr_v = next_v;
        }

        else
        {
            ord.push_back(curr_v);

            // Back-tracking
            curr_v = curr_path.top();
            curr_path.pop();
        }
    }

    // we've got the circuit, now print it in reverse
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
    map<string, int> mp;
    map<int, string> mp2;
    int index = 0;

    vector<char> v;
    for (char ch = 'a'; ch <= 'z'; ch++)
        v.pb(ch);
    for (char ch = 'A'; ch <= 'Z'; ch++)
        v.pb(ch);
    for (char ch = '0'; ch <= '9'; ch++)
        v.pb(ch);
    // deb(v);
    for (int i = 0; i < v.size(); i++)
    {
        for (int j = 0; j < v.size(); j++)
        {

            if (i == j)
            {
                string s = "";
                s.pb(v[i]);
                s.pb(v[j]);
                mp[s] = index;
                mp2[index] = s;
                index++;
            }
            else
            {
                string s = "";
                s.pb(v[i]);
                s.pb(v[j]);
                mp[s] = index;
                mp2[index] = s;
                index++;
                // reverse(all(s));
                // mp[s]=index++;
            }
        }
    }

    // cout << index << " " << mp.size();

    int n;
    cin >> n;
    vi pre(3844);
    for (int i = 0; i < n; i++)
    {
        string s;
        cin >> s;
        int node1 = mp[s.substr(0, 2)];
        int node2 = mp[s.substr(1, 2)];

        pre[node1] = pre[node2] = 1;

        adj[node1].pb(node2);
        ind[node2]++;
        out[node1]++;
    }

    int ans = 1;
    int dfs_check = 0;

    for (int i = 0; i < pre.size(); i++)
    {
        if (pre[i] == 1 && ind[i] < out[i])
        {
            dfs1(i);
            dfs_check = 1;
            // deb(112);
            break;
        }
    }

    // for(int i=0;i<1222;i++){
    //   if(pre[i]){

    //     // deb(mp2[i]);
    //   }
    //     // ;
    // }
    // for(int i=0;i<2333;i++)
    //   if(vis[i]){
    //     deb(mp2[i]);
    //   }
    // deb(pre);

    if (!dfs_check)
        for (int i = 0; i < pre.size(); i++)
        {
            if (pre[i] == 1)
            {
                dfs1(i);
                // deb(mp2[pre[i]]);

                dfs_check = 1;
                break;
            }
        }

    for (int i = 0; i < pre.size(); i++)
    {
        if (pre[i])
        {
            if (vis[i] == 0)
            {
                // deb(mp2[i]);
                ans = 0;
                break;
            }
        }
    }

    // cout << "sa";
    if (ans == 0)
    {
        cout << "NO" << endl;
        return 0;
    }

    int cto = 0, cti = 0;
    for (int i = 0; i < 3844; i++)
    {

        cto += max(0, out[i] - ind[i]);
        cti += max(0, ind[i] - out[i]);
    }

    if (cto == 0 && cti == 0)
        ;
    else if (cto == 1 && cti == 1)
        ;
    else
    {

        cout << "NO" << endl;
        return 0;
    }

    cout << "YES" << endl;
    string res = "";
    int dfs_ch = 0;

    for (int i = 0; i < pre.size(); i++)
    {
        if (pre[i] == 1 && ind[i] < out[i])
        {
            dfs2(i);
            dfs_ch = 1;
            break;
        }
    }

    if (!dfs_ch)
        for (int i = 0; i < pre.size(); i++)
        {
            if (pre[i] == 1)
            {
                dfs2(i);
                dfs_ch = 1;
                break;
            }
        }

    for (int i = ord.size() - 1; i >= 0; i--)
    {
        res.pb(mp2[ord[i]][0]);
    }

    //   for (int i=ord.size()-1; i>0; i--)
    // {
    //    deb(mp2[ord[i]]);
    // }
    // deb(adj[0]);
    // deb(ord);
    res.pb(mp2[ord[0]][1]);

    cout << res << endl;

    return 0;
}