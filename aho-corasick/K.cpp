#include<bits/stdc++.h>
using namespace::std;

const int L = 50 + 5;
const int SUML = 10 * 10 + 5;
const int E = 50;

struct BigInteger {
    int len;
    vector<int> v;
    BigInteger() {
        len = 1;
        v = vector<int>(1, 0);
    }

    BigInteger(int x) {
        if(x == 0) {
            len = 1;
            v = vector<int>(1, 0);
        }
        else {
            while(x > 0) {
                v.emplace_back(x % 10);
                x /= 10;
            }
            len = v.size();
        }
    }

    void operator += (const BigInteger &rhs) {
        for(int i = len; i < rhs.len; i++) v.emplace_back(0);
        len = max(len, rhs.len);
        for(int i = 0; i < rhs.len; i++) {
            v[i] += rhs.v[i];
        }
        for(int i = 0; i < len; i++) {
            if(v[i] >= 10) {
                if(i + 1 < len) v[i + 1] += v[i] / 10;
                else {
                    v.emplace_back(v[i] / 10);
                    len++;
                }
                v[i] %= 10;
            }
        }
        while(len > 1 and v.back() == 0) {
            v.pop_back();
            len--;
        }
        assert(v.size() == len);
    }

    void print() {
        for(int i = len - 1; i >= 0; i--) cout << v[i];
        cout << endl;
    }
};

int n;
int l;
int e;
int id[256];
int nodes = 1;
int suf[SUML];
int go[E][SUML];
bool vis[L][SUML];
bool contains[SUML];
BigInteger ONE(1);
BigInteger memo[L][SUML];

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = id[x];
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    contains[pos] = true;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(contains[suf[u]]) contains[u] = true;
        for(int c = 0; c < e; c++) {
            if(go[c][u]) {
                int v = go[c][u];
                suf[v] = u == 0 ? 0 : go[c][suf[u]];
                Q.emplace(v);
            }
            else {
                go[c][u] = u == 0 ? 0 : go[c][suf[u]];
            }
        }
    }
}

BigInteger DP(int pos, int state) {
    if(pos == l) {
        return ONE;
    }
    if(vis[pos][state]) return memo[pos][state];
    BigInteger res;
    for(int c = 0; c < e; c++) {
        if(contains[go[c][state]]) continue;
        res += DP(pos + 1, go[c][state]);
    }
    vis[pos][state] = true;
    return memo[pos][state] = res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> e >> l >> n;
    string alpha;
    cin >> alpha;
    for(int i = 0; i < e; i++) {
        id[alpha[i]] = i;
    }
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    BFS();
    DP(0, 0).print();
    return 0;
}