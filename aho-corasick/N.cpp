#include<bits/stdc++.h>
using namespace::std;

const int LOG = 19;
const int N = 100000 + 5;
const int SUML = 100000 + 20 + 5;
const int E = 26;

int n;
int nodes;
int val[N];
int h[SUML];
string s[N];
int root[LOG];
int suf[SUML];
int go[E][SUML];
long long value[SUML];

void add_node(int rt) {
    h[nodes] = 0;
    suf[nodes] = rt;
    value[nodes] = 0;
    for(int c = 0; c < E; c++) go[c][nodes] = rt;
    nodes++;
}

void insert(int rt, string &s, int cost) {
    int pos = rt;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == rt) {
            go[c][pos] = nodes;
            add_node(rt);
        }
        h[go[c][pos]] = h[pos] + 1;
        pos = go[c][pos];
    }
    value[pos] += cost;
}

void BFS(int rt) {
    queue<int> Q;
    Q.emplace(rt);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(suf[u] != rt) value[u] += value[suf[u]];
        for(int c = 0; c < E; c++) {
            if(go[c][u] != rt) {
                int v = go[c][u];
                suf[v] = u == rt ? rt : go[c][suf[u]];
                Q.emplace(v);
            }
            else {
                go[c][u] = u == rt ? rt : go[c][suf[u]];
            }
        }
    }
}

void update() {
    int p = __builtin_ctz(n);
    int cnt = n & (-n);
    if(p > 0) {
        int rt = root[p - 1];
        for(int i = 0; i < p; i++) root[i] = -1;
        int start_to_insert = n - cnt;
        nodes = rt;
        add_node(rt);
        for(int i = start_to_insert; i < n; i++) {
            insert(rt, s[i], val[i]);
        }
        root[p] = rt;
        BFS(rt);
    }
    else {
        root[p] = nodes;
        add_node(root[p]);
        insert(root[p], s[n - 1], val[n - 1]);
        BFS(root[p]);
    }
}

long long solve(string &t) {
    long long res = 0;
    for(int s = 0; s < LOG; s++) {
        if(root[s] == -1) continue;
        int pos = root[s];
        for(auto x : t) {
            int c = x - 'a';
            pos = go[c][pos];
            res += value[pos];
        }
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int q;
    cin >> q;
    memset(root, -1, sizeof root);
    while(q--) {
        int op;
        cin >> op;
        if(op == 1) {
            cin >> s[n] >> val[n];
            n++;
            update();
        }
        else {
            string t;
            cin >> t;
            cout << solve(t) << endl;
        }
    }
    return 0;
}