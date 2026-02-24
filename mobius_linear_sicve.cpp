//prime mein sab prime n tak
//spf mein spf n tak
//O(N) ka solution
//loop phla n tk hai na ki i*i<=n tak
//agr n change kiya toh spf ka size bhi change karna, n+1 krna spf ka size

// lin_sieve() karo phir mob()
// mob[1] 1 hoga

const int n_mob_sieve = 1e7;
int spf[n_mob_sieve + 1];
int mob[n_mob_sieve + 1];
vi prime;

void lin_sieve()
{

    for (int i = 2; i <= n_mob_sieve; ++i)
    {
        if (spf[i] == 0)
        {
            spf[i] = i;
            prime.pb(i);
        }

        for (int j = 0; j < prime.size() && prime[j] <= spf[i] && i * prime[j] <= n_mob_sieve; ++j)

            spf[i * prime[j]] = prime[j];
    }
}

void mobius()
{

    mob[1] = 1;
    for (int i = 2; i <= n_mob_sieve; i++)
    {
        if (spf[i / spf[i]] == spf[i])
            mob[i] = 0;
        else
            mob[i] = (-1 * mob[i / spf[i]]);
    }
}

// example ki no of pairs taaki gcd(x,y)==1 , 1<=x,y<=n
//n^2 - no of pairs jisme both no is multiple of 2 - 3 wala same + 6 wala
// and so on inclusion exclusion jaisa

const int n_mob_sieve = 1e7;
int spf[n_mob_sieve + 1];
int mob[n_mob_sieve + 1];
vi prime;

void lin_sieve()
{

    for (int i = 2; i <= n_mob_sieve; ++i)
    {
        if (spf[i] == 0)
        {
            spf[i] = i;
            prime.pb(i);
        }

        for (int j = 0; j < prime.size() && prime[j] <= spf[i] && i * prime[j] <= n_mob_sieve; ++j)

            spf[i * prime[j]] = prime[j];
    }
}

void mobius()
{

    mob[1] = 1;
    for (int i = 2; i <= n_mob_sieve; i++)
    {
        if (spf[i / spf[i]] == spf[i])
            mob[i] = 0;
        else
            mob[i] = (-1 * mob[i / spf[i]]);
    }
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
    lin_sieve();
    mobius();

    int n;
    cin >> n;
    ll ans = 0;
    for (int i = 1; i <= n; i++)
    {
        ans += (mob[i] * 1ll * (n / i * n / i));
    }

    cout << ans << endl;

    // ans mein (1,1),(1,2),(2,1) aise pair counted hai
    //distinct ya ordered pair 1+(ans/2) hoga

    return 0;
}