vector<ll> bit;
vector<ll> v;
void update(ll k,ll val)
{
    ll n=v.size();
    n--;
    while(k<=n)
    {
        bit[k]+=val;
        k+=(k&(-k));
    }
}
ll pre(ll a)
{
    ll ans=0;
    while(a>0)
    {
        ans+=bit[a];
        a-=(a&(-a));
    }
    return ans;
}
ll query(ll a,ll b)
{
    return pre(b)-pre(a-1);
}
//resize v,bit to n+1 not n
//use 1 based indexing in input
//while takig input update(i,a[i]) to create bit for the first time
// in q-- loop update original array v too
// in q-- if we add x we need to pass (i,a-v[i]) because val is additional sum
