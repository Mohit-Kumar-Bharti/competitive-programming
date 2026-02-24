void construct_lps(string &p,int*lps)
{
    int p_len=p.size();
    lps[0]=0;
    int i=1,j=0;
    while(i<p_len)
    {
        if(p[i]==p[j])
        {
            lps[i]=lps[i-1]+1;
            i++;
            j++;
        }
        else
        {
            if(j!=0)
            j=lps[j-1];
            else
            {
                lps[i]=0;
                i++;
            }
        }
    }
}
int kmp(string &s,string &p)
{
    int p_len=p.size();
    int s_len=s.size();
    if(p_len > s_len)
    return -1;
    int lps[p_len]={0};
    construct_lps(p,lps);
    int i=0,j=0;
    while(i<s_len && j<p_len)
    {
        if(s[i]==p[j])
        {
            i++;
            j++;
        }
        else
        {
            if(j!=0)
            j=lps[j-1];
            else
            i++;
        }
    }
    if(j==p_len)
    return (i-p_len);//found
    else
    return -1;//not found
   
}
 //0 based indexing retuned if found
 //i is incremented even after the last match so i-p_len
