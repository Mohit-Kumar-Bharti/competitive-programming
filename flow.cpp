
// simple dinics algo bs max flow ke liye
// v se u edge hai capacity ke liye
// constructor (n,src,sink)
// directed ke liye
// edge bs ip wala hi add karna kyunki
// backedge apne aap le lega
// totoal nodes=sink+1
// isse last node sink ban jaayega
// bhut baar set mein edge rakhna padega taaki
// ek hi edge src se bipartite ka part 1 mein na jaaye
// isliye set mein rkhke bhi kabhi kabhi karna padta hai

// min cut ka process
// agr min cut chahiye cses police chase jaisa toh
// src se dfs jo uss edge pe jaaye jiska flow
// size itna na ho
// adj normal hai usme bakcedge hai
// kyunki adj mein backedge hai
// usko alag se consider karna nhi hai
// ab bas har original edge v se u pe
// traverse karo jisme u visited hai v unvisited hai
// woh aa jaayega

// kiska kitna flow hai  uske liye
// node ke edge[idx].flow se v se u edge ka
struct FlowEdge
{
    int v, u;
    long long cap, flow = 0;
    FlowEdge(int v, int u, long long cap) : v(v), u(u), cap(cap) {}
};

struct Dinic
{
    const long long flow_inf = 1e18;
    vector<FlowEdge> edges;
    vector<vector<int>> adj;
    int n, m = 0;
    int s, t;
    vector<int> level, ptr;
    queue<int> q;

    Dinic(int n, int s, int t) : n(n), s(s), t(t)
    {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void add_edge(int v, int u, long long cap)
    {
        edges.emplace_back(v, u, cap);
        edges.emplace_back(u, v, 0);
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }

    bool bfs()
    {
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            for (int id : adj[v])
            {
                if (edges[id].cap - edges[id].flow < 1)
                    continue;
                if (level[edges[id].u] != -1)
                    continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] != -1;
    }

    long long dfs(int v, long long pushed)
    {
        if (pushed == 0)
            return 0;
        if (v == t)
            return pushed;
        for (int &cid = ptr[v]; cid < (int)adj[v].size(); cid++)
        {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u] || edges[id].cap - edges[id].flow < 1)
                continue;
            long long tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0)
                continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }

    long long max_flow()
    {
        long long f = 0;
        while (true)
        {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            q.push(s);
            if (!bfs())
                break;
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, flow_inf))
            {
                f += pushed;
            }
        }
        return f;
    }
};

// simple dinics algo bs max flow ke liye
// v se u edge hai capacity ke liye
// constructor (n,src,sink)
// undirected ya birectional ke liye ke liye
// edge bs ek baar hi add karna forward edge
//  back edge apne le lega

struct FlowEdge
{
    int v, u;
    long long cap, flow = 0;
    FlowEdge(int v, int u, long long cap) : v(v), u(u), cap(cap) {}
};

struct Dinic
{
    const long long flow_inf = 1e18;
    vector<FlowEdge> edges;
    vector<vector<int>> adj;
    int n, m = 0;
    int s, t;
    vector<int> level, ptr;
    queue<int> q;

    Dinic(int n, int s, int t) : n(n), s(s), t(t)
    {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void add_edge(int v, int u, long long cap)
    {
        edges.emplace_back(v, u, cap);
        edges.emplace_back(u, v, cap);
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
    }

    bool bfs()
    {
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            for (int id : adj[v])
            {
                if (edges[id].cap - edges[id].flow < 1)
                    continue;
                if (level[edges[id].u] != -1)
                    continue;
                level[edges[id].u] = level[v] + 1;
                q.push(edges[id].u);
            }
        }
        return level[t] != -1;
    }

