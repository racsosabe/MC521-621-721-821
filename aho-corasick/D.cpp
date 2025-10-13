#include<bits/stdc++.h>
using namespace::std;

const int N = 100000 + 5;
const int SUML = 100000 + 5;
const int E = 26;

int n;
int res[N];
int nodes = 1;
int suf[SUML];
int cnt[SUML];
int go[E][SUML];
vector<int> order;
vector<pair<int, int>> trie[N];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    res[idx] = pos;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        order.emplace_back(u);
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

void DFS(int u, int state) {
    if(state > 0) cnt[state] += 1;
    for(auto e : trie[u]) {
        DFS(e.first, go[e.second][state]);
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n;
    for(int i = 0; i < n; i++) {
        int k;
        cin >> k;
        for(int j = 0; j < k; j++) {
            int v;
            char c;
            cin >> v >> c;
            trie[i].emplace_back(v - 1, c - 'a');
        }
    }
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s, i);
    }
    BFS();
    DFS(0, 0);
    reverse(order.begin(), order.end());
    long long ans = 0;
    for(int x : order) {
        if(x > 0) {
            cnt[suf[x]] += cnt[x];
        }
    }
    for(int i = 0; i < n; i++) {
        ans += cnt[res[i]];
    }
    cout << ans << '\n';
    return 0;
}