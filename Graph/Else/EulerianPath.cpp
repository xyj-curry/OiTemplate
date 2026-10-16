int du[MAXN][2];
vector<int> ans, G[MAXN];
int del[MAXN];
void dfs(int u) {
    for (int i = del[u]; i < G[u].size(); i = del[u]) {
        del[u]++;
        dfs(G[u][i]);
    }
    ans.push_back(u);
}
for (int i = 1; i <= m; i++) {
    du[u][1]++;
    du[v][0]++;
}
for (int i = 1; i <= n; i++) {
    sort(G[i].begin(), G[i].end());
}
int st = 1, cnt0 = 0, cnt1 = 0;
bool f = false;
for (int i = 1; i <= n; i++) {
    if (du[i][1] != du[i][0]) {
        f = true;
        if (du[i][1] - du[i][0] == 1) {
            cnt1++;
            st = i;
        } else if (du[i][0] - du[i][1] == 1) {
            cnt0++;
        } else {
            printf("No");
            return 0;
        }
    }
}
if (f && !(cnt0 == 1 && cnt1 == 1)) {
    printf("No");
    return 0;
}
dfs(st);
// reverse output