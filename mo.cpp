// ab aisa kar diya ki add() phir remove() toh kabhi freq negative nahi
// jaayega
//1-based hai indexing query array sab ka 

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
vi v;

struct qry
{
    int lc, rc;
    int bno;
    int i;
};
vector<qry> q;
int freq[(int)1e6 + 5];
ll ans = 0;
void add(int a)
{

    // if(freq[a]==a)
    ans -= (ll)freq[a] * freq[a] * a;
    freq[a]++;
    ans += (ll)freq[a] * freq[a] * a;
    // if(freq[a]==a)
    // ans++;
}

void remove(int a)
{

    ans -= (ll)freq[a] * freq[a] * a;
    freq[a]--;
    ans += (ll)freq[a] * freq[a] * a;
    // ans++;
}

bool cmp(qry &q1, qry &q2)
{
    if (q1.bno == q2.bno)
    {
        return q1.bno & 1 ? q1.rc > q2.rc : q1.rc < q2.rc;
    }
    return q1.bno < q2.bno;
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
    int n, m;
    cin >> n >> m;
    int B = (int)sqrt(n);
    v.resize(n + 1);
    q.resize(m + 1);
    for (int i = 1; i <= n; i++)
        cin >> v[i];
    // deb(9);
    for (int i = 1; i <= m; ++i)
    {
        cin >> q[i].lc;
        cin >> q[i].rc;
        q[i].bno = q[i].lc / B;
        q[i].i = i;
    }
    q[0].bno = -1;
    // q[0].lc=-1;

    sort(all(q), cmp);
    int teml = 1;
    int temr = 1;
    add(v[1]);
    vl res(m + 1);
    // cout << q[0].bno;

    for (int i = 1; i <= m; i++)
    {
        int lc = q[i].lc;
        int rc = q[i].rc;
        deb(lc, rc);

        while (teml > lc)
        {
            teml--;
            add(v[teml]);
        }
        while (temr < rc)
        {
            temr++;
            add(v[temr]);
        }

        while (teml < lc)
        {
            remove(v[teml]);
            teml++;
        }

        while (temr > rc)
        {
            remove(v[temr]);
            temr--;
        }
        res[q[i].i] = ans;
    }
    for (int i = 1; i <= m; i++)
        cout << res[i] << endl;

    return 0;
}

// mos + sqrt decomposition aur trees and query cf ka soln
// bucket hai gp type ki root n ka konsa gp hai
// getBlock se woh update karo
// ek alag array bhi rakho jo query mein  exact root n ke range
// mein dono side iterate karta hai
// isse update O(1) mein ho jaayega aur query O(root N) mein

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
const int N = 1e5 + 1;
const int M = 1e9 + 7;
vi adj[N];
vi v;

const int maxN = 100001;
const int BLK = 600;
int getBlock(int idx)
{
    return (idx + BLK - 1) / BLK;
}

// vi ar[maxN];
// int S[maxN] , T[maxN] , FT[2*maxN] , col[maxN];
int bucket[maxN];

struct qry
{
    int lc, rc;
    int bno;
    int i;
};
vector<qry> q;
int freq[(int)1e6 + 5];
ll ans = 0;
int ava[(int)1e6 + 3];
void add(int a)
{

    int idx = getBlock(freq[a]);
    bucket[idx]--;
    ava[freq[a]]--;
    freq[a]++;
    ava[freq[a]]++;
    int idx2 = getBlock(freq[a]);
    bucket[idx2]++;
    // sg.update(freq[a],1);
    // ans += (ll)freq[a] * freq[a] * a;
    // if(freq[a]==a)
    // ans++;
}

void remove(int a)
{
    int idx = getBlock(freq[a]);
    bucket[idx]--;
    ava[freq[a]]--;
    // sg.update(freq[a],-1);
    freq[a]--;
    // if(freq[a]>=0 and freq[a]<=1000000)
    ava[freq[a]]++;
    idx = getBlock(freq[a]);
    bucket[idx]++;
    return;
}
int getAns(int k, int n)
{
    int res = 0;
    int LB = getBlock(k);
    int RB = getBlock(n);

    if (LB == RB)
    {
        for (int i = k; i <= n; i++)
            res += ava[i];
    }
    else
    {
        for (int i = k; i <= LB * BLK; i++)
            res += ava[i];

        for (int i = LB + 1; i < RB; i++)
            res += bucket[i];

        for (int i = RB * BLK + 1; i <= n; i++)
            res += ava[i];
    }

    return res;
}

