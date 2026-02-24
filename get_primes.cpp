vector<int> isprime(1e6+1,1);
vector<int> primes;
void sieve(int n)
{
 isprime[0]=isprime[1]=0;
 for(int i=2;i*i<=n;i++)
 {
  if(isprime[i])
  {
    sie.pb(i);
    for(int j=i*i;j<=n;j+=i)
    {
      isprime[j]=0;

    }
  }
 }
}

void sieve()
{
 isprime[0]=isprime[1]=0;
 for(int i=2;i*i<=1e6;i++)
 {
  if(isprime[i])
  {
    
    for(int j=i*i;j<=1e6+1;j+=i)
    {
      isprime[j]=0;

    }
  }
 }
}
//to check if large input is prime or not
void get_primes(int n)
{
  sieve(n);
 for(int i=2;i<=n;i++)
  if(isprime[i])
    primes.pb(i);
}
void get_primes()
{
  sieve();
 for(int i=2;i<=1e6;i++)
  if(isprime[i])
    primes.pb(i);
}
int check_prime(ll n)
{
  sieve(sqrt(n));
  if(n<=1e6)
  return isprime[n];
  get_primes(sqrt(n));
  for(int val : primes)
  {
    if(val>sqrt(n))
    return 1;
    if(n%val==0)
    return 0;
  }
  return 1;
}

//all repeating digits are present multiple times
//to get al prime factors
vector<int> primefactors(ll n)
{
  sieve();
  get_primes(sqrt(n));
  vector<int> factors;
  ll pf_idx=0;ll pfval=primes[pf_value];
  while(pfval*pfval<=n)
  {
    while(n%pfval==0)
    {
      factors.pb(val);
      n/=pfval;
    }
    pfval=primes[++pf_value];
  }
  if(n!=1)
  factors.pb(n);
  return factors;

}
//Totient function to find co-prime till n
ll euler_phi(ll n)
{
  get_primes(sqrt(n));
  ll ans=n;
  ll pf_idx=0;ll pfval=primes[pf_idx];
  while(pfval*pfval<=n)
  {
    if(n%pfval==0)
    {
      ans-=ans/pfval;

    }
    while(n%pfval==0) n/=pfval;
    pfval=primes[++pf_idx];
  }
  if(n!=1) ans-=ans/n;
  return ans;

}
// to count number of divisors
ll num_divisors(ll n)
{
  get_primes(sqrt(n));
  ll pf_idx=0;ll pfval=primes[pf_idx];
  ll ans=1;
  while(pfval*pfval<=n)
  {
    ll ct=0;
    if(n%pfval==0)
    {
      while(n%pfval==0)
      {
        ct++;
        n/=pfval;
      }
    }
    ans*=(ct+1);
    pfval=primes[++pf_idx];
  }
  if(n!=1)ans*=2;
  return ans;
}



