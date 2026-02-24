// all are 0-based

// int wala seg min
class seg_min
{
public:
    int nn;
    vector<int> v;
    vector<int> seg;
    seg_min(int n, vector<int> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<int> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    int build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    int query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, int new_value)
    {
        __update_seg(pos, new_value, 0, nn - 1, 0);
        v[pos] = new_value;
    };
    int __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        int le = __build_seg(ss, mid, 2 * si + 1);
        int ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = min(le, ri);
    };

    int __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return INT_MAX;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        int le = __query_seg(l, r, ss, mid, 2 * si + 1);
        int ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return min(le, ri);
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int pos, int new_val, int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                __update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                __update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = min(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    };
};

// long long wala seg min
class seg_min
{
public:
    int nn;
    vector<ll> v;
    vector<ll> seg;
    seg_min(int n, vector<ll> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<ll> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    ll build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    ll query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, ll new_value)
    {
        __update_seg(pos, new_value, 0, nn - 1, 0);
        v[pos] = new_value;
    };
    ll __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        ll le = __build_seg(ss, mid, 2 * si + 1);
        ll ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = min(le, ri);
    };

    ll __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return INFF;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        ll le = __query_seg(l, r, ss, mid, 2 * si + 1);
        ll ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return min(le, ri);
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int pos, ll new_val, int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                __update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                __update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = min(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    };
};

// int wala seg max

class seg_max
{
public:
    int nn;
    vector<int> v;
    vector<int> seg;
    seg_max(int n, vector<int> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<int> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    int build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    int query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, int new_value)
    {
        __update_seg(pos, new_value, 0, nn - 1, 0);
        v[pos] = new_value;
    };
    int __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        int le = __build_seg(ss, mid, 2 * si + 1);
        int ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = max(le, ri);
    };

    int __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return INT_MIN;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        int le = __query_seg(l, r, ss, mid, 2 * si + 1);
        int ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return max(le, ri);
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int pos, int new_val, int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                __update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                __update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = max(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    };
};

// long long wala seg max

class seg_max
{
public:
    int nn;
    vector<ll> v;
    vector<ll> seg;
    seg_max(int n, vector<ll> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<ll> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    ll build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    ll query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, ll new_value)
    {
        __update_seg(pos, new_value, 0, nn - 1, 0);
        v[pos] = new_value;
    };
    ll __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        ll le = __build_seg(ss, mid, 2 * si + 1);
        ll ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = max(le, ri);
    };

    ll __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return -INFF;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        ll le = __query_seg(l, r, ss, mid, 2 * si + 1);
        ll ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return max(le, ri);
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int pos, ll new_val, int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = new_val;
        }
        else
        {
            int tm = (ss + se) / 2;
            if (pos <= tm)
                __update_seg(pos, new_val, ss, tm, 2 * si + 1);
            else
                __update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
            seg[si] = max(seg[si * 2 + 1], seg[si * 2 + 2]);
        }
    };
};

class seg_sum
{
public:
    int nn;
    vector<ll> v;
    vector<ll> seg;
    seg_sum(int n, vector<ll> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<ll> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.clear();
        v = vec;
        build();
    };

    ll build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    ll query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, ll new_value)
    {
        __update_seg(pos, new_value - v[pos], 0, nn - 1, 0);
        v[pos] = new_value;
        // update bhi kr diya , new_value bhejna
        // original main wala array update kr lena

        // agr diff bhejna hai toh upar wale ko comment neeche on
        // __update_seg(pos,diff , 0, nn - 1, 0);
        // v[pos]+=diff;
    };
    ll __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        ll le = __build_seg(ss, mid, 2 * si + 1);
        ll ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = le + ri;
    };

    ll __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return 0;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        ll le = __query_seg(l, r, ss, mid, 2 * si + 1);
        ll ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return le + ri;
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int i, ll diff, int ss, int se, int si)
    {
        if (i < ss || i > se)
            return;

        seg[si] += (diff);
        if (se > ss)
        {

            int mid = (ss + se) / 2;
            __update_seg(i, diff, ss, mid, 2 * si + 1);
            __update_seg(i, diff, mid + 1, se, 2 * si + 2);
        }

        // return le+ri;
    };
};

class seg_xor
{
public:
    int nn;
    vector<ll> v;
    vector<ll> seg;
    seg_xor(int n, vector<int> vec)
    {
        nn = n;
        seg.resize(4 * nn);
        v = vec;
        build();
    };
    void refresh(int n, vector<int> vec)
    {
        nn = n;
        seg.clear();
        seg.resize(4 * nn);
        v.vlear();
        v = vec;
        build();
    };

