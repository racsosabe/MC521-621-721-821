#include<bits/stdc++.h>
using namespace::std;

const int N = 5 + 5;
const int SUML = 5 * 5 + 5;
const int E = 26;

struct Matrix {
    int n;
    unsigned long long M[SUML][SUML];
    Matrix(int n) : n(n) {
        for(int i = 0; i < n; i++) {
            memset(M[i], 0, n * sizeof(unsigned long long));
        }
    }

    Matrix operator * (const Matrix &rhs) const {
        Matrix q(n);
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                for(int k = 0; k < n; k++) {
                    q.M[i][j] += M[i][k] * rhs.M[k][j];
                }
            }
        }
        return q;
    }

    Matrix operator + (const Matrix &rhs) const {
        Matrix q(n);
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                q.M[i][j] = M[i][j] + rhs.M[i][j];
            }
        }
        return q;
    }

    void operator = (const Matrix &rhs) {
        n = rhs.n;
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                M[i][j] = rhs.M[i][j];
            }
        }
    }
};

unsigned long long pow_mod(unsigned long long a, int b) {
    unsigned long long r = 0;
    unsigned long long sum = 1;
    unsigned long long pot = a;
    while(b) {
        if(b & 1) {
            r = r + sum * pot;
            pot = pot * a;
        }
        sum = sum + a * sum;
        a = a * a;
        b >>= 1;
    }
    return r;
}

int n;
int nodes;
int suf[SUML];
int go[E][SUML];
bool banned[SUML];
bool terminal[SUML];

Matrix fast_expo(Matrix a, int b) {
    Matrix pot = a;
    Matrix sum(nodes);
    for(int i = 0; i < nodes; i++) sum.M[i][i] = 1;
    Matrix r(nodes);
    while(b) {
        if(b & 1) {
            r = r + sum * pot;
            pot = pot * a;
        }
        sum = sum + a * sum;
        a = a * a;
        b >>= 1;
    }
    return r;
}

void add_node() {
    for(int c = 0; c < E; c++) go[c][nodes] = 0;
    banned[nodes] = terminal[nodes] = false;
    nodes++;
}

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) {
            go[c][pos] = nodes;
            add_node();
        }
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
    int t;
    cin >> t;
    while(t--) {
        int L;
        cin >> n >> L;
        nodes = 0;
        add_node();
        for(int i = 0; i < n; i++) {
            string s;
            cin >> s;
            insert(s);
        }
        BFS();
        unsigned long long res = pow_mod(26, L);
        Matrix a(nodes);
        for(int i = 0; i < nodes; i++) {
            if(banned[i]) continue;
            for(int c = 0; c < E; c++) {
                if(banned[go[c][i]]) continue;
                a.M[i][go[c][i]]++;
            }
        }
        Matrix r = fast_expo(a, L);
        for(int i = 0; i < nodes; i++) {
            res -= r.M[0][i];
        }
        cout << res << '\n';
    }
    return 0;
}