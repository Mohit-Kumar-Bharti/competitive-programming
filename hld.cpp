// inti(n) call kr do ho gya
// par , heavy , pos array sab aa gaya
// query ka function lambda function hai
// usko andar thoda modify karna hoga
// pos hai node i ka woh point jo seg tree mein use hoga
// init(n) ke baad shayad adj ke alava aur kisi ko kuch krne ki jaroorat nahi
// lambda query mein original node hi jaayega aur sg.query() mein pos[node]
// pehla node mtlb 0 node ka pos bhi 0 hai seg tree mein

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
const int N = 2e5 + 2;
const int M = 1e9 + 7;
vi adj[N];
vector<int> parent, depth, heavy, head, pos;
int cur_pos;

int dfs(int v)
{
    int size = 1;
    int max_c_size = 0;
    for (int c : adj[v])
    {
        if (c != parent[v])
        {
            parent[c] = v, depth[c] = depth[v] + 1;
            int c_size = dfs(c);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h)
{
    head[v] = h, pos[v] = cur_pos++;
    if (heavy[v] != -1)
        decompose(heavy[v], h);
    for (int c : adj[v])
    {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c);
    }
}

void init(int n)
{

    parent = vector<int>(n);
    depth = vector<int>(n);
    heavy = vector<int>(n, -1);
    head = vector<int>(n);
    pos = vector<int>(n);
    cur_pos = 0;

    dfs(0);
    decompose(0, 0);
}
class seg_sum
{
public:
    int nn;
    vector<ll> v;
    vector<ll> seg;
    seg_sum(int n, vector<ll> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<ll> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    ll build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    ll query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, ll new_value)
    {
        __update_seg(pos, new_value - v[pos], 0, nn - 1, 0);
        v[pos] = new_value;
        // update bhi kr diya , new_value bhejna
        // original main wala array update kr lena

        // agr diff bhejna hai toh upar wale ko comment neeche on
        // __update_seg(pos,diff , 0, nn - 1, 0);
        // v[pos]+=diff;
    };
    ll __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        ll le = __build_seg(ss, mid, 2 * si + 1);
        ll ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = le + ri;
    };

    ll __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return 0;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        ll le = __query_seg(l, r, ss, mid, 2 * si + 1);
        ll ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return le + ri;
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int i, ll diff, int ss, int se, int si)
    {
        if (i < ss || i > se)
            return;

        seg[si] += (diff);
        if (se > ss)
        {

            int mid = (ss + se) / 2;
            __update_seg(i, diff, ss, mid, 2 * si + 1);
            __update_seg(i, diff, mid + 1, se, 2 * si + 2);
        }

        // return le+ri;
    };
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
    int n, q;
    cin >> n >> q;
    vi v(n);
    for (auto &val : v)
        cin >> val;
    for (int i = 0; i < n - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    init(n);
    vl fin_v(n);
    for (int i = 0; i < n; i++)
    {
        fin_v[pos[i]] = v[i];
    }
    seg_sum sg(n, fin_v);
    auto query = [&](int a, int b)
    {
        ll res = 0;
        for (; head[a] != head[b]; b = parent[head[b]])
        {
            if (depth[head[a]] > depth[head[b]])
                swap(a, b);
            ll cur_heavy_path = sg.query(pos[head[b]], pos[b]);
            res = res + cur_heavy_path;
        }
        if (depth[a] > depth[b])
            swap(a, b);
        ll last_heavy_path = sg.query(pos[a], pos[b]);
        res = res + last_heavy_path;
        return res;
    };
    while (q--)
    {
        int type;
        cin >> type;
        if (type == 2)
        {
            int a;
            cin >> a;
            --a;
            cout << query(0, a) << endl;
        }
        else
        {
            int a, val;
            cin >> a >> val;
            --a;
            sg.update(pos[a], val);
        }
    }

    return 0;
}

// edge pe mein jyaada depth wala hai edge ka baap
// mtlb edge ka query hai uske neeche wala node ka query
// isliye last mein lca ka jab same chain mein aa jaaye toh pos[upar_wala]+1 hai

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
const int N = 1e5 + 2;
const int M = 1e9 + 7;
vi adj[N];
vector<int> parent, depth, heavy, head, pos;
int cur_pos;

