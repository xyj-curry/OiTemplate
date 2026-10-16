vector<int> G[MAXN];
vector<vector<int> > ans;
stack<int> s;
int dfn[MAXN], low[MAXN], tot = 0;
void dfs(int u, int fa) {
    dfn[u] = low[u] = ++tot;
    s.push(u);
    if (fa == 0 && G[u].size() == 0) {
        vector<int> tmp;
        tmp.push_back(u);
        ans.push_back(tmp);
    }
    for (int v : G[u]) {
        if (!dfn[v]) {
            dfs(v, u);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                vector<int> tmp;
                while (s.top() != v) {
                    tmp.push_back(s.top());
                    s.pop();
                }
                tmp.push_back(v);
                tmp.push_back(u);
                s.pop();
                ans.push_back(tmp);
            }
        } else if (v != fa) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}