//main mein resize
//insert adj mein
//decom(0)
// ab level array hai ct ka
//ab ct ban gya,parent array aa gya aur level array bhi
//0 based indexing
//level 1 based
//par of root ct ka -1 hai

vector<set<int>> adj;
int sz[100001];
int level[100001];
int parent[100001];
int nodes = 0;

void dfs(int node, int par)
{
    nodes++;
    sz[node] = 1;
    for (auto c : adj[node])
    {
        if (c != par)
        {
            dfs(c, node);
            sz[node] += sz[c];
        }
    }
}

int cent(int node, int par)
{
    for (auto c : adj[node])
    {
        if (c != par)
        {
            if (sz[c] > (nodes) / 2)
                return cent(c, node);
        }
    }
    return node;
}
void decom(int node, int par = 0)
{
    nodes = 0;
    dfs(node, node);
    int new_cnt = cent(node, node);
    level[new_cnt] = level[par] + 1;
    for (auto c : adj[new_cnt])
    {
        adj[c].erase(new_cnt);
        decom(c, new_cnt);
    }
}
