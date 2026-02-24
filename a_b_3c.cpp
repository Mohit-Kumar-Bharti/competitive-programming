// ye a+2b+5c type ko solve karega
// isme mod nahi liye overflow ho sakta hai
// isme digit dp ka use hai
// time complexity dekh lo
// agr a+b+3c iss type ka change fun ke loop se ho jaayega
// isme non-negative integral solution dega
// agr postive chahiye toh (tar_sum - coeff ka sum) aur agr coefficient ka sum jyaada hai pehle hi toh 0
// agr equation hi 2 variable ka hai toh loop hatana hoga
// agr equation jyaada varible ka hai ya coeefieicnt itna bada hai ki 50a + 20b toh isme carry/extra mein 2 digit jaa skta toh ye method mein pura state change karna hoga

//isme agar aisa kuch chahiye 3 disinct number chahiye a + b + b = s toh usko variable transform karke karo jaise maan lete hai y1=a,y1+y2,c=y1+y2+y3 aise mein sochke dekho
// feel aise kar sakte ki dp[1][0] bata raha num ke 1st postion tak aisa count ki teeno number ka final sum ka digit num ke 1st position jaisa ho aur aage mtlb idx-1 ko 0 extra pass kare
//  atcoder ABC 198 F problem mein use hua
//    Let us consider the following DP:

// dp[
// i ][
// j ]= the number of tuples of non-negative integers
// (x,y,z) with
// i or less digits, such that the last
// i digits of
// x+y+4z are equal to those of
// S, and
// j is carried to the next digit

// This time, the carry is at most
// t, so we only have to consider the range
// 0≤j≤5. If we count the number of tuples of integers between
// 0 and
// 9 (inclusive) such that
// a+b+4c=X for each
// X, the transitions can be performed fast.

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
int dp[20][23];
vi num;

int fun(int idx, int extra)
{
    // deb(idx,extra);
    if (idx == sz(num))
    {
        if (extra == 0)
            return 1;
        return 0;
    }
    if (dp[idx][extra] != -1)
        return dp[idx][extra];
    int ans = 0;
    for (int i = 0; i <= 9; i++)
    {
        for (int j = 0; j <= 9; j++)
        {
            for (int k = 0; k <= 9; k++)
            {
                // deb(idx,i,j,k,sum);
                for (int ii = 0; ii <= 9; ii++)
                {
                    int sum = i + 2 * j + 5 * k + ii;
                    if (sum / 10 == extra and sum % 10 == num[idx])
                    {
                        ans += fun(idx + 1, ii);
                    }
                }
                // if(sum%10 == num[idx]){
                //   // ans++;
                //    ans+=fun(idx+1,sum/10);
                // }
            }
        }
    }
    return dp[idx][extra] = ans;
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
    mem(dp, -1);
    int s;
    cin >> s;
    int tem = s;
    while (tem)
    {
        num.pb(tem % 10);
        tem /= 10;
    }
    if (num.size() == 0)
        num.pb(0);

    num.pb(0);
    reverse(all(num));
    // deb(num);

    // fun(0, 0); ye bhi call kar sakte
    fun(1, 0);
    // cout << dp[2][0] << endl;
    // cout << dp[2][1] << endl;
    cout << dp[1][0] << endl;

    return 0;
}

// mod ke saath positive integral soln a + 2b + 5c ka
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
template <const int &MOD>
struct _m_int
{
    int val;

    _m_int(int64_t v = 0)
    {
        if (v < 0)
            v = v % MOD + MOD;
        if (v >= MOD)
            v %= MOD;
        val = int(v);
    }

    _m_int(uint64_t v)
    {
        if (v >= MOD)
            v %= MOD;
        val = int(v);
    }

    _m_int(int v) : _m_int(int64_t(v)) {}
    _m_int(unsigned v) : _m_int(uint64_t(v)) {}

    explicit operator int() const { return val; }
    explicit operator unsigned() const { return val; }
    explicit operator int64_t() const { return val; }
    explicit operator uint64_t() const { return val; }
    explicit operator double() const { return val; }
    explicit operator long double() const { return val; }

    _m_int &operator+=(const _m_int &other)
    {
        val -= MOD - other.val;
        if (val < 0)
            val += MOD;
        return *this;
    }

    _m_int &operator-=(const _m_int &other)
    {
        val -= other.val;
        if (val < 0)
            val += MOD;
        return *this;
    }

    static unsigned fast_mod(uint64_t x, unsigned m = MOD)
    {
#if !defined(_WIN32) || defined(_WIN64)
        return unsigned(x % m);
#endif
        // Optimized mod for Codeforces 32-bit machines.
        // x must be less than 2^32 * m for this to work, so that x / m fits in an unsigned 32-bit int.
        unsigned x_high = unsigned(x >> 32), x_low = unsigned(x);
        unsigned quot, rem;
        asm("divl %4\n"
            : "=a"(quot), "=d"(rem)
            : "d"(x_high), "a"(x_low), "r"(m));
        return rem;
    }

    _m_int &operator*=(const _m_int &other)
    {
        val = fast_mod(uint64_t(val) * other.val);
        return *this;
    }

    _m_int &operator/=(const _m_int &other)
    {
        return *this *= other.inv();
    }

