ll mod;
ll p[MAXN], q[MAXN], p1[MAXN], tot = 0;
ll prep[MAXN][MAXM];
void initmod() {
    tot = 0;
    ll tmp = mod;
    for (int i = 2; (ll)i * i <= tmp; i++) {
        if (tmp % i == 0) {
            tot++;
            p[tot] = i;
            p1[tot] = 1;
            q[tot] = 0;
            while (tmp % i == 0) {
                q[tot]++;
                p1[tot] = p1[tot] * i;
                tmp /= i;
            }
            prep[tot][0] = 1;
            for (int j = 1; j < p1[tot]; j++) {
                prep[tot][j] = prep[tot][j - 1] * (j % p[tot] == 0 ? 1 : j) % p1[tot];
            }
        }
    }
    if (tmp != 1) {
        tot++;
        p[tot] = p1[tot] = tmp;
        q[tot] = 1;
        prep[tot][0] = 1;
        for (int j = 1; j < p1[tot]; j++) {
            prep[tot][j] = prep[tot][j - 1] * (j % p[tot] == 0 ? 1 : j) % p1[tot];
        }
    }
}
pair<ll, ll> gfac(ll x, int id) {
    if (x == 0) {
        return {0, 1};
    }
    pair<ll, ll> tmp = gfac(x / p[id], id);
    ll ret = tmp.second * prep[id][x % p1[id]] % p1[id];
    if ((prep[id][p1[id] - 1] == p1[id] - 1) && (x / p1[id]) % 2 == 1) {
        ret = (p1[id] - ret) % p1[id];
    }
    return make_pair(tmp.first + (x / p[id]), ret);
}
ll exgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll gc = exgcd(b, a % b, y, x);
    y -= (a / b) * x;
    return gc;
}
ll exlucas(ll n, ll m) {
    if (n < m || n < 0 || m < 0) {
        return 0;
    }
    ll ret = 0;
    for (int i = 1; i <= tot; i++) {
        pair<ll, ll> gn = gfac(n, i);
        pair<ll, ll> gm = gfac(m, i);
        pair<ll, ll> gnm = gfac(n - m, i);
        ll x, y;
        ll gc = exgcd(gm.second * gnm.second % p1[i], p1[i], x, y);
        if (gc != 1) {
            return -1;
        }
        pair<ll, ll> tmp = {gn.first - gm.first - gnm.first, gn.second * x % p1[i]};
        if (tmp.first >= q[i]) {
            tmp.second = 0;
        } else {
            for (int j = 1; j <= tmp.first; j++) {
                tmp.second = tmp.second * p[i] % p1[i];
            }
        }
        gc = exgcd(mod / p1[i], p1[i], x, y);
        x = x * (mod / p1[i]) % mod;
        ret = (ret + tmp.second * x) % mod;
    }
    return (ret + mod) % mod;
}