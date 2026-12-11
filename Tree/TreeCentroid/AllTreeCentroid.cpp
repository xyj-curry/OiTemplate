int ans1[MAXN], ans2[MAXN];
vector<int> G[MAXN];
int rt = -1;
int sz[MAXN], fa[MAXN], bs[MAXN], bbs[MAXN];
bool inbs[MAXN];
int is[MAXN], os[MAXN];
bool okis[MAXN], okos[MAXN];
void dfs(int u, int fa) {
    sz[u] = 1;
    int maxx = 0;
    for (int v : G[u]) {
        if (v == fa) {
            continue;
        }
        dfs(v, u);
        sz[u] += sz[v];
        maxx = max(maxx, sz[v]);
    }
    maxx = max(maxx, n - sz[u]);
    if (maxx <= n / 2) {
        rt = u;
    }
}
void dfs1(int u) {
    sz[u] = 1;
    bs[u] = bbs[u] = -1;
    is[u] = u;
    for (int v : G[u]) {
        if (v == fa[u]) {
            continue;
        }
        fa[v] = u;
        dfs1(v);
        sz[u] += sz[v];
        if (bs[u] == -1 || sz[bs[u]] < sz[v]) {
            bbs[u] = bs[u];
            bs[u] = v;
        } else if (bbs[u] == -1 || sz[bbs[u]] < sz[v]) {
            bbs[u] = v;
        }
    }
    if (bs[u] != -1) {
        for (is[u] = is[bs[u]]; is[u] != u; is[u] = fa[is[u]]) {
            if (max(bs[is[u]] == -1 ? 0 : sz[bs[is[u]]], sz[u] - sz[is[u]]) <= sz[u] / 2) {
                break;
            }
        }
    }
}
void dfs2(int u, bool type) {
    inbs[u] = type;
    if (u != rt) {
        if (type) {
            os[u] = ans2[n - sz[u]];
        } else {
            os[u] = ans1[n - sz[u]];
        }
    }
    for (int v : G[u]) {
        if (v == fa[u]) {
            continue;
        }
        if (u == rt) {
            dfs2(v, v == bs[u]);
        } else {
            dfs2(v, type);
        }
    }
}
void all_tree_centroid() {
    rt = -1;
    dfs(1, 0);
    fa[rt] = 0;
    dfs1(rt);

    vector<int> tmp;
    for (int i = bs[rt]; i != -1; i = bs[i]) {
        tmp.push_back(i);
    }
    reverse(tmp.begin(), tmp.end());
    int szj = 0;
    for (int i : tmp) {
        while (max(bs[i] == -1 ? 0 : sz[bs[i]], szj - sz[i]) <= szj / 2) {
            ans1[szj++] = i;
        }
    }
    for (; szj <= n; szj++) {
        ans1[szj] = rt;
    }
    tmp.clear();
    for (int i = bbs[rt]; i != -1; i = bs[i]) {
        tmp.push_back(i);
    }
    reverse(tmp.begin(), tmp.end());
    szj = 0;
    for (int i : tmp) {
        while (max(bs[i] == -1 ? 0 : sz[bs[i]], szj - sz[i]) <= szj / 2) {
            ans2[szj++] = i;
        }
    }
    for (; szj <= n; szj++) {
        ans2[szj] = rt;
    }

    dfs2(rt, false);

    for (int i = 1; i <= n; i++) {
        okis[i] = okos[i] = false;
        if (is[i] != i) {
            if (max(sz[is[i]], sz[i] - sz[fa[is[i]]]) <= sz[i] / 2) {
                okis[i] = true;
            }
        }
        if (i != rt) {
            if (os[i] != rt) {
                if (fa[os[i]] == rt) {
                    if (inbs[i]) {
                        if (max(sz[bbs[rt]], sz[bs[rt]] - sz[i]) <= (n - sz[i]) / 2) {
                            okos[i] = true;
                        }
                    } else {
                        if (sz[bs[rt]] <= (n - sz[i]) / 2) {
                            okos[i] = true;
                        }
                    }
                } else {
                    if (max(sz[os[i]], (n - sz[i]) - sz[fa[os[i]]]) <= (n - sz[i]) / 2) {
                        okos[i] = true;
                    }
                }
            }
        }
    }
}