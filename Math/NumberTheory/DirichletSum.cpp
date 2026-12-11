bool nprime[MAXN];
void dirichlet_sum() {
    for (int i = 2; i <= n; i++) {
        if (!nprime[i]) {
            for (int j = i; j <= n; j += i) {
                nprime[j] = true;
                a[j] = (a[j] + a[j / i]) % mod;
            }
        }
    }
}