mt19937_64 rng{chrono::steady_clock::now().time_since_epoch().count()};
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
ll gcd(ll a, ll b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}
ll f(ll x, ll c, ll mod) {
    return ((i128)x * x + c) % mod;
}
ll pollard_rho(ll x) {
    ll c = rng() % (x - 1) + 1;
    ll a = 0, b = 0, s;
    for (ll k = 1;; k <<= 1, b = a, s = 1) {
        for (int i = 1; i <= k; i++) {
            a = f(a, c, x);
            s = (i128)s * abs(a - b) % x;
            if (s == 0) {
                return x;
            }
            if (i % 127 == 0) {
                ll gc = gcd(s, x);
                if (gc > 1) {
                    return gc;
                }
            }
        }
        ll gc = gcd(s, x);
        if (gc > 1) {
            return gc;
        }
    }
    return x;
}
ll max_factor(ll x) {
    if (x == 1) {
        return x;
    }
    if (is_prime(x)) {
        return x;
    }
    ll y = x;
    while (y == x) {
        y = pollard_rho(x);
    }
    return max(max_factor(y), max_factor(x / y));
}