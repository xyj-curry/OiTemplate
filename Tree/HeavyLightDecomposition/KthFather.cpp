int mylg2[MAXN];
void initmylg2(int n) {
    mylg2[0] = -1;
    for (int i = 1; i <= n; i++) {
        mylg2[i] = mylg2[i >> 1] + 1;
    }
}
vector<int> G[MAXN];
int dep[MAXN], mdep[MAXN], fa[MAXN][21];
int top[MAXN];
int lson[MAXN];
vector<int> up[MAXN], down[MAXN];
void dfs(int u) {
    mdep[u] = dep[u] = dep[fa[u][0]] + 1;
    for (int i = 1; i <= 20; i++) {
        fa[u][i] = fa[fa[u][i - 1]][i - 1];
    }
    lson[u] = -1;
    for (int v : G[u]) {
        if (v == fa[u][0]) {
            continue;
        }
        fa[v][0] = u;
        dfs(v);
        if (lson[u] == -1 || mdep[lson[u]] < mdep[v]) {
            mdep[u] = mdep[v];
            lson[u] = v;
        }
    }
}
void dfs1(int u) {
    up[u].clear();
    down[u].clear();
    if (u == top[u]) {
        for (int i = 0, tmp = u; i <= mdep[u] - dep[u]; i++) {
            up[u].push_back(tmp);
            tmp = fa[tmp][0];
        }
        for (int i = 0, tmp = u; i <= mdep[u] - dep[u]; i++) {
            down[u].push_back(tmp);
            tmp = lson[tmp];
        }
    }
    if (lson[u] != -1) {
        top[lson[u]] = top[u];
        dfs1(lson[u]);
    }
    for (int v : G[u]) {
        if (v == fa[u][0] || v == lson[u]) {
            continue;
        }
        top[v] = v;
        dfs1(v);
    }
}
int query(int u, int k) {
    if (k == 0) {
        return u;
    }
    u = fa[u][mylg2[k]];
    k -= (1 << mylg2[k]);
    k -= (dep[u] - dep[top[u]]);
    u = top[u];
    return k >= 0 ? up[u][k] : down[u][-k];
}
initmylg2(n);
fa[rt][0] = 0;
dfs(rt);
top[rt] = rt;
dfs1(rt);