    int build()
    {
        return __build_seg(0, nn - 1, 0);
    };
    int query(int l, int r)
    {
        return __query_seg(l, r, 0, nn - 1, 0);
    };
    void update(int pos, ll new_value)
    {
        __update_seg(pos, new_value ^ v[pos], 0, nn - 1, 0);
        v[pos] = new_value;
        // update bhi kr diya , new_value bhejna
        // original main wala array update kr lena

        // agr diff bhejna hai toh upar wale ko comment neeche on
        // __update_seg(pos,diff , 0, nn - 1, 0);
        // v[pos]^=diff;
    };
    int __build_seg(int ss, int se, int si)
    {
        if (ss == se)
        {
            seg[si] = v[ss];
            return seg[si];
        }
        int mid = (ss + se) / 2;

        int le = __build_seg(ss, mid, 2 * si + 1);
        int ri = __build_seg(mid + 1, se, 2 * si + 2);

        return seg[si] = le ^ ri;
    };

    int __query_seg(int l, int r, int ss, int se, int si)
    {
        if (se < l || ss > r)
        {

            return 0;
        }
        if (l <= ss && r >= se)
            return seg[si];
        int mid = (ss + se) / 2;
        int le = __query_seg(l, r, ss, mid, 2 * si + 1);
        int ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

        return le ^ ri;
    };
    // update mein value hai diffe nhi min query mein
    // phir bhi vector v bhi update kr hi lo
    void __update_seg(int i, ll diff, int ss, int se, int si)
    {
        if (i < ss || i > se)
            return;

        seg[si] ^= (diff);
        if (se > ss)
        {

            int mid = (ss + se) / 2;
            __update_seg(i, diff, ss, mid, 2 * si + 1);
            __update_seg(i, diff, mid + 1, se, 2 * si + 2);
        }

        // return le+ri;
    };
};

// lazy update sum mein
ll seg[4 * N], lazy[4 * N];
ll a[N];

void build(int idx, int l, int h)
{
    if (l == h)
    {
        seg[idx] = a[l];
        return;
    }

    int mid = (l + h) >> 1;
    build(2 * idx + 1, l, mid);
    build(2 * idx + 2, mid + 1, h);

    seg[idx] = (seg[2 * idx + 1] + seg[2 * idx + 2]);
}

void update(int idx, int l, int h, int l1, int h1, ll val)
{

    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx] * (h - l + 1);
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return;
    }

    if (l >= l1 and h <= h1)
    {

        seg[idx] += val * (h - l + 1);
        if (l != h)
        {

            lazy[2 * idx + 1] += val;
            lazy[2 * idx + 2] += val;
        }
        return;
    }

    int mid = (l + h) >> 1;
    update(2 * idx + 1, l, mid, l1, h1, val);
    update(2 * idx + 2, mid + 1, h, l1, h1, val);

    seg[idx] = (seg[2 * idx + 1] + seg[2 * idx + 2]);
}

ll query(int idx, int l, int r, int l1, int r1)
{
    int h = r, h1 = r1;
    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx] * (h - l + 1);
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return 0;
    }

    if (l >= l1 and h <= h1)
    {
        return seg[idx];
    }

    int mid = (l + h) >> 1;
    return (query(2 * idx + 1, l, mid, l1, r1) + query(2 * idx + 2, mid + 1, h, l1, r1));
}

// lazy update hai bs seg min ka
// long long dekhna apna alag se
// N bhi

ll seg[4 * N], lazy[4 * N];
ll a[N];

void build(int idx, int l, int h)
{
    if (l == h)
    {
        seg[idx] = a[l];
        return;
    }

    int mid = (l + h) >> 1;
    build(2 * idx + 1, l, mid);
    build(2 * idx + 2, mid + 1, h);

    seg[idx] = min(seg[2 * idx + 1], seg[2 * idx + 2]);
}

void update(int idx, int l, int h, int l1, int h1, int val)
{

    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx];
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return;
    }

    if (l >= l1 and h <= h1)
    {

        seg[idx] += val;
        if (l != h)
        {

            lazy[2 * idx + 1] += val;
            lazy[2 * idx + 2] += val;
        }
        return;
    }

    int mid = (l + h) >> 1;
    update(2 * idx + 1, l, mid, l1, h1, val);
    update(2 * idx + 2, mid + 1, h, l1, h1, val);

    seg[idx] = min(seg[2 * idx + 1], seg[2 * idx + 2]);
}

