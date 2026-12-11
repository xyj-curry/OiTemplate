const ull mask = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())();
ull rng(ull x) {
    x ^= mask;
    x ^= (x << 13);
    x ^= (x >> 7);
    x ^= (x << 17);
    x ^= mask;
    return x;
}
int sz[MAXN];
vector<int> G[MAXN];
ull dfs(int u, int fa) {
    ull ret = 1;
    for (int v : G[u]) {
        if (v == fa) {
            continue;
        }
        ret += rng(dfs(v, u));
    }
    return ret;
}
ull dfs1(int u, int fa) {
    sz[u] = 1;
    int maxx = 0;
    ull ret = 0;
    for (int v : G[u]) {
        if (v == fa) {
            continue;
        }
        ret = max(ret, dfs1(v, u));
        sz[u] += sz[v];
        maxx = max(maxx, sz[v]);
    }
    maxx = max(maxx, n - sz[u]);
    if (maxx <= n / 2) {
        ret = max(ret, dfs(u, 0));
    }
    return ret;
}