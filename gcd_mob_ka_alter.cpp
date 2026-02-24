// mobius ka alternative
// dp[x] = kitne pairs (1 <=i < j <= n) st gcd(i,j) == x
// mtlb distinct i,j jiska gcd x ho
// i,j 0 nhi hai isme
// bs gcd_pair call kar do
// n_cnt_gcd set kar do highest tak

int n_cnt_gcd = 200002;
void gcd_pair()
{
    vector<ll> cnt_gcd(n + 1);
    int n = n_cnt_gcd;
    for (ll i = n; i >= 1; i--)
    {
        ll tem = (n / i);
        cnt_gcd[i] = (tem) * ((tem)-1) / 2;
        for (ll j = 2 * i; j <= n; j += i)
        {
            cnt_gcd[i] -= cnt_gcd[j];
        }
    }
}