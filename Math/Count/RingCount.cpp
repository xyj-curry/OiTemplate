int du[MAXN];
bool book[MAXN];
vector<int> G[MAXN], G1[MAXN];
vector<int> G[MAXN], G2[MAXN];
ll count3cycle() {
    ll ret = 0;
    for (int i = 1; i <= m; i++) {
        du[u]++;
        du[v]++;
    }
    for (int u = 1; u <= n; u++) {
        for (int v : G[u]) {
            if ((du[u] < du[v]) || (du[u] == du[v] && u < v)) {
                G1[u].push_back(v);
            } else {
                G2[u].push_back(v);
            }
        }
    }
    for (int u = 1; u <= n; u++) {
        for (int v : G1[u]) {
            book[v] = true;
        }
        for (int v : G1[u]) {
            for (int v1 : G1[v]) {
                ret += book[v1];
            }
        }
        for (int v : G1[u]) {
            book[v] = false;
        }
    }
    return ret;
}

int du[MAXN];
int book[MAXN];
vector<int> G[MAXN], G2[MAXN];
ll count4cycle() {
    for (int i = 1; i <= m; i++) {
        du[u]++;
        du[v]++;
    }
    for (int u = 1; u <= n; u++) {
        for (int v : G[u]) {
            if ((du[u] > du[v]) || (du[u] == du[v] && u > v)) {
                G2[u].push_back(v);
            }
        }
    }
    ll ret = 0;
    for (int i = 1; i <= n; i++) {
        for (int j : G2[i]) {
            for (int k : G[j]) {
                if ((du[k] < du[i]) || (du[k] == du[i] && k < i)) {
                    ret += book[k];
                    book[k]++;
                }
            }
        }
        for (int j : G2[i]) {
            for (int k : G[j]) {
                book[k] = 0;
            }
        }
    }
    return ret;
}