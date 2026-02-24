ll xg,yg,dg;
void ext_euclid(ll a,ll b)
{
  if(b==0) 
  {
    xg=1;
    yg=0;
    dg=a;
    return;
  }

  ext_euclid(b,a%b);
  ll x1=yg;
  ll y1=xg-(a/b)*yg;
  xg=x1;
  yg=y1;
}