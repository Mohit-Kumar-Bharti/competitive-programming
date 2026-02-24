
// sab kuch 0 based
// isliye ans print krte time +1 krke karna
// // dfs call kr do bs
// agr 1 se jyaada test case toh adj clear ya vis ko 0 mark karna
// arti set hai taaki 1 node baar baar nahi jaaye
// bridege pii hai ek edge ek baar hi rahega
// root mtlb 0 ke liye jo ki dfs tree ka root hai uske liye child>1 ka condn
// baaki ke liye disc time lowest time wala condition
vi adj[100003];
vi vis(100003);
vi disc(100003);
vi low(100003);
int tme = 1;
vii bridge;
set<int> arti;

void dfs(int cur, int par)
{
    vis[cur] = 1;
    disc[cur] = low[cur] = tme++;
    int child = 0;

    for (auto val : adj[cur])
    {

        if (!vis[val])
        {

            dfs(val, cur);
            child++;
            low[cur] = min(low[cur], low[val]);

            if (low[val] > disc[cur])
            {
                bridge.pb({cur, val});
            }

            if (par != -1 && low[val] >= disc[cur])
            {
                arti.insert(cur);
            }
        }
        else if (val != par)
        {
            low[cur] = min(low[cur], disc[val]);
        }
    }

    if (par == -1 && child > 1)
    {
        arti.insert(cur);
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
    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    dfs(0, -1);

    return 0;
}