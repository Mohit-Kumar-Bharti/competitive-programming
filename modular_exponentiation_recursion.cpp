long long int mod_exp(long long int a,long long int b,long long int c)
{
    
    ll ans=1;
    a %= c;
	while(b)
	{
		if(b&1)
			ans=(ans*a)%c;
		b/=2;
		a=(a*a)%c;
	}
	return (ans%c);
    
}


const int F=1000009;
//1e6 
ll fact[F], invfact[F];
int modinv(int k)
{
	return mod_exp(k, MOD-2, MOD);
}

void precompute()
{
	fact[0]=fact[1]=1;
	for(int i=2;i<N;i++)
	{
		fact[i]=fact[i-1]*i;
		fact[i]%=MOD;
	}
	invfact[N-1]=modinv(fact[N-1]);
	for(int i=N-2;i>=0;i--)
	{
		invfact[i]=invfact[i+1]*(i+1);
		invfact[i]%=MOD;
	}
}

int nCr(int x, int y)
{
	if(y>x)
		return 0;
	ll num=fact[x];
	num*=invfact[y];
	num%=MOD;
	num*=invfact[x-y];
	num%=MOD;
	return num;
}
