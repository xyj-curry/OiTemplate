vector<pair<int, int> > G[MAXN];
vector<vector<int> > ans;
stack<int> s;
int dfn[MAXN], low[MAXN], tot = 0;
void dfs(int u, int fa) {
    s.push(u);
    dfn[u] = low[u] = ++tot;
    for (auto v : G[u]) {
        if (!dfn[v.first]) {
            dfs(v.first, v.second);
            low[u] = min(low[u], low[v.first]);
        } else if (v.second != (fa ^ 1)) {
            low[u] = min(low[u], dfn[v.first]);
        }
    }
    if (low[u] == dfn[u]) {
        vector<int> tmp;
        while (s.top() != u) {
            tmp.push_back(s.top());
            s.pop();
        }
        tmp.push_back(s.top());
        s.pop();
        ans.push_back(tmp);
    }
}