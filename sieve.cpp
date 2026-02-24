vector<int> isprime(1e6+1,1);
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
 for(int i=2;i*i<=1e6+1;i++)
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
