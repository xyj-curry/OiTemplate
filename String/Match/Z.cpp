int a[MAXN];
void exkmp(int n, string s) {
    s = " " + s;
    int l = -1, r = 0;
    a[1] = n;
    for (int i = 2; i <= n; i++) {
        if (i <= r) {
            a[i] = min(a[i - l + 1], r - i + 1);
        }
        while (i + a[i] <= n && s[i + a[i]] == s[a[i] + 1]) {
            a[i]++;
        }
        if (a[i] + i - 1 > r) {
            l = i;
            r = a[i] + i - 1;
        }
    }
}