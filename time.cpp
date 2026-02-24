
//method 1 hai,ms mein answer dega

auto begin = chrono::high_resolution_clock::now();

//code run karo jo karna hai

auto end = chrono::high_resolution_clock::now();
auto duration = chrono::duration_cast<chrono::milliseconds>(end - begin);

cerr << "TIME:" << duration.count() << "\n";

// method 2 hai

clock_t b = clock();

//    kaam karo

clock_t c = clock();

deb(1, (c - b) / CLOCKS_PER_SEC);

// itna time second chalao
clock_t cl = clock();

while (1)
{

    //   kaam karo jo bhi hai
    clock_t ct = clock();
    //   ye 1 sec ka hai ,jitna karna hai utna kar lo
    if ((((double)ct - double(cl)) / CLOCKS_PER_SEC) > 0.98)
        break;
}

//   time ho gya jo finally print karna hai kar do
cout << "sa";