

int rnk[100005], par[100005];
void make_set(int n)
{
    for (int i = 0; i < n; i++)
    {
        par[i]=i;
        rnk[i]=1;
    }
}
int find_set(int x)
{
    if(par[x]==x)
    return x;
    return par[x]=find_set(par[x]);
}
void union_set(int a,int b)
{
    int p1=find_set(a);
    int p2=find_set(b);

    if(p1==p2)
    return;

    if(rnk[p1]>rnk[p2])
    {
        par[p2]=p1;
        rnk[p1]+=rnk[p2];
    }
    else
    {
      par[p1]=p2;
      rnk[p2]+=rnk[p1];
    }
}
// don't forget to call meke_set for n
int main()
{
    int n;
    cin >> n;
    make_set(n);
    int m;
    cin >> m;
    vector<pair<long long,pair<int,int>>> kru(m);
    for(int i=0;i<m;i++)
    {
        long long wt;
        int src,des;
        cin >> src >> des;src--;des--;
        cin >> wt;
        kru[i]={wt,{src,des}};
    }
    sort(kru.begin(),kru.end());
    long long ans=0;
    // int ct=0;
    for(int i=0,ct=1;ct<=n-1 && i<m;i++)
    {
        long long w1=kru[i].first;
        int s1=kru[i].second.first;
        int d1=kru[i].second.second;
        if(find_set(d1)!=find_set(s1))
        {
            union_set(d1,s1);
            ans+=w1;
            ct++;
        }
        
    }
    cout << ans << endl;



}