bool cmp(qry &q1, qry &q2)
{
    if (q1.bno == q2.bno)
    {
        return q1.bno & 1 ? q1.rc > q2.rc : q1.rc < q2.rc;
    }
    return q1.bno < q2.bno;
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
    int n, m;
    cin >> n;
    cin >> m;
    int B = (int)sqrt(n);
    v.resize(n + 1);
    vi col(n);
    for (int &val : col)
        cin >> val;
    for (int i = 0; i < n - 1; i++)
    {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    // vi euler;
    int timer = 0;
    vi tin(n), tout(n);
    // deb(v);
    function<void(int, int)> dfs = [&](int cur, int par)
    {
        tin[cur] = timer;
        for (auto ch : adj[cur])
        {
            if (ch != par)
            {
                timer++;
                dfs(ch, cur);
            }
        }
        tout[cur] = timer;
    };
    dfs(0, -1);
    // deb(tin,tout);

    for (int i = 1; i <= n; i++)
    {

        // cin >> v[i];
        // deb(tin[i]+1);
        v[tin[i - 1] + 1] = col[i - 1];
        deb(col[i], i);
    }
    // deb(tin);
    // deb(v);
    // deb(v);
    // deb(9);
    q.resize(m + 1);
    vi kk(m + 1);
    for (int i = 1; i <= m; ++i)
    {
        int l, k;
        cin >> l >> k;
        --l;
        kk[i] = k;
        // cin >> q[i].lc;
        // cin >> q[i].rc;
        q[i].lc = tin[l] + 1;
        q[i].rc = tout[l] + 1;
        q[i].bno = q[i].lc / B;
        q[i].i = i;
    }
    q[0].bno = -1;
    // q[0].lc=-1;

    sort(all(q), cmp);
    int teml = 1;
    int temr = 1;
    // vl sg_v(100000+3);
    // seg_sum sg(sz(sg_v),sg_v);
    add(v[1]);
    vl res(m + 1);

    // cout << q[0].bno;
    // deb(v);
    for (int i = 1; i <= m; i++)
    {
        int lc = q[i].lc;
        int rc = q[i].rc;
        // deb(lc, rc);
        while (teml > lc)
        {
            teml--;
            add(v[teml]);
        }
        // deb(1,rc,temr,sz(v));
        while (temr < rc)
        {
            temr++;
            // deb(temr,rc,v[temr]);
            add(v[temr]);
        }

        while (teml < lc)
        {
            remove(v[teml]);
            teml++;
        }

        while (temr > rc)
        {
            remove(v[temr]);
            temr--;
        }
        // deb(os);
        // res[q[i].i] = os.size()-os.order_of_key({kk[q[i].i],-1});
        if (kk[q[i].i] > 100000)
        {
            res[q[i].i] = 0;
            continue;
            assert(false);
            // kk[q[i].i]=100000;
        }
        res[q[i].i] = getAns(kk[q[i].i], 100000);
    }
    for (int i = 1; i <= m; i++)
        cout << res[i] << endl;

    return 0;
}

// codencode ka ye soln
#include <bits/stdc++.h>
#define REP(i, n) for (int i = 1; i <= n; i++)
#define mod 1000000007
#define pb push_back
#define ff first
#define ss second
#define ii pair<int, int>
#define vi vector<int>
#define vii vector<ii>
#define lli long long int
#define INF 1000000000
#define endl '\n'
const double PI = 3.141592653589793238460;
typedef std::complex<double> Complex;
typedef std::valarray<Complex> CArray;

using namespace std;
const int maxN = 100001;
const int BLK = 600;

vi ar[maxN];
int S[maxN], T[maxN], FT[2 * maxN], col[maxN];
int nodeF[maxN], eleF[maxN], FF[maxN], bucket[maxN];
int ans[maxN], n;
int timer;

struct query
{
    int l;
    int r;
    int idx;
    int k;
};

query Q[maxN];

void dfs(int node, int par)
{
    S[node] = timer;
    FT[timer] = node;
    timer++;

    for (int child : ar[node])
        if (child != par)
            dfs(child, node);

    T[node] = timer;
    FT[timer] = node;
    timer++;
}

int getBlock(int idx)
{
    return (idx + BLK - 1) / BLK;
}

void add(int idx)
{
    int node = FT[idx];
    int c = col[node];
    nodeF[node]++;

    if (nodeF[node] == 2)
    {
        eleF[c]++;
        FF[eleF[c]]++;
        bucket[getBlock(eleF[c])]++;

        FF[eleF[c] - 1]--;
        bucket[getBlock(eleF[c] - 1)]--;
    }
}

void remove(int idx)
{
    int node = FT[idx];
    int c = col[node];
    nodeF[node]--;

    if (nodeF[node] == 1)
    {
        eleF[c]--;
        FF[eleF[c]]++;
        bucket[getBlock(eleF[c])]++;

        FF[eleF[c] + 1]--;
        bucket[getBlock(eleF[c] + 1)]--;
    }
}

bool comp(query a, query b)
{
    int x = a.l / BLK;
    int y = b.l / BLK;

    if (x != y)
        return x < y;

    if (x % 2)
        return a.r < b.r;
    else
        return a.r > b.r;
}

int getAns(int k, int n)
{
    int res = 0;
    int LB = getBlock(k);
    int RB = getBlock(n);

    if (LB == RB)
    {
        for (int i = k; i <= n; i++)
            res += FF[i];
    }
    else
    {
        for (int i = k; i <= LB * BLK; i++)
            res += FF[i];

        for (int i = LB + 1; i < RB; i++)
            res += bucket[i];

        for (int i = RB * BLK + 1; i <= n; i++)
            res += FF[i];
    }

    return res;
}

int main()
{
    int q, a, b, k;
    cin >> n >> q;

    REP(i, n)
    cin >> col[i];

    REP(i, n - 1)
    cin >> a >> b,
        ar[a].pb(b), ar[b].pb(a);

    timer = 1;
    dfs(1, -1);

    REP(i, q)
    {
        cin >> a >> k;
        Q[i].l = S[a];
        Q[i].r = T[a];
        Q[i].k = k;
        Q[i].idx = i;
    }

    sort(Q + 1, Q + 1 + q, comp);

    int ML = 1, MR = 0;

    REP(i, q)
    {
        int L = Q[i].l;
        int R = Q[i].r;
        int idx = Q[i].idx;
        k = Q[i].k;

        while (MR < R)
            MR++, add(MR);

        while (ML > L)
            ML--, add(ML);

        while (MR > R)
            remove(MR), MR--;

        while (ML < L)
            remove(ML), ML++;

        ans[idx] = getAns(k, n);
    }

    REP(i, q)
    cout << ans[i] << endl;
}

// mo's with update
// yahan spoj ka ADAUNIQ
// isme unique nikalna hai distinct nahi
// isme [x,y) mtlb x window mein hain y nahi
// first writing without coordinateCompression
// Note: We also have to coordinateCompress the update values in query

#include <bits/stdc++.h>
using namespace std;

const int N = 2 * 1e5;

class query
{
public:
    int id, l, r, res, time;
    //    int block;
};
vector<query> qv;
vector<pair<int, int>> updateQueries;

int distinct = 0; // distinct elements in current window
int cnt[N + 5];   // stores the frequency

void add(int val)
{
    cnt[val]++;
    if (cnt[val] == 1)
        distinct++;
    if (cnt[val] == 2)
        distinct--;
    // we are finding unique values in a range
    // if we find duplicate, the kind will no longer be distinct
    // not same distinct as in DQUERY
}
void rem(int val)
{
    cnt[val]--;
    if (cnt[val] == 0)
        distinct--;
    if (cnt[val] == 1)
        distinct++;
}

void update(vector<int> &v, int i, int x, int y)
{
    int idx = updateQueries[i].first;
    int val = updateQueries[i].second;

    int old = v[idx];
    v[idx] = val;
    updateQueries[i].second = old;

    if (idx >= x && idx < y)
    { // as our range is [x, y)
        rem(old);
        add(val);
    }
}

int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);

    int n, num_q;
    cin >> n >> num_q;
    vector<int> v(n);
    for (int i = 0; i < n; i++)
        cin >> v[i];

    int sz = pow(n, 2. / 3.) + 1;

    for (int i = 0; i < num_q; i++)
    {

        int c;
        cin >> c;
        if (c == 1)
        {
            int idx, val;
            cin >> idx >> val;
            updateQueries.push_back(make_pair(idx, val));
        }
        else if (c == 2)
        {
            query q;
            cin >> q.l;
            cin >> q.r;

            q.id = i;
            q.time = updateQueries.size();
            //            q.block = (q.l)/sz;
            qv.push_back(q);
        }
    }

    // sort queries
    sort(qv.begin(), qv.end(), [&](query a, query b)
         {
             if ((a.l) / sz == (b.l) / sz)
             {
                 if ((a.r) / sz == (b.r) / sz)
                     return a.time < b.time;
                 return ((a.r) / sz) < ((b.r) / sz);
             }
             return (a.l) < (b.l); });

    int x = 0, y = 0; // maintain current window, [x, y)
    int current_time = 0;
    for (int i = 0; i < qv.size(); i++)
    {

        // update time
        int time = qv[i].time;

        while (current_time < time)
        {
            update(v, current_time, x, y);
            current_time++;
        }
        while (current_time > time)
        {
            current_time--;
            update(v, current_time, x, y);
        }

        // add y
        while (y <= qv[i].r)
        {
            add(v[y]);
            y++;
        }
        // removing y
        while (y > (qv[i].r + 1))
        {
            y--;
            rem(v[y]);
        }
        // removing x
        while (x < qv[i].l)
        {
            rem(v[x]);
            x++;
        }
        // add x
        while (x > qv[i].l)
        {
            x--;
            add(v[x]);
        }

        qv[i].res = distinct;
    }

    sort(qv.begin(), qv.end(), [&](query a, query b)
         { return a.id < b.id; });

    for (int i = 0; i < qv.size(); i++)
    {
        cout << qv[i].res << '\n';
    }

    return 0;
}

