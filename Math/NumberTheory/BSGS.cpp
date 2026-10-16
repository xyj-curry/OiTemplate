ll qpow(ll a, ll b, ll mod) {
    ll ret = 1;
    while (b) {
        if (b & 1) {
            ret = ret * a % mod;
        }
        a = a * a % mod;
        b >>= 1;
    }
    return ret;
}

int mod, mod1, g;
ll bbsgs, bb;
unordered_map<ll, int> mp;
void initbsgs() {
    bbsgs = sqrt(sqrt(mod) * log(mod)) + 2;
    // bbsgs = sqrt(mod) + 2;
    ll pwg = qpow(g, bbsgs, mod);
    ll tmp = 1;
    for (int i = 1; (i - 1) * bbsgs <= mod; i++) {
        tmp = tmp * pwg % mod;
        if (!mp.count(tmp)) {
            mp[tmp] = i;
        }
    }
}
ll querybsgs(ll x) {
    ll ret = 1e18;
    ll tmp = x;
    for (int i = 1; i <= bbsgs; i++) {
        tmp = tmp * g % mod;
        if (mp.count(tmp)) {
            ret = min(ret, mp[tmp] * bbsgs - i);
        }
    }
    return ret;
}

const int MAXPREPRO = 4e5 + 5;
bool nprime[MAXPREPRO];
vector<int> pri;
ll lgg[MAXPREPRO], lggn1;
void init() {
    mod1 = mod - 1;
    initbsgs();
    bb = sqrt(mod) + 2;
    lggn1 = querybsgs(mod - 1);
    lgg[1] = 0;
    for (int i = 2; i <= bb; i++) {
        if (!nprime[i]) {
            pri.push_back(i);
            lgg[i] = querybsgs(i);
        }
        for (int j : pri) {
            if ((ll)i * j > bb) {
                break;
            }
            nprime[i * j] = true;
            lgg[i * j] = (lgg[i] + lgg[j]) % mod1;
            if (i % j == 0) {
                break;
            }
        }
    }
}
ll query(ll x) {
    if (x <= bb) {
        return lgg[x];
    }
    ll r = mod % x;
    ll v = mod / x;
    if (r <= x - r) {
        return (lggn1 + query(r) - lgg[v] + mod1) % mod1;
    } else {
        return (query(x - r) - lgg[v + 1] + mod1) % mod1;
    }
}