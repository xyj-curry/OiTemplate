const ll tc[7] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022LL};
ll qpow(ll a, ll b, ll mod) {
    ll ret = 1;
    while (b) {
        if (b & 1) {
            ret = (i128)ret * a % mod;
        }
        a = (i128)a * a % mod;
        b >>= 1;
    }
    return ret;
}
bool is_prime(ll x) {
    if (x == 2) {
        return true;
    }
    if (x <= 1 || x % 2 == 0) {
        return false;
    }
    ll u, t = 0;
    u = x - 1;
    while (u % 2 == 0) {
        u /= 2;
        t++;
    }
    for (int i = 0; i < 7; i++) {
        if (tc[i] % x == 0) {
            continue;
        }
        ll now = qpow(tc[i], u, x);
        if (now == 0) {
            return false;
        }
        if (now == 1 || now == x - 1) {
            continue;
        }
        for (int j = 1; j <= t; j++) {
            now = (i128)now * now % x;
            if (now == x - 1 && j != t) {
                now = 1;
                break;
            }
            if (now == 1) {
                return false;
            }
        }
        if (now != 1) {
            return false;
        }
    }
    return true;
}