int dfs(int v)
{
    int size = 1;
    int max_c_size = 0;
    for (int c : adj[v])
    {
        if (c != parent[v])
        {
            parent[c] = v, depth[c] = depth[v] + 1;
            int c_size = dfs(c);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h)
{
    head[v] = h, pos[v] = cur_pos++;
    if (heavy[v] != -1)
        decompose(heavy[v], h);
    for (int c : adj[v])
    {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c);
    }
}

void init(int n)
{

    parent = vector<int>(n);
    depth = vector<int>(n);
    heavy = vector<int>(n, -1);
    head = vector<int>(n);
    pos = vector<int>(n);
    cur_pos = 0;

    dfs(0);
    decompose(0, 0);
}

ll seg[4 * N], lazy[4 * N];
ll a[N];

void build(int idx, int l, int h)
{
    if (l == h)
    {
        seg[idx] = a[l];
        return;
    }

    int mid = (l + h) >> 1;
    build(2 * idx + 1, l, mid);
    build(2 * idx + 2, mid + 1, h);

    seg[idx] = (seg[2 * idx + 1] + seg[2 * idx + 2]);
}

void update(int idx, int l, int h, int l1, int h1, ll val)
{

    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx] * (h - l + 1);
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return;
    }

    if (l >= l1 and h <= h1)
    {

        seg[idx] += val * (h - l + 1);
        if (l != h)
        {

            lazy[2 * idx + 1] += val;
            lazy[2 * idx + 2] += val;
        }
        return;
    }

    int mid = (l + h) >> 1;
    update(2 * idx + 1, l, mid, l1, h1, val);
    update(2 * idx + 2, mid + 1, h, l1, h1, val);

    seg[idx] = (seg[2 * idx + 1] + seg[2 * idx + 2]);
}

ll query(int idx, int l, int r, int l1, int r1)
{
    int h = r, h1 = r1;
    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx] * (h - l + 1);
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return 0;
    }

    if (l >= l1 and h <= h1)
    {
        return seg[idx];
    }

    int mid = (l + h) >> 1;
    return (query(2 * idx + 1, l, mid, l1, r1) + query(2 * idx + 2, mid + 1, h, l1, r1));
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
    int n, q;
    cin >> n >> q;
    vi v(n);
    deb(1);

    for (int i = 0; i < n - 1; i++)
    {
        int a, b;
        cin >> a >> b;
        --a;
        --b;
        adj[a].pb(b);
        adj[b].pb(a);
    }
    init(n);

    build(0, 0, n - 1);
    // seg_sum sg(n,fin_v);
    auto query1 = [&](int a, int b)
    {
        ll res = 0;
        for (; head[a] != head[b]; b = parent[head[b]])
        {
            if (depth[head[a]] > depth[head[b]])
                swap(a, b);
            ll cur_heavy_path = query(0, 0, n - 1, pos[head[b]], pos[b]);
            res = res + cur_heavy_path;
        }
        if (depth[a] > depth[b])
            swap(a, b);
        ll last_heavy_path = query(0, 0, n - 1, pos[a] + 1, pos[b]);
        res = res + last_heavy_path;
        return res;
    };
    auto update1 = [&](int a, int b)
    {
        for (; head[a] != head[b]; b = parent[head[b]])
        {
            if (depth[head[a]] > depth[head[b]])
                swap(a, b);
            update(0, 0, n - 1, pos[head[b]], pos[b], 1);
            // res = res + cur_heavy_path;
        }
        if (depth[a] > depth[b])
            swap(a, b);
        update(0, 0, n - 1, pos[a] + 1, pos[b], 1);
        // ll last_heavy_path = sg.query(pos[a], pos[b]);
        // res = res + last_heavy_path;
        // return res;
    };

    while (q--)
    {
        string type;
        cin >> type;
        if (type == "P")
        {
            int a, b;
            cin >> a >> b;
            --a;
            --b;
            // cout << query(0,a) << endl;
            update1(a, b);
        }
        else
        {
            int a, b;
            cin >> a >> b;
            --a;
            --b;

            cout << query1(a, b) << endl;
        }
    }

    return 0;
}

// edge mtlb uska deeper node bs
// aur node ka query mtlb phle jaisa bs last step mein pos[upar]+1 update,query mein

// ek aur max ka spoj ka qtree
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
const int N = 2e5 + 2;
const int M = 1e9 + 7;
vi adj[N];
vector<int> parent, depth, heavy, head, pos;
int cur_pos;

