const double eps = 1e-8;
struct line {
    double k, b;
} a[MAXN];
int tot = 0;
double calc(line a, ll x) {
    return a.k * x + a.b;
}
int cmp(double x, double y) {
    if (x - y > eps) {
        return 1;
    }
    if (x - y < -eps) {
        return -1;
    }
    return 0;
}
int cmpline(int x, int y, int k) {
    int xcmp = cmp(calc(a[x], k), calc(a[y], k));
    if (xcmp == 1 || (xcmp == 0 && x < y)) {
        return 1;
    }
    return -1;
}
int q;
int t[MAXM * 4];
void modify(int k, int l, int r, int ql, int qr, int qk) {
    int mid = (l + r) / 2;
    if (l >= ql && r <= qr) {
        if (cmpline(t[k], qk, mid) == -1) {
            swap(t[k], qk);
        }
        if (l == r) {
            return;
        }
        int lecmp = cmpline(t[k], qk, l);
        int ricmp = cmpline(t[k], qk, r);
        if (lecmp == -1 && ricmp == 1) {
            modify(k * 2, l, mid, ql, qr, qk);
        }
        if (lecmp == 1 && ricmp == -1) {
            modify(k * 2 + 1, mid + 1, r, ql, qr, qk);
        }
        return;
    }
    if (ql <= mid && qr >= l) {
        modify(k * 2, l, mid, ql, qr, qk);
    }
    if (ql <= r && qr > mid) {
        modify(k * 2 + 1, mid + 1, r, ql, qr, qk);
    }
}
int query(int k, int l, int r, int qx) {
    if (l == r) {
        return t[k];
    }
    int mid = (l + r) / 2;
    int ret = -1;
    if (qx <= mid) {
        ret = query(k * 2, l, mid, qx);
    } else {
        ret = query(k * 2 + 1, mid + 1, r, qx);
    }
    if (cmpline(ret, t[k], qx) == -1) {
        ret = t[k];
    }
    return ret;
}
void addline(double x0, double y0, double x1, double y1) {
    if (x0 > x1) {
        swap(x0, x1);
        swap(y0, y1);
    }
    tot++;
    if (x0 == x1) {
        a[tot].k = 0;
        a[tot].b = max(y0, y1) - a[tot].k * x1;
    } else {
        a[tot].k = (y1 - y0) / (x1 - x0);
        a[tot].b = y1 - a[tot].k * x1;
    }
}
a[0].k = 0;
a[0].b = -1e18;