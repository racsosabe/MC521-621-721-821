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
};

int n;
int nodes;
int suf[SUML];
int go[E][SUML];
bool contains[SUML];

Matrix fast_expo(Matrix a, int b) {
    Matrix r(nodes + 2);
    for(int i = 0; i < nodes + 2; i++) r.M[i][i] = 1;
    while(b) {
        if(b & 1) r = r * a;
        a = a * a;
        b >>= 1;
    }
    return r;
}

void add_node() {
    for(int c = 0; c < E; c++) go[c][nodes] = 0;
    contains[nodes] = false;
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
    contains[pos] = true;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(contains[suf[u]]) contains[u] = true;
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
        Matrix a(nodes + 2);
        for(int i = 0; i < nodes; i++) {
            if(contains[i]) {
                a.M[i][nodes] = 26;
                a.M[i][nodes + 1] = 1;
            }
            else {
                for(int c = 0; c < E; c++) {
                    a.M[i][go[c][i]]++;
                }
            }
        }
        a.M[nodes][nodes] = 26;
        a.M[nodes][nodes + 1] = 1;
        a.M[nodes + 1][nodes + 1] = 1;
        Matrix r = fast_expo(a, L);
        unsigned long long res = r.M[0][nodes] + r.M[0][nodes + 1];
        for(int i = 0; i < nodes; i++) {
            if(not contains[i]) continue;
            res += r.M[0][i];
        }
        cout << res << '\n';
    }
    return 0;
}