    friend _m_int operator+(const _m_int &a, const _m_int &b) { return _m_int(a) += b; }
    friend _m_int operator-(const _m_int &a, const _m_int &b) { return _m_int(a) -= b; }
    friend _m_int operator*(const _m_int &a, const _m_int &b) { return _m_int(a) *= b; }
    friend _m_int operator/(const _m_int &a, const _m_int &b) { return _m_int(a) /= b; }

    _m_int &operator++()
    {
        val = val == MOD - 1 ? 0 : val + 1;
        return *this;
    }

    _m_int &operator--()
    {
        val = val == 0 ? MOD - 1 : val - 1;
        return *this;
    }

    _m_int operator++(int)
    {
        _m_int before = *this;
        ++*this;
        return before;
    }
    _m_int operator--(int)
    {
        _m_int before = *this;
        --*this;
        return before;
    }

    _m_int operator-() const
    {
        return val == 0 ? 0 : MOD - val;
    }

    friend bool operator==(const _m_int &a, const _m_int &b) { return a.val == b.val; }
    friend bool operator!=(const _m_int &a, const _m_int &b) { return a.val != b.val; }
    friend bool operator<(const _m_int &a, const _m_int &b) { return a.val < b.val; }
    friend bool operator>(const _m_int &a, const _m_int &b) { return a.val > b.val; }
    friend bool operator<=(const _m_int &a, const _m_int &b) { return a.val <= b.val; }
    friend bool operator>=(const _m_int &a, const _m_int &b) { return a.val >= b.val; }

    static const int SAVE_INV = int(1e6) + 5;
    static _m_int save_inv[SAVE_INV];

    static void prepare_inv()
    {
        // Ensures that MOD is prime, which is necessary for the inverse algorithm below.
        for (int64_t p = 2; p * p <= MOD; p += p % 2 + 1)
            assert(MOD % p != 0);

        save_inv[0] = 0;
        save_inv[1] = 1;

        for (int i = 2; i < SAVE_INV; i++)
            save_inv[i] = save_inv[MOD % i] * (MOD - MOD / i);
    }

    _m_int inv() const
    {
        if (save_inv[1] == 0)
            prepare_inv();

        if (val < SAVE_INV)
            return save_inv[val];

        _m_int product = 1;
        int v = val;

        do
        {
            product *= MOD - MOD / v;
            v = MOD % v;
        } while (v >= SAVE_INV);

        return product * save_inv[v];
    }

    _m_int pow(int64_t p) const
    {
        if (p < 0)
            return inv().pow(-p);

        _m_int a = *this, result = 1;

        while (p > 0)
        {
            if (p & 1)
                result *= a;

            p >>= 1;

            if (p > 0)
                a *= a;
        }

        return result;
    }

    friend ostream &operator<<(ostream &os, const _m_int &m)
    {
        return os << m.val;
    }
};

template <const int &MOD>
_m_int<MOD> _m_int<MOD>::save_inv[_m_int<MOD>::SAVE_INV];

extern const int MOD = 1000000007;
using mod_int = _m_int<MOD>;

const int n_fac = 1000002;
mod_int fac[n_fac];

void pre_fac()
{
    fac[0] = 1;
    for (int i = 1; i < n_fac; i++)
    {
        fac[i] = fac[i - 1] * i;
    }
}

mod_int ncr(int n, int r)
{
    if (n < r || r < 0)
        return 0;
    return fac[n] * fac[r].inv() * fac[n - r].inv();
}
mod_int dp[20][23];
int done[20][23];
vi num;

mod_int fun(int idx, int extra)
{
    // deb(idx,extra);
    if (idx == sz(num))
    {
        if (extra == 0)
            return 1;
        return 0;
    }
    if (done[idx][extra] != 0)
        return dp[idx][extra];
    mod_int ans = 0;
    for (int i = 0; i <= 9; i++)
    {
        for (int j = 0; j <= 9; j++)
        {
            for (int k = 0; k <= 9; k++)
            {
                // deb(idx,i,j,k,sum);
                for (int ii = 0; ii <= 9; ii++)
                {
                    int sum = i + 2 * j + 5 * k + ii;
                    if (sum / 10 == extra and sum % 10 == num[idx])
                    {
                        ans += fun(idx + 1, ii);
                    }
                }
                // if(sum%10 == num[idx]){
                //   // ans++;
                //    ans+=fun(idx+1,sum/10);
                // }
            }
        }
    }
    done[idx][extra] = 1;
    return dp[idx][extra] = ans;
}

int32_t main()
{
    /****************************************/
    /****************************************/
    fast;

    /****************************************/
    /****************************************/
    // mem(dp,-1);
    int s;
    cin >> s;
    if (s < 8)
    {
        cout << 0 << endl;
        return 0;
    }
    s -= 8;
    int tem = s;

    while (tem)
    {
        num.pb(tem % 10);
        tem /= 10;
    }
    if (num.size() == 0)
        num.pb(0);

    num.pb(0);
    reverse(all(num));
    // deb(num);

    // fun(0, 0); ye bhi call kar sakte
    fun(1, 0);
    // cout << dp[2][0] << endl;
    // cout << dp[2][1] << endl;
    cout << dp[1][0] << endl;

    return 0;
}
