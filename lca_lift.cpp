// n lo ip
// resize karo
//  n variable naya main mein mt bnana
//  pre_com call krna adj ke ip ke baad
// par original bhi par[u][0] main u ke just above wala node
// anc bhi check kr skte O(1) mein ,kahin use aa jaaye
// anc tin,tout se bhi check kr skte kahin dusre q mein

// euler tour mein hamesa hi ++timer kro nhi toh overlap ho jaata hai
// shuru mein ++timer baad mein koi nahi
int n, l;
vvi adj;

int timer;
vi tin, tout;
vvi par;

void dfs(int v, int p)
{
    tin[v] = ++timer;
    par[v][0] = p;
    for (int i = 1; i <= l; ++i)
        par[v][i] = par[par[v][i - 1]][i - 1];

    for (int u : adj[v])
    {
        if (u != p)
            dfs(u, v);
    }

    tout[v] = ++timer;
}

bool is_anc(int u, int v)
{
    return tin[u] <= tin[v] && tout[u] >= tout[v];
}

int lca(int u, int v)
{
    if (is_anc(u, v))
        return u;
    if (is_anc(v, u))
        return v;
    for (int i = l; i >= 0; --i)
    {
        if (!is_anc(par[u][i], v))
            u = par[u][i];
    }
    return par[u][0];
}

void pre_com(int root)
{
    tin.resize(n);
    tout.resize(n);
    timer = 0;
    l = ceil(log2(n));
    par.assign(n, vector<int>(l + 1));
    dfs(root, root);
}