int dfs(int v)
{
    int size = 1;
    int max_c_size = 0;
    for (int c : adj[v])
    {
        if (c != parent[v])
        {
            parent[c] = v, depth[c] = depth[v] + 1;
            int c_size = dfs(c);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h)
{
    head[v] = h, pos[v] = cur_pos++;
    if (heavy[v] != -1)
        decompose(heavy[v], h);
    for (int c : adj[v])
    {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c);
    }
}

void init(int n)
{

    parent = vector<int>(n);
    depth = vector<int>(n);
    heavy = vector<int>(n, -1);
    head = vector<int>(n);
    pos = vector<int>(n);
    cur_pos = 0;

    dfs(0);
    decompose(0, 0);
}
class seg_max
{
public:
    int nn;
    vector<int> v;
    vector<int> seg;
    seg_max(int n, vector<int> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<int> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    int build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    int query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, int new_value)
    {
        __update_seg(pos, new_value, 0, nn - 1, 0);
        v[pos] = new_value;
    };
    int __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        int le = __build_seg(ss, mid, 2 * si + 1);
        int ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = max(le, ri);
    };

    int __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return INT_MIN;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        int le = __query_seg(l, r, ss, mid, 2 * si + 1);
        int ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return max(le, ri);
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int pos, int new_val, int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                __update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                __update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = max(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    };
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
    w(t)
    {

        int n, q;
        cin >> n;
        for (int i = 0; i < n; i++)
            adj[i].clear();
        vvi v(n - 1);
        for (int i = 0; i < n - 1; i++)
        {
            int a, b, val;
            cin >> a >> b >> val;
            --a;
            --b;
            v[i] = {a, b, val};
            adj[a].pb(b);
            adj[b].pb(a);
        }
        init(n);
        vi fin_v(n, -INF);
        vi edge_to_node(n + 1);
        for (int i = 0; i < n - 1; i++)
        {
            int a = v[i][0], b = v[i][1], wt = v[i][2];
            if (depth[b] > depth[a])
                swap(b, a);
            fin_v[pos[a]] = wt;
            edge_to_node[i + 1] = a;
        }
        seg_max sg(n, fin_v);
        auto query = [&](int a, int b)
        {
            deb(a, b);
            ll res = 0;
            for (; head[a] != head[b]; b = parent[head[b]])
            {
                if (depth[head[a]] > depth[head[b]])
                    swap(a, b);
                ll cur_heavy_path = sg.query(pos[head[b]], pos[b]);
                res = max(res, cur_heavy_path);
            }
            if (depth[a] > depth[b])
                swap(a, b);
            ll last_heavy_path = sg.query(pos[a] + 1, pos[b]);
            // res = res + last_heavy_path;
            res = max(res, last_heavy_path);
            return res;
        };
        while (1)
        {
            string s;
            cin >> s;
            if (s == "DONE")
                break;
            if (s == "QUERY")
            {
                int a, b;
                cin >> a >> b;
                cout << query(a - 1, b - 1) << endl;
            }
            else
            {
                int a, b;
                cin >> a >> b;
                sg.update(pos[edge_to_node[a]], b);
            }
        }
    }
    return 0;
}

// codechef ka power tree ka tle solution
// isme sparse table se hld ka mx solution hai
// isliye update nahi kar sakte par query fast hoga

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
const int N = 1e5 + 2;
const int M = 1e9 + 7;
vi adj[N];
vector<int> parent, depth, heavy, head, pos;
int cur_pos;

int n, l;
// vvi adj;

int timer;
vi tin, tout;
vvi par;
vvl path_sum;
int reach(int cur, int dis)
{
    int res = cur;
    for (int i = 0; i <= 20; i++)
        if ((1 << i) & dis)
            res = par[res][i];
    return res;
}

void dfs2(int v, int p, vl &vec)
{
    tin[v] = ++timer;
    par[v][0] = p;
    path_sum[v][0] = vec[v];
    for (int i = 1; i <= l; ++i)
    {
        par[v][i] = par[par[v][i - 1]][i - 1];
        path_sum[v][i] = path_sum[v][i - 1] + path_sum[par[v][i - 1]][i - 1];
    }

    for (int u : adj[v])
    {
        if (u != p)
            dfs2(u, v, vec);
    }

    tout[v] = ++timer;
}

