const int L = 1000003;
int log[L];
for (int i = 2; i <= 1000002; ++i)
    log[i] = log[i / 2] + 1;
