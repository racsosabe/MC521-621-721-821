#include<bits/stdc++.h>
using namespace::std;

const int N = 100000 + 5;
const int SUML = 1000000 + 5;
const int E = 26;

int n;
int q;
int T;
int ft[SUML];
int in[SUML];
int out[SUML];
int nodes = 1;
int suf[SUML];
int order[SUML];
int position[N];
int go[E][SUML];
bool included[N];
vector<int> G[SUML];

void update(int pos, int val) {
    pos++;
    while(pos <= nodes) {
        ft[pos] += val;
        pos += (-pos) & pos;
    }
}

int get_sum(int pos) {
    pos++;
    int res = 0;
    while(pos > 0) {
        res += ft[pos];
        pos &= pos - 1;
    }
    return res;
}

void insert(string &s, int idx) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    position[idx] = pos;
    included[idx] = true;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(u != suf[u]) G[suf[u]].emplace_back(u);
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
    order[T] = u;
    in[u] = T++;
    for(int v : G[u]) {
        DFS(v);
    }
    out[u] = T - 1;
}

long long solve(string s) {
    int pos = 0;
    long long res = 0;
    for(auto x : s) {
        int c = x - 'a';
        pos = go[c][pos];
        res += get_sum(in[pos]);
    }
    return res;
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    cin >> q >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s, i);
    }
    BFS();
    DFS(0);
    for(int i = 0; i < n; i++) {
        update(in[position[i]], 1);
        update(out[position[i]] + 1, -1);
    }
    while(q--) {
        string s;
        cin >> s;
        if(s[0] == '?') {
            cout << solve(s.substr(1)) << '\n';
        }
        else if(s[0] == '+') {
            int who = stoi(s.substr(1)) - 1;
            if(not included[who]) {
                update(in[position[who]], 1);
                update(out[position[who]] + 1, -1);
                included[who] = true;
            }
        }
        else {
            int who = stoi(s.substr(1)) - 1;
            if(included[who]) {
                update(in[position[who]], -1);
                update(out[position[who]] + 1, 1);
                included[who] = false;
            }
        }
    }
    return 0;
}