ll query(int idx, int l, int r, int l1, int r1)
{
    int h = r, h1 = r1;
    if (lazy[idx] != 0)
    {
        seg[idx] += lazy[idx];
        if (l != h)
        {
            lazy[2 * idx + 1] += lazy[idx];
            lazy[2 * idx + 2] += lazy[idx];
        }

        lazy[idx] = 0;
    }

    if (l1 > h or h1 < l)
    {
        return INF;
    }

    if (l >= l1 and h <= h1)
    {
        return seg[idx];
    }

    int mid = (l + h) >> 1;
    return min(query(2 * idx + 1, l, mid, l1, r1), query(2 * idx + 2, mid + 1, h, l1, r1));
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
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
        cin >> a[i];

    build(0, 0, n - 1);

    int q;
    cin >> q;
    while (q--)
    {
        int a, b, c = 0;
        cin >> a >> b;
        string s;
        // cin >> s;
        // cin >> s;
        getline(cin, s);
        if (s.size() == 0)
        {
            ll ans = INF;
            if (a <= b)
            {

                ans = query(0, 0, n - 1, a, b);
            }
            else
            {
                ans = query(0, 0, n - 1, a, n - 1);
                ans = min(ans, query(0, 0, n - 1, 0, b));
            }
            cout << ans << endl;
        }
        else
        {
            // s.pop_front();
            reverse(all(s));
            s.pop_back();
            reverse(all(s));
            int c = stoi(s);
            deb(a, b, c);
            if (a <= b)
            {

                update(0, 0, n - 1, a, b, c);
            }
            else
            {

                update(0, 0, n - 1, a, n - 1, c);
                update(0, 0, n - 1, 0, b, c);
            }

            // deb(query(0,0,n-1,1,n-1));
        }
    }

    // lazy mein bhi arithmetic progression update
    ll seg[4 * N], lazy[4 * N];
    ll lazy2[4 * N];
    ll a[N];

    void build(int idx, int l, int h)
    {
        if (l == h)
        {
            seg[idx] = a[l];
            return;
        }

        int mid = (l + h) >> 1;
        build(2 * idx + 1, l, mid);
        build(2 * idx + 2, mid + 1, h);

        seg[idx] = min(seg[2 * idx + 1], seg[2 * idx + 2]);
    }

    void update(int idx, int l, int h, int l1, int h1, ll val)
    {

        if (lazy[idx] != 0)
        {

            // deb(idx,lazy2[idx],lazy[2*idx+1],2*idx+1,l,h);
            ll len = h - l + 1;
            seg[idx] += lazy[idx] * len + lazy2[idx] * (len * (len - 1)) / 2;
            seg[idx] = min(seg[idx], ccc);
            if (l != h)
            {
                int mid = (h + l) >> 1;
                lazy[2 * idx + 1] += lazy[idx];
                ll &ttt = lazy[2 * idx + 1];
                ttt = min(ttt, ccc);
                lazy2[2 * idx + 1] += lazy2[idx];
                lazy2[2 * idx + 1] = min(lazy2[2 * idx + 1], ccc);
                lazy[2 * idx + 2] += lazy[idx] + lazy2[idx] * (mid - l + 1);
                lazy[2 * idx + 2] = min(lazy[2 * idx + 2], ccc);
                lazy2[2 * idx + 2] += lazy2[idx];
                lazy2[2 * idx + 2] = min(lazy2[2 * idx + 2], ccc);
            }

            lazy[idx] = 0;
            lazy2[idx] = 0;
        }

        if (l1 > h or h1 < l)
        {
            return;
        }

        if (l >= l1 and h <= h1)
        {
            ll len = h - l + 1;
            int mid = (l + h) >> 1;
            // deb(l,h,val);
            ll tem = (l - l1 + 1) * (val);
            // deb(l,h,val,l1);

            seg[idx] += len * tem + val * (len * (len - 1)) / 2;
            seg[idx] = min(seg[idx], ccc);
            // deb(l,h,idx,seg[idx],val,len);
            // deb(l,h,idx,seg[idx],val,len);
            if (l != h)
            {

                lazy[2 * idx + 1] += val * 1ll * (l - l1 + 1);
                lazy[2 * idx + 1] = min(lazy[2 * idx + 1], ccc);
                lazy2[2 * idx + 1] += val;
                lazy2[2 * idx + 1] = min(lazy2[2 * idx + 1], ccc);

                lazy[2 * idx + 2] += val + 1ll * val * (mid - l1 + 1);
                lazy[2 * idx + 2] = min(lazy[2 * idx + 2], ccc);
                lazy2[2 * idx + 2] += val;
                lazy2[2 * idx + 2] = min(lazy2[2 * idx + 2], ccc);
                // deb(l,h,l1,val,lazy[idx],idx,lazy[2*idx+1]);
            }
            return;
        }

        int mid = (l + h) >> 1;
        update(2 * idx + 1, l, mid, l1, h1, val);

        update(2 * idx + 2, mid + 1, h, l1, h1, val);

        seg[idx] = (seg[2 * idx + 1] + seg[2 * idx + 2]);

        seg[idx] = min(seg[idx], ccc);
    }

    ll query(int idx, int l, int r, int l1, int r1)
    {
        int h = r, h1 = r1;

        if (lazy[idx] != 0)
        {

            // deb(idx,lazy2[idx],lazy[idx],l,h);
            ll len = h - l + 1;
            seg[idx] += lazy[idx] * len + lazy2[idx] * (len * (len - 1)) / 2;
            // seg[idx]+=lazy[idx]*(len*(len+1))/2;
            // deb(l,r,idx,seg[idx],lazy[idx]);
            seg[idx] = min(seg[idx], ccc);
            if (l != h)
            {
                int mid = (h + l) >> 1;
                lazy[2 * idx + 1] += lazy[idx];
                lazy2[2 * idx + 1] += lazy2[idx];
                lazy[2 * idx + 2] += lazy[idx] + lazy2[idx] * (mid - l + 1);
                lazy2[2 * idx + 2] += lazy2[idx];
                lazy[2 * idx + 2] = min(lazy[2 * idx + 2], ccc);
                lazy2[2 * idx + 1] = min(lazy2[2 * idx + 1], ccc);
                lazy[2 * idx + 1] = min(lazy[2 * idx + 1], ccc);
                lazy2[2 * idx + 2] = min(lazy2[2 * idx + 2], ccc);
            }

            lazy[idx] = 0;
            lazy2[idx] = 0;
        }

        if (l1 > h or h1 < l)
        {
            return 0;
        }

        if (l >= l1 and h <= h1)
        {
            return seg[idx];
        }

        int mid = (l + h) >> 1;

        ll tem = (query(2 * idx + 1, l, mid, l1, r1) + query(2 * idx + 2, mid + 1, h, l1, r1));
        return min(tem, ccc);
        // seg[idx]=min(seg[idx],ccc);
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

        // int n=1000;
        // int k=109;
        // vl v(n);
        // vii vv;
        // // update(0,0,n-1,1,4,2);
        // // deb(lazy[9]);
        // // for(int i=0;i<13;i++){deb(seg[i],i);}
        // cout << query(0,0,n-1,2,2) << endl;

        // // cout << query(0,0,n-1,3,3) << endl;
        // // cout << query(0,0,n-1,4,4) << endl;
        // for(int i=0;i<100;i++){
        //  int tem=rand()%800;
        //  int upd=rand()%23;
        //  update(0,0,n-1,tem,tem+k-1,upd);
        //  for(int i=tem;i<tem+k;i++)
        //    v[i]+=upd*(i-tem+1);
        //  vv.pb({tem,upd});
        // }

        // deb(vv);
        // for(int i=0;i<n;i++){
        //  ll tem=query(0,0,n-1,i,i);
        //  if(tem!=v[i]){
        //   cout << "yes" << endl;
        //  deb(i,tem,v[i]);
        //  }

        // }

        // cout << "NO" << endl;

        int n, k;
        cin >> n >> k;
        vl b(n);
        for (auto &val : b)
            cin >> val;
        // deb(1);
        ll ans = 0;
        for (int i = n - 1; i >= k; i--)
        {
            ll tem = query(0, 0, n - 1, i, i);
            ll diff = b[i] - tem;
            if (diff <= 0)
                continue;
            ll cnt = (diff + k - 1) / k;
            ans += cnt;
            update(0, 0, n - 1, i - k + 1, i, cnt);
        }

        ll req = 0;
        for (int i = 0; i < k; i++)
        {
            ll tem = query(0, 0, n - 1, i, i);
            ll diff = b[i] - tem;
            if (diff <= 0)
                continue;
            // deb(diff);
            req = max(req, (diff + i) / (i + 1));
        }

        cout << ans + req << endl;

        return 0;
    }














    // https://leetcode.com/problems/maximum-sum-of-subsequence-with-non-adjacent-elements/
    // jahan adjacent nahi le sakte 


    struct Node {
	ll b = 0;
	ll l = 0;
	ll r = 0;
	ll n = 0;

	int print() {
		deb(b, l, r, n);
		return 0;
	}
};

void merge(Node &cur_node, Node& le, Node& ri) {

	cur_node.b = max({
		le.n + ri.n,
		le.b + ri.r,
		le.b + ri.n,
		le.r + ri.n,
		le.r + ri.r,
		le.l + ri.b,
		le.l + ri.r,
		le.l + ri.l,
		le.l + ri.n
	});

	cur_node.l = max({
		le.l + ri.l,
		le.l + ri.n,
		le.b + ri.n

	});

	cur_node.r = max({

		le.r + ri.r,
		le.n + ri.r,
		le.n + ri.b
	});


	cur_node.n = max({

		le.n + ri.n,
		le.r + ri.n,
		le.n + ri.l


	});



	ll M = 1e9 + 7;
	cur_node.b = max(0ll, cur_node.b) % M;
	cur_node.l = max(0ll, cur_node.l) % M;
	cur_node.r = max(0ll, cur_node.r) % M;
	cur_node.n = max(0ll, cur_node.n) % M;

}

// long long wala seg min
class seg_custom
{
public:
	int nn;
	vector<ll> v;
	vector<Node> seg;
	seg_custom(int n, vector<ll> vec)
	{
		nn = n;
		seg.resize(4 * nn);
		v = vec;
		build();
	};
	void refresh(int n, vector<ll> vec)
	{
		nn = n;
		seg.clear();
		seg.resize(4 * nn);
		v.clear();
		v = vec;
		build();
	};


	Node build()
	{
		return __build_seg(0, nn - 1, 0);
	};
	Node query(int l, int r)
	{
		return __query_seg(l, r, 0, nn - 1, 0);
	};
	void update(int pos, ll new_value)
	{
		__update_seg(pos, new_value, 0, nn - 1, 0);
		v[pos] = new_value;
	};
	Node __build_seg(int ss, int se, int si)
	{
		if (ss == se)
		{
			auto &cur_node = seg[si] ;
			cur_node.b = v[ss]  > 0 ? v[ss] : 0;
			cur_node.l = cur_node.r = 0;
			cur_node.n = 0;
			deb(si, seg[si].print());

			return seg[si];
		}
		int mid = (ss + se) / 2;

		Node le = __build_seg(ss, mid, 2 * si + 1);
		Node ri = __build_seg(mid + 1, se, 2 * si + 2);


		auto &cur_node = seg[si];
		merge(cur_node, le, ri);


		deb(si, cur_node.print());
		return cur_node;

	};

	Node __query_seg(int l, int r, int ss, int se, int si)
	{
		if (se < l || ss > r)
		{

			Node dummy;
			return dummy;
		}
		if (l <= ss && r >= se)
			return seg[si];
		int mid = (ss + se) / 2;
		Node le = __query_seg(l, r, ss, mid, 2 * si + 1);
		Node ri = __query_seg(l, r, mid + 1, se, 2 * si + 2);

		Node cur_node;
		merge(cur_node, le, ri);


		return cur_node;
	};
	// update mein value hai diffe nhi min query mein
	// phir bhi vector v bhi update kr hi lo
	void __update_seg(int pos, ll new_val, int ss, int se, int si)
	{
		if (ss == se)
		{
			auto &cur_node = seg[si] ;
			v[ss] = new_val;
			cur_node.b = v[ss] > 0 ? v[ss] : 0;
			cur_node.l = cur_node.r = 0;
			cur_node.n = 0;

		}
		else
		{
			int tm = (ss + se) / 2;
			if (pos <= tm)
				__update_seg(pos, new_val, ss, tm, 2 * si + 1);
			else
				__update_seg(pos, new_val, tm + 1, se, 2 * si + 2);
			auto le = seg[si * 2 + 1], ri = seg[si * 2 + 2];
			auto &cur_node = seg[si];
			merge(cur_node, le, ri);


		}
	};
};