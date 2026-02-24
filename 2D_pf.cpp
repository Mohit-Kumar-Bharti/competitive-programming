for (int i = 1; i <= n; i++)
{
    for (int j = 1; j <= m; j++)
    {
        pf[i][j] = pf[i - 1][j] + pf[i][j - 1] - pf[i - 1][j - 1] + v[i][j];
    }
}

auto query = [&](int a, int b, int c, int d)
{
    ll ans = pf[c][d];
    ans -= pf[a - 1][d];
    ans -= pf[c][b - 1];
    ans += pf[a - 1][b - 1];
    return ans;
};