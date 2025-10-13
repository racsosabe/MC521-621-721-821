#include<bits/stdc++.h>
using namespace::std;

const int SUML = 100000 + 5;
const int E = 62;

int id(char c) {
    if('a' <= c and c <= 'z') return c - 'a';
    if('A' <= c and c <= 'Z') return c - 'A' + 26;
    return c - '0' + 52;
}

int n;
int nodes = 1;
int suf[SUML];
int go[E][SUML];
int len[SUML];

void insert(string &s) {
    int pos = 0;
    for(auto x : s) {
        int c = id(x);
        if(go[c][pos] == 0) go[c][pos] = nodes++;
        pos = go[c][pos];
    }
    len[pos] = s.size();
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        if(len[suf[u]]) len[u] = len[u] ? min(len[u], len[suf[u]]) : len[suf[u]];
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
    string t;
    cin >> t;
    cin >> n;
    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }
    BFS();
    vector<bool> used(t.size(), true);
    vector<pair<int, int>> st;
    st.emplace_back(0, -1);
    for(int i = 0; i < t.size(); i++) {
        int c = id(t[i]);
        int state, idx;
        tie(state, idx) = st.back();
        state = go[c][state];
        st.emplace_back(state, i);
        if(len[state]) {
            for(int j = 0; j < len[state]; j++) {
                used[st.back().second] = false;
                st.pop_back();
            }
        }
    }
    for(int i = 0; i < t.size(); i++) {
        if(used[i]) cout << t[i];
    }
    cout << endl;
    return 0;
}