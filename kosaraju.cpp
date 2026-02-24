// scc directed graph ke liye hota hai
// kosaraju hai g mein topo,rg mein dfs
// topo.pb() ke baad reverse hai topo ,isliye reverse krna mat bhulna
// compo mein har component baar baar aayega

vi adj[100003];
vi radj[100003];
vi vis(100003);
vi ans(100003);
vi compo;
vi topo;

void dfs1(int src)
{
    vis[src] = 1;
    for (auto val : adj[src])
    {
        if (!vis[val])
            dfs1(val);
    }

    topo.pb(src);
}

void dfs2(int src)
{
    vis[src] = 1;
    for (auto val : radj[src])
    {
        if (!vis[val])
            dfs2(val);
    }
    compo.pb(src);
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
        radj[v].pb(u);
    }
    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfs1(i);

    // deb(12);
    reverse(all(topo));
    deb(topo);
    fill_n(vis.begin(), n, 0);
    int compo_ct = 0;
    for (auto val : topo)
    {
        if (!vis[val])
        {
            dfs2(val);
            compo_ct++;
            for (auto com : compo)
                cout << com << " ";
            cout << endl;
            compo.clear();
        }
    }

    deb(compo_ct);
