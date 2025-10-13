#include<bits/stdc++.h>
using namespace::std;

const int N = 50 + 5;
const int L = 1000 + 5;
const int SUML = 20 * 50 + 5;
const int E = 4;

int id(char c) {
    if(c == 'A') return 0;
    if(c == 'C') return 1;
    if(c == 'G') return 2;
    return 3;
}

int n;
string p;
int nodes;
int suf[SUML];
int super[SUML];
int go[E][SUML];
bool vis[L][SUML];
int memo[L][SUML];
bool contains[SUML];

void add_node() {
    contains[nodes] = false;
    for(int c = 0; c < E; c++) go[c][nodes] = 0;
    nodes++;
}

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = id(x);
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

int DP(int pos, int state) {
    if(pos == p.size()) return 0;
    if(vis[pos][state]) return memo[pos][state];
    int res = -1;
    for(int c = 0; c < E; c++) {
        if(contains[go[c][state]]) continue;
        int cand = DP(pos + 1, go[c][state]);
        if(cand == -1) continue;
        if(c != id(p[pos])) cand++;
        if(res == -1 or res > cand) res = cand;
    }
    vis[pos][state] = true;
    return memo[pos][state] = res;
}


void clear() {
    for(int i = 0; i < p.size(); i++) {
        for(int j = 0; j < nodes; j++) {
            vis[i][j] = false;
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    for(int caso = 1; caso <= t; caso++) {
        cin >> n;
        nodes = 0;
        add_node();
        for(int i = 0; i < n; i++) {
            string s;
            cin >> s;
            insert(s);
        }
        BFS();
        cin >> p;
        cout << "Case " << caso << ": " << DP(0, 0) << '\n';
        if(caso < t) clear();
    }
    return 0;
}