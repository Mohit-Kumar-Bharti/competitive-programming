//range min query
//********************************************
class seg_min
{
public:
    int nn;
    vector<int> v;
    vector<int> seg;
    seg_min(int n, vector<int> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build_seg();
    }
    int build_seg(int ss = 0, int se = nn - 1, int si = 0)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        int le = build_seg(ss, mid, 2 * si + 1);
        int ri = build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = min(le, ri);
    }

    int query_seg(int l, int r, int ss = 0, int se = nn - 1, int si = 0)
    {
        if (se < l || ss > r)
        {

            return INT_MAX;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        int le = query_seg(l, r, ss, mid, 2 * si + 1);
        int ri = query_seg(l, r, mid + 1, se, 2 * si + 2);

        return min(le, ri);
    }
    //update mein value hai diffe nhi min query mein
    //phir bhi vector v bhi update kr hi lo
    void update_seg(int pos, int new_val, int ss = 0, int se = nn - 1, int si = 0)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = min(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    }

}

// nn=2*k+1;
// cin >> n;
//  v.resize(nn);
//seg.resize(4*nn);
//for(int i=0;i<k;i++)
//    {
//    v[even[i]]=i;
//}

//build_seg();
//0 based
//build called after v[i] input

//*************************************
//max query
int nn;
vector<int> v;
vector<int> seg;
int build_seg(int ss = 0, int se = nn - 1, int si = 0)
{
    if (ss == se)
    {
        seg[si] = v[ss];
        return seg[si];
    }
    int mid = (ss + se) / 2;

    int le = build_seg(ss, mid, 2 * si + 1);
    int ri = build_seg(mid + 1, se, 2 * si + 2);

    return seg[si] = max(le, ri);
}

int query_seg(int l, int r, int ss = 0, int se = nn - 1, int si = 0)
{
    if (se < l || ss > r)
    {

        return INT_MIN;
    }
    if (l <= ss && r >= se)
        return seg[si];
    int mid = (ss + se) / 2;
    int le = query_seg(l, r, ss, mid, 2 * si + 1);
    int ri = query_seg(l, r, mid + 1, se, 2 * si + 2);

    return max(le, ri);
}
//update mein value hai diffe nhi max query mein
//phir bhi vector v bhi update kr hi lo
void update_seg(int pos, int new_val, int ss = 0, int se = nn - 1, int si = 0)
{
    if (ss == se)
    {
        seg[si] = new_val;
    }
    else
    {
        int tm = (ss + se) / 2;
        if (pos <= tm)
            update_seg(pos, new_val, ss, tm, 2 * si + 1);
        else
            update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
        seg[si] = max(seg[si * 2 + 1], seg[si * 2 + 2]);
    }
}

// nn=2*k+1;
// cin >> n;
//  v.resize(nn);
//seg.resize(4*nn);
//for(int i=0;i<k;i++)
//    {
//    v[even[i]]=i;
//}

//build_seg();
//0 based
//build called after v[i] input
//**********************
//sum query
int nn;
vector<int> v;
vector<ll> seg;
ll build_seg(int ss = 0, int se = nn - 1, int si = 0)
{
    if (ss == se)
    {
        seg[si] = v[ss];
        return seg[si];
    }
    int mid = (ss + se) / 2;

    ll le = build_seg(ss, mid, 2 * si + 1);
    ll ri = build_seg(mid + 1, se, 2 * si + 2);

    return seg[si] = le + ri;
}

ll query_seg(int l, int r, int ss = 0, int se = nn - 1, int si = 0)
{
    if (se < l || ss > r)
    {

        return 0;
    }
    if (l <= ss && r >= se)
        return seg[si];
    int mid = (ss + se) / 2;
    ll le = query_seg(l, r, ss, mid, 2 * si + 1);
    ll ri = query_seg(l, r, mid + 1, se, 2 * si + 2);

    return le + ri;
}
void update_seg(int i, ll diff, int ss = 0, int se = nn - 1, int si = 0)
{
    if (i < ss || i > se)
        return;

    seg[si] += (diff);
    if (se > ss)
    {

        int mid = (ss + se) / 2;
        update_seg(i, diff, ss, mid, 2 * si + 1);
        update_seg(i, diff, mid + 1, se, 2 * si + 2);
    }

    // return le+ri;
}
// long long mein diff bhejna sum query ll ka hai

//update mein diff jaayega aur v ko bhi update
// nn=2*k+1;
// cin >> n;
//  v.resize(nn);
//seg.resize(4*nn);
//for(int i=0;i<k;i++)
//    {
//    v[even[i]]=i;
//}

