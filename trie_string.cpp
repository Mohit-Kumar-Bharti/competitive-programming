
struct node
{
    int cnt;
    bool end;
    node *nxt[26];

    node()
    {
        cnt = 0;
        end = false;
        for (int i = 0; i < 26; i++)
            nxt[i] = NULL;
    }
};

class trie
{
public:
    node *root;
    trie()
    {

        root = new node();
    }

    void insert(string s)
    {
        node *tem = root;
        for (int i = 0; i < s.size(); i++)
        {
            if (tem->nxt[s[i] - 'a'] != NULL)
            {
                tem->nxt[s[i] - 'a']->cnt++;
                tem = tem->nxt[s[i] - 'a'];
            }
            else
            {
                tem->nxt[s[i] - 'a'] = new node();
                tem->nxt[s[i] - 'a']->cnt++;
                tem = tem->nxt[s[i] - 'a'];
            }
        }
        tem->end = true;
    }

    //returns the count of s,0 if s is not there

    int find(string s)
    {

        node *tem = root;
        for (int i = 0; i < s.size(); i++)
        {

            if (tem->nxt[s[i] - 'a'] == NULL)
                return 0;
            tem = tem->nxt[s[i] - 'a'];
        }
        return tem->end ? tem->cnt : 0;
    }

    int starting_with_prefix(string s)
    {

        node *tem = root;
        for (int i = 0; i < s.size(); i++)
        {

            if (tem->nxt[s[i] - 'a'] == NULL)
                return 0;
            tem = tem->nxt[s[i] - 'a'];
        }
        return tem->cnt;
    }
};