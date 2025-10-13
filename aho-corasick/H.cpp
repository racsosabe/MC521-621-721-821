#include<bits/stdc++.h>
using namespace::std;

const int SUML = 30000 + 5;
const int E = 2;

int n;
int nodes = 1;
int suf[SUML];
int vis[SUML];
int super[SUML];
int go[E][SUML];
bool banned[SUML];
bool terminal[SUML];

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = x - '0';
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

bool DFS(int u) {
    vis[u] = 1;
    for(int c = 0; c < E; c++) {
        int v = go[c][u];
        if(banned[v]) continue;
        if(vis[v] == 1) return true;
        if(vis[v] == 2) continue;
        if(DFS(v)) return true;
    }
    vis[u] = 2;
    return false;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    BFS();
    cout << (DFS(0) ? "YES" : "NO") << '\n';
    return 0;
}