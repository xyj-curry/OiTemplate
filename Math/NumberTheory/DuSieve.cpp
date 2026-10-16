const int MAXM = 5e6 + 5;
ll phi[MAXM], mu[MAXM];
unordered_map<ll, ll> mpphi, mpmu;
bool nprime[MAXM];
vector<int> pri;
void init(int n) {
    phi[1] = mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!nprime[i]) {
            phi[i] = i - 1;
            mu[i] = -1;
            pri.push_back(i);
        }
        for (int j : pri) {
            if ((ll)i * j > n) {
                break;
            }
            nprime[i * j] = true;
            if (i % j == 0) {
                phi[i * j] = phi[i] * j;
                mu[i * j] = 0;
                break;
            }
            phi[i * j] = phi[i] * phi[j];
            mu[i * j] = -mu[i];
        }
    }
    for (int i = 2; i <= n; i++) {
        phi[i] += phi[i - 1];
        mu[i] += mu[i - 1];
    }
}
ll phisum(ll n) {
    if (n < MAXM) {
        return phi[n];
    }
    if (mpphi.count(n) != 0) {
        return mpphi[n];
    }
    ll ret = n * (n + 1) / 2;
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ret -= ((r - l + 1) * phisum(n / l));
    }
    return mpphi[n] = ret;
}
ll musum(ll n) {
    if (n < MAXM) {
        return mu[n];
    }
    if (mpmu.count(n) != 0) {
        return mpmu[n];
    }
    ll ret = 1;
    for (ll l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ret -= ((r - l + 1) * musum(n / l));
    }
    return mpmu[n] = ret;
}