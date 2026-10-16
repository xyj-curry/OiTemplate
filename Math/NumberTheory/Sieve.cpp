bool nprime[MAXN];
vector<int> pri;
void init_prime(int n) {
    nprime[1] = true;
    for (int i = 2; i <= n; i++) {
        if (!nprime[i]) {
            pri.push_back(i);
        }
        for (int j : pri) {
            if ((ll)i * j > n) {
                break;
            }
            nprime[i * j] = true;
            if (i % j == 0) {
                break;
            }
        }
    }
}

// 区间筛
bool nprime_big[MAXN];
void range_sieve(ll l, ll r) {
    init_prime(sqrtl(r) + 1);
    for (int i : pri) {
        if (i > r) {
            break;
        }
        for (ll j = max((ll)i * 2, ((l + i - 1) / i) * i); j <= r; j += i) {
            nprime_big[j - l] = true;
        }
    }
}

// phi
bool nprime[MAXN];
int phi[MAXN];
vector<int> pri;
void init_prime(int n) {
    nprime[1] = true;
    phi[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!nprime[i]) {
            pri.push_back(i);
            phi[i] = i - 1;
        }
        for (int j : pri) {
            if ((ll)i * j > n) {
                break;
            }
            nprime[i * j] = true;
            if (i % j == 0) {
                phi[i * j] = phi[i] * j;
                break;
            }
            phi[i * j] = phi[i] * phi[j];
        }
    }
}
// mu
bool nprime[MAXN];
int mu[MAXN];
vector<int> pri;
void init_prime(int n) {
    nprime[1] = true;
    mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!nprime[i]) {
            mu[i] = -1;
            pri.push_back(i);
        }
        for (int j : pri) {
            if ((ll)i * j > n) {
                break;
            }
            nprime[i * j] = true;
            if (i % j == 0) {
                mu[i * j] = 0;
                break;
            }
            mu[i * j] = -mu[i];
        }
    }
}