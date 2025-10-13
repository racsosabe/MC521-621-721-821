#include<bits/stdc++.h>
using namespace::std;

const int N = 100000 + 5;
const int SUML = 100000 + 5;
const int E = 26;

int n;
int nodes;
int h[SUML];
int sz[SUML];
int suf[SUML];
int go[E][SUML];
int best_a[SUML];

void add_node() {
    h[nodes] = 0;
    sz[nodes] = 0;
    best_a[nodes] = 0;
    for(int i = 0; i < E; i++) go[i][nodes] = 0;
    nodes++;
}

void insert(string &s, vector<int> &a) {
    int pos = 0;
    for(int i = 0; i < s.size(); i++) {
        int c = s[i] - 'a';
        if(go[c][pos] == 0) {
            go[c][pos] = nodes;
            add_node();
            h[go[c][pos]] = h[pos] + 1;
        }
        pos = go[c][pos];
        best_a[pos] = max(best_a[pos], a[i]);
        sz[pos] += 1;
    }
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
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

void DFS(int u) {
    for(int c = 0; c < E; c++) {
        if(h[go[c][u]] != h[u] + 1) continue;
        DFS(go[c][u]);
    }
    best_a[suf[u]] = max(best_a[suf[u]], best_a[u]);
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    freopen("exciting.in", "r", stdin);
    int t;
    cin >> t;
    while(t--) {
        cin >> n;
        vector<string> s(n);
        for(int i = 0; i < n; i++) {
            cin >> s[i];
        }
        nodes = 0;
        add_node();
        for(int i = 0; i < n; i++) {
            vector<int> a(s[i].size());
            for(int j = 0; j < s[i].size(); j++) {
                cin >> a[j];
            }
            insert(s[i], a);
        }
        BFS();
        DFS(0);
        unsigned long long res = 0ULL;
        for(int i = 0; i < nodes; i++) {
            res = max(res, 1ULL * h[i] * best_a[i] * sz[i]);
        }
        cout << res << '\n';
    }
    return 0;
}