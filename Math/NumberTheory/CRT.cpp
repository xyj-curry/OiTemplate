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

ll crt() {
    ll mul = 1;
    ll ret = 0;
    for (int i = 1; i <= n; i++) {
        mul *= a[i];
    }
    for (int i = 1; i <= n; i++) {
        ll x, y;
        exgcd(mul / a[i], a[i], x, y);
        ret = (ret + b[i] * ((i128)x * (mul / a[i]) % mul)) % mul;
    }
    return (ret + mul) % mul;
}
ll excrt() {
    ll ret = 0;
    ll mul = 1;
    for (int i = 1; i <= n; i++) {
        ll x, y;
        ll gc = exgcd(mul, a[i], x, y);
        if ((b[i] - ret) % gc != 0) {
            return -1;
        }
        ll nmul = mul * (a[i] / gc);
        i128 xx = ((i128)x * ((b[i] - ret) / gc)) % nmul;
        ret = (xx * mul + ret) % nmul;
        mul = nmul;
    }
    return (ret + mul) % mul;
}