//build_seg();
//0 based
//build called after v[i] input

int nn;
vector<int> v;
vector<int> seg;
int build_seg(int ss = 0, int se = nn - 1, int si = 0)
{
    if (ss == se)
    {
        seg[si] = v[ss];
        return seg[si];
    }
    int mid = (ss + se) / 2;

    int le = build_seg(ss, mid, 2 * si + 1);
    int ri = build_seg(mid + 1, se, 2 * si + 2);

    return seg[si] = le ^ ri;
}

int query_seg(int l, int r, int ss = 0, int se = nn - 1, int si = 0)
{
    if (se < l || ss > r)
    {

        return 0;
    }
    if (l <= ss && r >= se)
        return seg[si];
    int mid = (ss + se) / 2;
    int le = query_seg(l, r, ss, mid, 2 * si + 1);
    int ri = query_seg(l, r, mid + 1, se, 2 * si + 2);

    return le ^ ri;
}
//xor ke liye
//return 0 INT_MAX nhi kyunki 0^x=x hota hai

//range query
//update hi range mein hoga
//query hi point ka aayega
//isme bhi update diff hi hai mtlb additional number

int nn;
vector<int> v;
vector<ll> seg;
void build_seg(int ss = 0, int se = nn - 1, int si = 0)
{
    if (ss == se)
    {
        seg[si] = v[ss];
        return;
        // seg[si];
    }
    int mid = (ss + se) / 2;

    build_seg(ss, mid, 2 * si + 1);
    build_seg(mid + 1, se, 2 * si + 2);

    seg[si] = 0;
}

ll query_seg(int l, int ss = 0, int se = nn - 1, int si = 0)
{

    if (se == ss)
        return seg[si];
    int mid = (ss + se) / 2;
    if (l <= mid)
        return seg[si] + query_seg(l, ss, mid, 2 * si + 1);
    else
        return seg[si] + query_seg(l, mid + 1, se, 2 * si + 2);

    // return le + ri;
}
void update_seg(int l, int r, ll diff, int ss = 0, int se = nn - 1, int si = 0)
{
    if (l > r)
        return;

    if (l == ss && r == se)
        seg[si] += (diff);
    else
    {

        int mid = (ss + se) / 2;
        update_seg(l, min(r, mid), diff, ss, mid, 2 * si + 1);
        update_seg(max(l, mid + 1), r, diff, mid + 1, se, 2 * si + 2);
    }

    // return le+ri;
}

//spoj ka gss1 update ke saath
//ye 1 based hai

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

struct data
{
    ll sum, pref, suff, ans;
};
vector<data> t(8 * 1e5 + 3);

data combine(data l, data r)
{
    data res;
    res.sum = l.sum + r.sum;
    res.pref = max(l.pref, l.sum + r.pref);
    res.suff = max(r.suff, r.sum + l.suff);
    res.ans = max(max(l.ans, r.ans), l.suff + r.pref);
    return res;
}
data make_data(int val)
{
    data res;
    res.sum = val;
    res.pref = res.suff = res.ans = max(0, val);
    return res;
}

void build(vl &a, int v, int tl, int tr)
{
    if (tl == tr)
    {
        t[v] = make_data(a[tl]);
    }
    else
    {
        int tm = (tl + tr) / 2;
        build(a, v * 2, tl, tm);
        build(a, v * 2 + 1, tm + 1, tr);
        t[v] = combine(t[v * 2], t[v * 2 + 1]);
    }
}

void update(int v, int tl, int tr, int pos, int new_val)
{
    if (tl == tr)
    {
        t[v] = make_data(new_val);
    }
    else
    {
        int tm = (tl + tr) / 2;
        if (pos <= tm)
            update(v * 2, tl, tm, pos, new_val);
        else
            update(v * 2 + 1, tm + 1, tr, pos, new_val);
        t[v] = combine(t[v * 2], t[v * 2 + 1]);
    }
}

data query(int v, int tl, int tr, int l, int r)
{
    if (l > r)
        return make_data(0);
    if (l == tl && r == tr)
        return t[v];
    int tm = (tl + tr) / 2;
    return combine(query(v * 2, tl, tm, l, min(r, tm)),
                   query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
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
    int m;
    cin >> n >> m;
    vl a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    build(a, 1, 1, n);
    while (m--)
    {
        int k, u;
        cin >> k >> u;
        update(1, 1, n, k, u);
        data tem = query(1, 1, n, 1, n);
        ll ans = tem.ans;
        cout << ans << endl;
    }

    return 0;
}
