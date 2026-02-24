// 1d sparse bs data type function pass karo
// vl ya vi hi use krna ip mein
// min spa ka declaration
spa<ll> p(pf, [&](ll a, ll b)
          { return min(a, b); });
spa<ll> s(su, [&](ll a, ll b)
          { return min(a, b); });
// max spa ka declaration
spa<ll> sg(v, [&](ll a, ll b)
           { return max(a, b); });

template <typename T, class F = function<T(const T &, const T &)>>
class spa
{
public:
    int n;
    vector<vector<T>> mat;
    F func;

    spa(const vector<T> &a, const F &f) : func(f)
    {
        n = static_cast<int>(a.size());
        int max_log = 32 - __builtin_clz(n);
        mat.resize(max_log);
        mat[0] = a;
        for (int j = 1; j < max_log; j++)
        {
            mat[j].resize(n - (1 << j) + 1);
            for (int i = 0; i <= n - (1 << j); i++)
            {
                mat[j][i] = func(mat[j - 1][i], mat[j - 1][i + (1 << (j - 1))]);
            }
        }
    }

    T query(int from, int to) const
    {
        assert(0 <= from && from <= to && to <= n - 1);
        int lg = 32 - __builtin_clz(to - from + 1) - 1;
        return func(mat[lg][from], mat[lg][to - (1 << lg) + 1]);
    }
};

// 2D
// fun change karo aur min ya max aa jaayega
// 2D
// fun change karo aur min ya max aa jaayega
const int MM = 11;
const int NN = 1001;
int LOG[NN + 1];
int tab[MM + 1][MM + 1][NN + 1][NN + 1];

struct spa2d_min
{
    int n, m;
    vvi arr;
    spa2d_min(int n1, int m1, vvi &ar)
    {
        // cout << "dfz";
        n = n1;
        m = m1;
        arr = ar;
        // deb(arr);
        for (int i = 2; i <= NN; ++i)
            LOG[i] = LOG[i / 2] + 1;

        build();
    };
    int fun(int x, int y, int z = INF, int w = INF)
    {
        return min({x, y, z, w});
    };

    void build()
    {
        // for (int i = 0; i < MM + 1; ++i)
        //     for (int j = 0; j < MM + 1; ++j)
        //         for (int k = 0; k < NN + 1; ++k)
        //             for (int l = 0; l < NN + 1; ++l)
        //                 tab[i][j][k][l] = 0;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                tab[0][0][i][j] = arr[i][j];
            }
        }

        for (int x = 1; x <= MM; ++x)
        {
            for (int i = 0; i < n; ++i)
            {
                for (int j = 0; j < m; ++j)
                {
                    if (i + (1 << x) - 1 < n)
                    {
                        tab[x][0][i][j] = fun(
                            tab[x - 1][0][i][j],
                            tab[x - 1][0][i + (1 << (x - 1))][j]);
                    }
                }
            }
        }

        for (int y = 1; y <= MM; ++y)
        {
            for (int i = 0; i < n; ++i)
            {
                for (int j = 0; j < m; ++j)
                {
                    if (j + (1 << y) - 1 < m)
                    {
                        tab[0][y][i][j] = fun(
                            tab[0][y - 1][i][j],
                            tab[0][y - 1][i][j + (1 << (y - 1))]);
                    }
                }
            }
        }

        for (int x = 1; x <= MM; ++x)
        {
            for (int y = 1; y <= MM; ++y)
            {
                for (int i = 0; i < n; ++i)
                {
                    for (int j = 0; j < m; ++j)
                    {
                        if (i + (1 << x) - 1 < n && j + (1 << y) - 1 < m)
                        {
                            tab[x][y][i][j] = fun(
                                tab[x - 1][y - 1][i][j],
                                tab[x - 1][y - 1][i + (1 << (x - 1))][j],
                                tab[x - 1][y - 1][i][j + (1 << (y - 1))],
                                tab[x - 1][y - 1][i + (1 << (x - 1))][j + (1 << (y - 1))]);
                        }
                    }
                }
            }
        }
    };

    int query(int i, int j, int p, int q)
    {

        if (i > p || j > q)
            return 0;
        int x = LOG[p - i + 1];
        int y = LOG[q - j + 1];
        return fun(
            tab[x][y][i][j],
            tab[x][y][p - (1 << x) + 1][j],
            tab[x][y][i][q - (1 << y) + 1],
            tab[x][y][p - (1 << x) + 1][q - (1 << y) + 1]);
    };
};

// 2D
// fun change karo aur min ya max aa jaayega
// 2D
// fun change karo aur min ya max aa jaayega
const int MM = 11;
const int NN = 1001;
int LOG[NN + 1];
int tab[MM + 1][MM + 1][NN + 1][NN + 1];

struct spa2d_max
{
    int n, m;
    vvi arr;
    spa2d_max(int n1, int m1, vvi &ar)
    {
        // cout << "dfz";
        n = n1;
        m = m1;
        arr = ar;
        // deb(arr);
        for (int i = 2; i <= NN; ++i)
            LOG[i] = LOG[i / 2] + 1;

        build();
    };
    int fun(int x, int y, int z = -INF, int w = -INF)
    {
        return max({x, y, z, w});
    };

    void build()
    {
        // for (int i = 0; i < MM + 1; ++i)
        //     for (int j = 0; j < MM + 1; ++j)
        //         for (int k = 0; k < NN + 1; ++k)
        //             for (int l = 0; l < NN + 1; ++l)
        //                 tab[i][j][k][l] = 0;
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < m; ++j)
            {
                tab[0][0][i][j] = arr[i][j];
            }
        }

        for (int x = 1; x <= MM; ++x)
        {
            for (int i = 0; i < n; ++i)
            {
                for (int j = 0; j < m; ++j)
                {
                    if (i + (1 << x) - 1 < n)
                    {
                        tab[x][0][i][j] = fun(
                            tab[x - 1][0][i][j],
                            tab[x - 1][0][i + (1 << (x - 1))][j]);
                    }
                }
            }
        }

        for (int y = 1; y <= MM; ++y)
        {
            for (int i = 0; i < n; ++i)
            {
                for (int j = 0; j < m; ++j)
                {
                    if (j + (1 << y) - 1 < m)
                    {
                        tab[0][y][i][j] = fun(
                            tab[0][y - 1][i][j],
                            tab[0][y - 1][i][j + (1 << (y - 1))]);
                    }
                }
            }
        }

        for (int x = 1; x <= MM; ++x)
        {
            for (int y = 1; y <= MM; ++y)
            {
                for (int i = 0; i < n; ++i)
                {
                    for (int j = 0; j < m; ++j)
                    {
                        if (i + (1 << x) - 1 < n && j + (1 << y) - 1 < m)
                        {
                            tab[x][y][i][j] = fun(
                                tab[x - 1][y - 1][i][j],
                                tab[x - 1][y - 1][i + (1 << (x - 1))][j],
                                tab[x - 1][y - 1][i][j + (1 << (y - 1))],
                                tab[x - 1][y - 1][i + (1 << (x - 1))][j + (1 << (y - 1))]);
                        }
                    }
                }
            }
        }
    };

    int query(int i, int j, int p, int q)
    {

        if (i > p || j > q)
            return 0;
        int x = LOG[p - i + 1];
        int y = LOG[q - j + 1];
        return fun(
            tab[x][y][i][j],
            tab[x][y][p - (1 << x) + 1][j],
            tab[x][y][i][q - (1 << y) + 1],
            tab[x][y][p - (1 << x) + 1][q - (1 << y) + 1]);
    };
};
