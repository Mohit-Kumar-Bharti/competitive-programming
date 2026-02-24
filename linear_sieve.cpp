//prime mein sab prime n tak
//spf mein spf n tak
//O(N) ka solution
//loop phla n tk hai na ki i*i<=n tak
//agr n change kiya toh spf ka size bhi change karna, n+1 krna spf ka size
//agr spf[i] i hai toh woh number prime hai
//prime array mein bhi check kar skte ho par jyaada time lagega
const int n_sieve = 1e7;
int spf[n_sieve + 1];
vi prime;

void lin_sieve()
{

    for (int i = 2; i <= n_sieve; ++i)
    {
        if (spf[i] == 0)
        {
            spf[i] = i;
            prime.pb(i);
        }

        for (int j = 0; j < prime.size() && prime[j] <= spf[i] && i * prime[j] <= n_sieve; ++j)

            spf[i * prime[j]] = prime[j];
    }
}
