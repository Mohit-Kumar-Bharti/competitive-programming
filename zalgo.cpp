
void zarr(string str,vector<int> &z)
{
    int n = str.length();
    int L, R, k;
 
   
    L = R = 0;
    for (int i = 1; i < n; ++i)
    {
        if (i > R)
        {
            L = R = i;
 
            while (R<n && str[R-L] == str[R])
                R++;
            z[i] = R-L;
            R--;
        }
        else
        {
           
            k = i-L;
 
            if (z[k] < R-i+1)
                z[i] = z[k];
 
          
            else
            {
                
                L = i;
                while (R<n && str[R-L] == str[R])
                    R++;
                z[i] = R-L;
                R--;
            }
        }
    }
}
//pass str+"$"+pat and z array
//if zarr has value patt.size() it is a patt
// z has total.length() that is s1 +1 +s2



void zarr(vector<ll> &v,vector<int> &z)
{
    int n = v.size();
    int L, R, k;
 
   
    L = R = 0;
    for (int i = 1; i < n; ++i)
    {
        if (i > R)
        {
            L = R = i;
 
            while (R<n && v[R-L] == v[R])
                R++;
            z[i] = R-L;
            R--;
        }
        else
        {
           
            k = i-L;
 
            if (z[k] < R-i+1)
                z[i] = z[k];
 
          
            else
            {
                
                L = i;
                while (R<n && v[R-L] == v[R])
                    R++;
                z[i] = R-L;
                R--;
            }
        }
    }
}
// pass vector to be searched + a big no + vector in which it is to be searched
// if zaray has value size vector1.size() it is there
// big no should be outside the domain like $ in string
// z has v1.size()+1+v2.size()
//v1 in total vector is vector to be searched
