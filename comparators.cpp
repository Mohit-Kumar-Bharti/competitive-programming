//set mein greater<int>
//set mein greater<pair<int,int>>
set<pii, greater<pii>> st;
st.insert({2, 3});
st.insert({2, 2});

//kyunki set mein elements unique hote hain
//cmp waisa hona chahiye
//vector mein toh duplicate chalta hai obviously
//vector mein 2 element vector ka compare hota hai
//set mein aise socho ki jo already element hai usse compare hota hai

//dekho isme unique hi gaya
//ab custom cmp mein unique mtlb cmp ke hisaab se unique na ki humlog ke hisaab se

#include <bits/stdc++.h>

using namespace std;

#define endl '\n'
#define int long long

const int N = 1e5 + 20;

int m[N];

struct comp
{
    bool operator()(const pair<int, int> &lhs, const pair<int, int> &rhs) const
    {
        return lhs.first > rhs.first;
    }
};

int32_t main()
{
    ios_base ::sync_with_stdio(0);
    cin.tie(0);

    set<pair<int, int>, comp> s;
    s.insert({1, 1});
    s.insert({1, 2});
    s.insert({1, 3});
    s.insert({1, 4});

    for (auto x : s)
        cout << "(" << x.first << "," << x.second << ")  ";
    cout << endl;
    return 0;
}

I expected the above code to print : (1, 4)(1, 3)(1, 2)(1, 1)But it only prints :

    (1, 1)

    //ye uparwala code galat hua na
    //shi tareeka

    All elements in a set must be unique when compared using the comparator.

    The comparator considers two elements a and b equal if a < b
        == false and
    b < a == false

        In your case all elements are considered equal by the set since only the first element of each pair is compared a simple fix would be

        struct comp
{
    bool operator()(const pair<int, int> &lhs, const pair<int, int> &rhs) const
    {
        return lhs.first == rhs.first ? lhs.second > rhs.second : lhs.first > rhs.first;
    }
};

// ye upar wala blog apne aap mein kaafi hai
//set<data_type,cmp> st;
//aise cmp pass krte hain
//multiset mein bhi aise hi cmp laga liya mein shayad shi hai

//C++ by default max heap hai
//min ke liye : ye teeno hai
//set<int,greater<int>> a;
// map<int,string,greater<int>> b;
// priority_queue<int,vector<int>,greater<int>> c;
// set aur multiset aur vector mein Luv bhaiya ka funda shi hai but in pq,just ulta karo tab hoga ,set mein unique element ka dhyan
// aise rakho ki a,b and b,a dono false aata cmp se toh set usko duplicate maanta hai

priority_queue<int, vector<int>, cmp> pq;
pq.push(23);
pq.push(23);
pq.push(24);
pq.push(21);
while (!pq.empty())
{
    cout << pq.top() << endl;
    pq.pop();
}

//    pq mein bs vector<T> likhna hai alag se bs
//    aur pq mein duplicate reh skta hai

// 1 naya tareeka
auto cmp = [](const Edge &x, const Edge &y)
{ return x.w < y.w; };

int main()
{
    int M = 4;
    set<Edge, bool (*)(const Edge &, const Edge &)> v(cmp);
    for (int i = 0; i < M; ++i)
    {
        int a, b, w;
        cin >> a >> b >> w;
        v.insert({a, b, w});
    }
    for (Edge e : v)
        cout << e.a << " " << e.b << " " << e.w << "\n";
}
You can also use the following syntax to declare set v using a lambda

    set<Edge, decltype(cmp)>
        v(cmp);

// par abhi dono mein functor hi use karo

//vector descending order
//using lamda function as sort parameter
//const int& a is to make sure that a is passed through reference
//but cannot be changed
//[] is not taking any closer
//shayad (const auto& a,const auto& b) bhi use kar sakte hain
//Luv bhaiya bole the jaisa chahiye waise cmp mein likh do
// a < b; ascending ke liye
vi v(n);
for (int i = 0; i < n; i++)
    cin >> v[i];
sort(all(v), [](const int &a, const int &b)
     { return a > b; });

//another example auto use karke
//agr .ff same hua toh alag se handle kiya
//agr sirf .ff hi imp hai baaki ka order nhi toh chhor sakta hu
int n;
cin >> n;
vii v(n);
for (int i = 0; i < n; i++)
{

    cin >> v[i].ff;
    cin >> v[i].ss;
}
sort(all(v), [](const auto &a, const auto &b)
     {
         if (a.ff != b.ff)
             return a.ff < b.ff;
         return a.ss < b.ss;
     });
for (auto val : v)
    cout << val.ff << " " << val.ss << endl;