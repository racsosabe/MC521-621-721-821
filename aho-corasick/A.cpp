#include<bits/stdc++.h>
using namespace::std;

const int N = 1000000 + 5;
const int SUML = 1000000 + 5;
const int E = 26;

int n;
bool res[N];
int nodes = 1;
int suf[SUML];
int super[SUML];
int go[E][SUML];
vector<int> pat[SUML];

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    pat[pos].emplace_back(idx);
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        super[u] = not pat[suf[u]].empty() ? suf[u] : super[suf[u]];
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

void mark_patterns(int state) {
    if(state == 0) return;
    mark_patterns(super[state]);
    while(not pat[state].empty()) {
        res[pat[state].back()] = true;
        pat[state].pop_back();
    }
    super[state] = 0;
}

void process(string &s) {
    int state = 0;
    for(auto x : s) {
        int c = x - 'a';
        state = go[c][state];
        mark_patterns(state);
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s, i);
    }
    BFS();
    string s;
    cin >> s;
    process(s);
    for(int i = 0; i < n; i++) {
        cout << (res[i] ? "YES" : "NO") << '\n';
    }
    return 0;
}