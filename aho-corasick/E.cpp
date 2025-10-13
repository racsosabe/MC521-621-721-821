#include<bits/stdc++.h>
using namespace::std;

const int MOD = 239;
const int N = 10 + 5;
const int SUML = 100 + 5;
const int E = 26;

struct Matrix {
    int M[SUML][SUML];
    Matrix() {
        memset(M, 0, sizeof M);
    }

    Matrix operator * (const Matrix &rhs) const {
        Matrix q;
        for(int i = 0; i < SUML; i++) {
            for(int j = 0; j < SUML; j++) {
                for(int k = 0; k < SUML; k++) {
                    q.M[i][j] += (M[i][k] * rhs.M[k][j]) % MOD;
                    if(q.M[i][j] >= MOD) q.M[i][j] -= MOD;
                }
            }
        }
        return q;
    }
};

int mul(int a, int b) {
    return a * b % MOD;
}

int pow_mod(int a, int b) {
    int r = 1;
    while(b) {
        if(b & 1) r = mul(r, a);
        a = mul(a, a);
        b >>= 1;
    }
    return r;
}

Matrix fast_expo(Matrix a, int b) {
    Matrix r;
    for(int i = 0; i < SUML; i++) r.M[i][i] = 1;
    while(b) {
        if(b & 1) r = r * a;
        a = a * a;
        b >>= 1;
    }
    return r;
}

int n;
int nodes = 1;
int suf[SUML];
int go[E][SUML];
bool banned[SUML];
bool terminal[SUML];

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    terminal[pos] = true;
    banned[pos] = true;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(banned[suf[u]]) banned[u] = true;
        for(int c = 0; c < E; c++) {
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

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int L;
    cin >> L >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    BFS();
    int res = pow_mod(26, L);
    Matrix a;
    for(int i = 0; i < nodes; i++) {
        if(banned[i]) continue;
        for(int c = 0; c < E; c++) {
            if(banned[go[c][i]]) continue;
            a.M[i][go[c][i]]++;
        }
    }
    Matrix r = fast_expo(a, L);
    for(int i = 0; i < nodes; i++) {
        res += MOD - r.M[0][i];
        if(res >= MOD) res -= MOD;
    }
    cout << res << '\n';
    return 0;
}