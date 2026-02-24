// jab adjacent swapping tab toh inversion count ans duplicate rahe phir bhi

// yahan koi bhi 2 swap kar skte
// duplicates nhi hone chahiye
// nhi toh ye fail kar jaayega
// ek cycle mein woh elements jinko swap krna hoga
// iska mtlb cylce size x toh x-1 steps mtlb 1 step mein 1 no shi position pe or last number apne aap shi position pe
// isme agar 2 no x,x+1 hai toh 1 inversion achieve kar sakte hain sirf iss cylce se

int min_swaps(vi &v)
{
    int ans = 0;
    int n = sz(v);
    vii p(n);
    for (int i = 0; i < n; i++)
    {
        p[i].ff = v[i];
        p[i].ss = i;
    }

    sort(all(p));

    vi vis(n);

    for (int i = 0; i < n; i++)
    {
        if (vis[i] or p[i].ss == i)
            continue;

        int cycle = 0;
        int tem = i;
        while (!vis[tem])
        {
            vis[tem] = 1;
            tem = p[tem].ss;
            cycle++;
        }

        if (cycle > 1)
        {
            ans += (cycle - 1);
        }
    }

    return ans;
}