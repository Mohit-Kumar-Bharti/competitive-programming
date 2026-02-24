// flag  0 mtlb intersection phi ho chuka hai

// har baar auto new = inter(a,b,c,d) ; cur1 = new.ff,cur2 = val.ss;

int flag = 1;
ll cur1 = -INF, cur2 = INF;
auto inter = [&](ll cur1, ll cur2, ll to, ll till) -> pii
{
    if (cur1 >= to and cur1 <= till and cur2 >= to and cur2 <= till)
        return {cur1, cur2};

    if (to >= cur1 and to <= cur2 and till >= cur1 and till <= cur2)
        return {to, till};

    if (cur2 < to)
    {
        flag = 0;
        return {1, 1};
    }

    if (till < cur1)
    {
        flag = 0;
        return {1, 1};
    }

    return {max(cur1, to), min(cur2, till)};
};
