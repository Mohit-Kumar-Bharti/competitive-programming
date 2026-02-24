
randomn number ke liye rand() nhi

    // 1.method 1 isme 32 bit dega rng() call kr do bas
    // isme -ve number bhi dega

    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

int t = rng();

// unsigned int hi chahiye toh ye hai

mt19937 rng((unsigned int)chrono::steady_clock::now().time_since_epoch().count());

int t = rng();

// 64 bit ke liye

mt1993764_t rng(chrono::steady_clock::now().time_since_epoch().count());

ll t = rng();

// bs unsigned mein bhi kar do mt1993764_t kar do

// shuffle ke liye bhi random_shuffle() nhi use karna hai
// shuffle(v.begin(),v.end(),rng);

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

vi v = {2, 3, 343, 354, 1234, 2};

shuffle(all(v), rng);

for (auto val : v)
    cout << val << " ";
