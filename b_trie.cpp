// max xor, min xor sab hai
// agr jaroorat hua toh node array ka size change kar lena
// refresh() function se maano naya object hi ban gaya

struct node_b_trie
{
    int cnt = 0;
    int left = 0, right = 0;
};
node_b_trie node[100000 * 32];

class b_trie
{
public:
    int idx_cnt = 1;
    b_trie()
    {
        // deb(2);
        //  for(int i=0;i<N;i++)
        //   node[i].left=node[i].right=0;
    }
    void refresh()
    {
        for (int i = 0; i <= idx_cnt; i++)
        {
            node[i].left = node[i].right = 0;
        }
        idx_cnt = 1;
    }

    void insert(int n)
    {
        int curr = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (n & (1 << i))
            {
                if (node[curr].right)
                {
                    curr = node[curr].right;
                }
                else
                {
                    node[curr].right = idx_cnt;
                    curr = idx_cnt++;
                }
            }
            else
            {
                if (node[curr].left)
                {
                    curr = node[curr].left;
                }
                else
                {
                    node[curr].left = idx_cnt;
                    curr = idx_cnt++;
                }
            }
        }
    }

    int max_xor(int x)
    {

        int curr = 0;
        int ans = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (x & (1 << i))
            {
                if (node[curr].left)
                {
                    curr = node[curr].left;
                    ans |= (1 << i);
                }
                else
                {
                    curr = node[curr].right;
                }
            }
            else
            {
                if (node[curr].right)
                {
                    curr = node[curr].right;
                    ans |= (1 << i);
                }
                else
                {
                    curr = node[curr].left;
                }
            }
        }

        return ans;
    }

    int min_xor(int x)
    {
        int curr = 0;
        int ans = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (x & (1 << i))
            {
                if (node[curr].right)
                {
                    curr = node[curr].right;
                }
                else
                {
                    ans |= (1 << i);
                    curr = node[curr].left;
                }
            }
            else
            {
                if (node[curr].left)
                {
                    curr = node[curr].left;
                }
                else
                {
                    ans |= (1 << i);
                    curr = node[curr].right;
                }
            }
        }

        return ans;
    }
};

// b_trie upar wala format
// remove bhi hai

struct node_b_trie
{
    int cnt = 0;
    int left = 0, right = 0;
};
node_b_trie node[100000 * 32];

class b_trie
{
public:
    int idx_cnt = 1;
    b_trie()
    {
        // deb(2);
        //  for(int i=0;i<N;i++)
        //   node[i].left=node[i].right=0;
    }
    void refresh()
    {
        for (int i = 0; i <= idx_cnt; i++)
        {
            node[i].left = node[i].right = 0;
            node[i].cnt = node[i].cnt = 0;
        }
        idx_cnt = 1;
    }

    void insert(int n)
    {
        int curr = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (n & (1 << i))
            {
                if (node[curr].right)
                {
                    curr = node[curr].right;
                    node[curr].cnt++;
                }
                else
                {

                    node[curr].right = idx_cnt;
                    // node[curr].
                    curr = idx_cnt++;
                    node[curr].cnt++;
                }
            }
            else
            {
                if (node[curr].left)
                {
                    curr = node[curr].left;
                    node[curr].cnt++;
                }
                else
                {
                    node[curr].left = idx_cnt;
                    curr = idx_cnt++;
                    node[curr].cnt++;
                }
            }
        }
        // deb(idx_cnt);
    }

    void remove(int n)
    {
        int curr = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (n & (1 << i))
            {
                if (node[curr].right)
                {
                    curr = node[curr].right;
                    node[curr].cnt--;
                }
                else
                {

                    node[curr].right = idx_cnt;
                    // node[curr].
                    curr = idx_cnt++;
                    node[curr].cnt--;
                }
            }
            else
            {
                if (node[curr].left)
                {
                    curr = node[curr].left;
                    node[curr].cnt--;
                }
                else
                {
                    node[curr].left = idx_cnt;
                    curr = idx_cnt++;
                    node[curr].cnt--;
                }
            }
        }
        // deb(idx_cnt);
    }

    int max_xor(int x)
    {

        int curr = 0;
        int ans = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (x & (1 << i))
            {
                if (node[curr].left and node[node[curr].left].cnt)
                {
                    curr = node[curr].left;
                    ans |= (1 << i);
                }
                else
                {
                    curr = node[curr].right;
                }
            }
            else
            {
                if (node[curr].right and node[node[curr].right].cnt)
                {
                    curr = node[curr].right;
                    ans |= (1 << i);
                }
                else
                {
                    curr = node[curr].left;
                }
            }
        }

        return ans;
    }

    int min_xor(int x)
    {

        int curr = 0;
        int ans = 0;
        for (int i = 30; i >= 0; i--)
        {
            if (!(x & (1 << i)))
            {
                if (node[curr].left and node[node[curr].left].cnt)
                {
                    curr = node[curr].left;
                }
                else
                {
                    curr = node[curr].right;
                    ans |= (1 << i);
                }
            }
            else
            {
                if (node[curr].right and node[node[curr].right].cnt)
                {
                    curr = node[curr].right;
                }
                else
                {
                    curr = node[curr].left;
                    ans |= (1 << i);
                }
            }
        }

        return ans;
    }
};