    long long dfs(int v, long long pushed)
    {
        if (pushed == 0)
            return 0;
        if (v == t)
            return pushed;
        for (int &cid = ptr[v]; cid < (int)adj[v].size(); cid++)
        {
            int id = adj[v][cid];
            int u = edges[id].u;
            if (level[v] + 1 != level[u] || edges[id].cap - edges[id].flow < 1)
                continue;
            long long tr = dfs(u, min(pushed, edges[id].cap - edges[id].flow));
            if (tr == 0)
                continue;
            edges[id].flow += tr;
            edges[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }

    long long max_flow()
    {
        long long f = 0;
        while (true)
        {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            q.push(s);
            if (!bfs())
                break;
            fill(ptr.begin(), ptr.end(), 0);
            while (long long pushed = dfs(s, flow_inf))
            {
                f += pushed;
            }
        }
        return f;
    }
};

// min cost max flow (spfa)
// costFlowGraph bs n dena hai constructor mein
// min_cost_flow mein mcmf() mein src,sink pass karna

struct CostFlowGraph
{
    struct Edge
    {
        int v;
        int cap;
        int cst;
        Edge(int _v, int _cap, int _cst) : v(_v), cap(_cap), cst(_cst) {}
    };

    int V;
    vector<Edge> edges;
    vector<vector<int>> adj;

    CostFlowGraph(int _V) : V(_V) { adj.resize(V); }

    void add_edge(int u, int v, int cap, int cst)
    {
        adj[u].push_back(edges.size());
        edges.push_back(Edge(v, cap, cst));
        adj[v].push_back(edges.size());
        edges.push_back(Edge(u, 0, -cst));
    }
};

/*
   Minimum cost maximum flow: Successive Shortest Path implementation
   O(E*V + U*V^2), where U is the maximum flow
*/
struct min_cost_flow
{
    CostFlowGraph &g;
    vector<int> d, p;
    int s, t;

    min_cost_flow(CostFlowGraph &_g, int s, int t) : g(_g) s(s) t(t)
    {
        d.resize(g.V);
        p.resize(g.V);
    }

    void init_p(int s)
    {
        fill(d.begin(), d.end(), INF);
        d[s] = 0;
        queue<int> q({s});
        vector<bool> queued(g.V, 0);
        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            queued[v] = 0;
            for (int i : g.adj[v])
            {
                int w = g.edges[i].v;
                if (!g.edges[i].cap)
                    continue;
                if (d[w] > d[v] + g.edges[i].cst)
                {
                    d[w] = d[v] + g.edges[i].cst;
                    if (!queued[w])
                    {
                        q.push(w);
                        queued[w] = 1;
                    }
                }
            }
        }
        for (int v = 0; v < g.V; v++)
            p[v] = d[v];
    }

    pair<int, int> augment(int s, int t)
    {
        fill(d.begin(), d.end(), INF);
        d[s] = 0;
        vector<bool> done(g.V, 0);
        vector<int> prv(g.V, -1), flow(g.V);
        flow[s] = INF;
        while (1)
        {
            int v;
            int dist_v = INF;
            for (int w = 0; w < g.V; w++)
            {
                if (!done[w] && d[w] < dist_v)
                {
                    v = w;
                    dist_v = d[w];
                }
            }
            if (dist_v == INF)
                break;
            for (int i : g.adj[v])
            {
                int w = g.edges[i].v;
                int cap = g.edges[i].cap, cst = g.edges[i].cst;
                if (cap && d[w] > d[v] + cst + p[v] - p[w])
                {
                    d[w] = d[v] + cst + p[v] - p[w];
                    prv[w] = i;
                    flow[w] = min(flow[v], cap);
                }
            }
            done[v] = 1;
        }
        if (d[t] == INF)
            return make_pair(-1, 0);
        for (int v = 0; v < g.V; v++)
            p[v] += d[v];

        int flow_cost = 0;
        for (int v = t; v != s; v = g.edges[prv[v] ^ 1].v)
        {
            g.edges[prv[v]].cap -= flow[t];
            g.edges[prv[v] ^ 1].cap += flow[t];
            flow_cost += flow[t] * g.edges[prv[v]].cst;
        }
        return make_pair(flow[t], flow_cost);
    }

    // Returns a pair (max flow, min cost)
    pair<int, int> mcmf()
    {
        pair<int, int> ret(0, 0), aug;
        init_p(s);
        while ((aug = augment(s, t)).first != -1)
        {
            ret.first += aug.first;
            ret.second += aug.second;
        }
        return ret;
    }
};