/*
8 8
1 2 3 3 1 2 3 3
2 1 3
2 0 3
2 0 7
1 3 4
1 7 0
2 1 3
2 0 3
2 0 7
*/

// apna gfg wala q ka mo's with update jisme freq 2 hone chahiye
#include <bits/stdc++.h>
using namespace std;

#define fast ios_base::sync_with_stdio(false), cin.tie(NULL), cout.tie(NULL)

const int N = 2 * 1e5;

class query
{
public:
    int id,
        l,
        r,
        res,
        time;
};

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
    int tc;
    cin >> tc;
    while (tc--)
    {

        vector<query> qv;
        vector<pair<int, int>> updateQueries;

        int ans = 0;          // distinct elements in current window
        int cnt[N + 5] = {0}; // stores the frequency
        int n, num_q;
        cin >> n >> num_q;
        vector<int> v(n);
        for (int i = 0; i < n; i++)
            cin >> v[i];

        int sz = pow(n, 2. / 3.) + 1;

        for (int i = 0; i < num_q; i++)
        {

            int c;
            cin >> c;
            if (c == 1)
            {
                int idx, val;
                cin >> idx >> val;
                idx--;
                updateQueries.push_back(make_pair(idx, val));
            }
            else if (c == 2)
            {
                query q;
                // cout << "tyep2" ;
                cin >> q.l;
                cin >> q.r;
                q.l--;
                q.r--;
                q.id = i;
                q.time = updateQueries.size();
                //            q.block = (q.l)/sz;
                qv.push_back(q);
            }
        }
        // cout << qv.size();

        // sort queries
        sort(qv.begin(), qv.end(), [&](query a, query b)
             {
        if ((a.l) / sz == (b.l) / sz) {
          if ((a.r) / sz == (b.r) / sz)
            return a.time < b.time;
          return ((a.r) / sz) < ((b.r) / sz);
        }
        return (a.l) < (b.l); });

        auto add = [&](int val)
        {
            cnt[val]++;
            if (cnt[val] == 2)
                ans++;
            if (cnt[val] == 3)
                ans--;
        };
        auto rem = [&](int val)
        {
            cnt[val]--;
            if (cnt[val] == 2)
                ans++;
            if (cnt[val] == 1)
                ans--;
        };
        auto update = [&](vector<int> &v, int i, int x, int y)
        {
            int idx = updateQueries[i].first;
            int val = updateQueries[i].second;

            int old = v[idx];
            v[idx] = val;
            updateQueries[i].second = old;

            if (idx >= x && idx < y)
            { // as our range is [x, y)
                rem(old);
                add(val);
            }
        };

        int x = 0, y = 0; // maintain current window, [x, y)
        int current_time = 0;
        // cout << qv.size() << endl;
        for (int i = 0; i < qv.size(); i++)
        {

            // update time
            int time = qv[i].time;

            while (current_time < time)
            {
                update(v, current_time, x, y);
                current_time++;
            }
            while (current_time > time)
            {
                current_time--;
                update(v, current_time, x, y);
            }

            // add y
            while (y <= qv[i].r)
            {
                add(v[y]);
                y++;
            }
            // removing y
            while (y > (qv[i].r + 1))
            {
                y--;
                rem(v[y]);
            }
            // removing x
            while (x < qv[i].l)
            {
                rem(v[x]);
                x++;
            }
            // add x
            while (x > qv[i].l)
            {
                x--;
                add(v[x]);
            }

            qv[i].res = ans;
        }

        sort(qv.begin(), qv.end(), [&](query a, query b)
             { return a.id < b.id; });

        for (int i = 0; i < qv.size(); i++)
        {
            cout << qv[i].res << '\n';
        }
    }

    return 0;
}