bool is_anc(int u, int v)
{
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int lca(int u, int v)
{
    if (is_anc(u, v))
        return u;
    if (is_anc(v, u))
        return v;
    for (int i = l; i >= 0; --i)
    {
        if (!is_anc(par[u][i], v))
            u = par[u][i];
    }
    return par[u][0];
}

void pre_com(int root, vl &v)
{
    tin.resize(n);
    tout.resize(n);
    timer = 0;
    l = ceil(log2(n));
    par.assign(n, vector<int>(l + 1));
    path_sum.assign(n, vector<ll>(l + 1));
    dfs2(root, root, v);
}

int dfs(int v)
{
    int size = 1;
    int max_c_size = 0;
    for (int c : adj[v])
    {
        if (c != parent[v])
        {
            parent[c] = v, depth[c] = depth[v] + 1;
            int c_size = dfs(c);
            size += c_size;
            if (c_size > max_c_size)
                max_c_size = c_size, heavy[v] = c;
        }
    }
    return size;
}

void decompose(int v, int h)
{
    head[v] = h, pos[v] = cur_pos++;
    if (heavy[v] != -1)
        decompose(heavy[v], h);
    for (int c : adj[v])
    {
        if (c != parent[v] && c != heavy[v])
            decompose(c, c);
    }
}

void init(int n)
{

    parent = vector<int>(n);
    depth = vector<int>(n);
    heavy = vector<int>(n, -1);
    head = vector<int>(n);
    pos = vector<int>(n);
    cur_pos = 0;

    dfs(0);
    decompose(0, 0);
}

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
//

ll find_dis(int a, int dis)
{
    ll res = 0;
    int cur = a;
    for (int i = 20; i >= 0; i--)
    {
        if ((1 << i) & dis)
        {
            res += path_sum[cur][i];
            cur = par[cur][i];
        }
    }
    return res;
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

        // int n;
        cin >> n;
        vl v(n);
        ll x;
        cin >> x;
        for (auto &val : v)
            cin >> val;
        vl ori_v = v;
        for (int i = 0; i < n; i++)
            adj[i].clear();
        for (int i = 0; i < n - 1; i++)
        {
            int a, b;
            cin >> a >> b;
            --a;
            --b;
            adj[a].pb(b);
            adj[b].pb(a);
        }
        vi dis(n);
        dis[0] = 0;

        function<void(int, int)> dfs3 = [&](int cur, int p)
        {
            if (cur)
            {
                dis[cur] = dis[p] + 1;
            }
            for (auto val : adj[cur])
            {
                if (val != p)
                {

                    dfs3(val, cur);
                    v[cur] = max(v[cur], v[val]);
                }
            }
        };
        // dis[0]=0;
        dfs3(0, -1);
        // deb(v);

        pre_com(0, v);
        init(n);
        vl fin_v(n);
        for (int i = 0; i < n; i++)
        {
            fin_v[pos[i]] = v[i];
        }
        // seg_sum sg( n,fin_v);
        spa<ll> sg2(fin_v, [&](ll a, ll b)
                    { return max(a, b); });

        auto query2 = [&](int a, int b)
        {
            ll res = 0;
            for (; head[a] != head[b]; b = parent[head[b]])
            {
                if (depth[head[a]] > depth[head[b]])
                    swap(a, b);
                ll cur_heavy_path = sg2.query(pos[head[b]], pos[b]);
                res = max(res, cur_heavy_path);
            }
            if (depth[a] > depth[b])
                swap(a, b);
            ll last_heavy_path = sg2.query(pos[a], pos[b]);
            res = max(res, last_heavy_path);
            // res = res + last_heavy_path;
            return res;
        };

        ll sum = accumulate(all(v), 0ll);
        if (sum >= x)
        {
            cout << 0 << endl;
            continue;
        }
        // deb(query1(1,0));
        // deb(reach(4,0));
        ll mn = INFF;
        for (int i = 0; i < n; i++)
        {
            ll low = 0, high = 1e12;
            while (low <= high)
            {
                ll mid = (low + high) / 2;
                ll cur_val = ori_v[i] + mid;
                int cur_dis = dis[i] + 1;
                int l = 0, h = dis[i] + 1;
                int opt_dis = 0;
                int opt_node = i;
                while (l <= h)
                {
                    int mid = (l + h) / 2;
                    int node = reach(i, mid);
                    if (query2(i, node) <= cur_val)
                    {
                        opt_dis = dis[i] - dis[node] + 1;
                        opt_node = node;
                        l = mid + 1;
                    }
                    else
                        h = mid - 1;
                }

                // ll total=sum-query1(i,opt_node);
                ll total = sum - find_dis(i, opt_dis);

                total += (opt_dis)*1ll * cur_val;

                if (total >= x)
                {
                    mn = min(mn, mid);
                    high = mid - 1;
                }
                else
                    low = mid + 1;
            }
        }
        cout << mn << endl;
        // deb(1);
    }

    return 0;
}
