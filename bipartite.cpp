
//bipar call krna har component ke liye
//1 se jyaada test case mein ans,vis ko 0 mark kar dena
//ans[src] 0 se 2 coloring type kar raha
//har disconnected component ke liye loop chala rha main mein
vi adj[100003];
vi vis(100003);
vi ans(100003);

int bipar(int src)
{
    int flag = 1;
    queue<int> q;
    q.push(src);
    vis[src] = 1;
    while (!q.empty())
    {
        int v = q.front();
        q.pop();
        for (auto val : adj[v])
        {
            if (!vis[val])
            {
                vis[val] = 1;
                ans[val] = ans[v] ^ 1;
                q.push(val);
            }
            else
            {
                if (ans[val] == ans[v])
                {
                    flag = 0;
                    break;
                }
            }
        }

        if (!flag)
            break;
    }

    return flag;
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
    int flag = 1;

    for (int i = 0; i < n; i++)
    {
        int tem = bipar(0);
        if (!tem)
        {
            flag = 0;
            break;
        }
    }

    deb(flag);

    return 0;
}