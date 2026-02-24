
int rnk[100005], par[100005];
void make_set(int n)
{
    for (int i = 0; i < n; i++)
    {
        par[i] = i;
        rnk[i] = 1;
    }
}
int find_set(int x)
{
    if (par[x] == x)
        return x;
    return par[x] = find_set(par[x]);
}
void union_set(int a, int b)
{
    int p1 = find_set(a);
    int p2 = find_set(b);

    if (p1 == p2)
        return;

    if (rnk[p1] > rnk[p2])
    {
        par[p2] = p1;
        rnk[p1] += rnk[p2];
    }
    else
    {
        par[p1] = p2;
        rnk[p2] += rnk[p1];
    }
}
// don't forget to call make_set for n