#include<bits/stdc++.h>
using namespace::std;

const long long inf = 4e18;
const int N = 200 + 5;
const int SUML = 200 + 5;
const int E = 26;

struct Matrix {
    int n;
    long long M[SUML][SUML];
    Matrix(int n) : n(n) {
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                M[i][j] = i == j ? 0 : -inf;
            }
        }
    }

    Matrix operator * (const Matrix &rhs) const {
        Matrix q(n);
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                for(int k = 0; k < n; k++) {
                    q.M[i][j] = max(q.M[i][j], M[i][k] + rhs.M[k][j]);
                }
            }
        }
        return q;
    }
};

Matrix fast_expo(Matrix a, long long b) {
    Matrix r(a.n);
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
int sum[SUML];
int go[E][SUML];

void insert(string &s, int cost) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    sum[pos] += cost;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        sum[u] += sum[suf[u]];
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
    long long L;
    cin >> n >> L;
    vector<int> cost(n);
    for(int i = 0; i < n; i++) cin >> cost[i];
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s, cost[i]);
    }
    BFS();
    Matrix a(nodes);
    for(int i = 0; i < nodes; i++) {
        for(int c = 0; c < E; c++) {
            int state = go[c][i];
            if(a.M[i][state] < sum[state]) {
                a.M[i][state] = sum[state];
            }
        }
    }
    Matrix r = fast_expo(a, L);
    long long res = 0;
    for(int i = 0; i < nodes; i++) res = max(res, r.M[0][i]);
    cout << res << '\n';
    return 0;
}