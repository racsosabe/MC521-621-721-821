#include<bits/stdc++.h>
using namespace::std;

const int inf = 1e9;
const int L = 50 + 5;
const int N = 100 + 5;
const int SUML = 100 * 10 + 5;
const int E = 26;

int n;
int l;
int nodes;
int suf[SUML];
int val[SUML];
int go[E][SUML];
int memo[L][SUML];
int position[SUML];
int mapping[L][SUML];
vector<int> sorted[L];
pair<int, int> par[L][SUML];

void add_node() {
    val[nodes] = suf[nodes] = 0;
    for(int i = 0; i < E; i++) go[i][nodes] = 0;
    nodes++;
}

void insert(string &s, int cost) {
    int pos = 0;
    for(auto x : s) {
        int c = x - 'a';
        if(go[c][pos] == 0) {
            go[c][pos] = nodes;
            add_node();
        }
        pos = go[c][pos];
    }
    val[pos] += cost;
}

void BFS() {
    queue<int> Q;
    Q.emplace(0);
    while(not Q.empty()) {
        int u = Q.front(); Q.pop();
        val[u] += val[suf[u]];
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

void build_automaton(int n, vector<int> &a, vector<string> &s) {
    nodes = 0;
    add_node();
    for(int i = 0; i < n; i++) {
        insert(s[i], a[i]);
    }
    BFS();
}

string get_string(int pos, int state) {
    string res = "";
    for(int i = pos; i > 0; i--) {
        int par_state, chr;
        tie(par_state, chr) = par[i][state];
        res.push_back('a' + chr);
        state = par_state;
    }
    reverse(res.begin(), res.end());
    return res;
}

void solve() {
    memo[0][0] = 0;
    mapping[0][0] = 0;
    vector<int> sorted(nodes);
    iota(sorted.begin(), sorted.end(), 0);
    vector<pair<int, int>> cur_pair(nodes, make_pair(INT_MAX, INT_MAX));
    for(int pos = 1; pos <= l; pos++) {
        fill(cur_pair.begin(), cur_pair.end(), make_pair(INT_MAX, INT_MAX));
        for(int state = 0; state < nodes; state++) {
            if(memo[pos - 1][state] < 0) continue;
            for(int c = 0; c < E; c++) {
                int new_state = go[c][state];
                int new_val = memo[pos - 1][state] + val[new_state];
                if(memo[pos][new_state] < new_val) {
                    memo[pos][new_state] = new_val;
                    cur_pair[new_state] = make_pair(mapping[pos - 1][state], c);
                    par[pos][new_state] = make_pair(state, c);
                }
                else if(memo[pos][new_state] == new_val and cur_pair[new_state] > make_pair(mapping[pos - 1][state], c)) {
                    cur_pair[new_state] = make_pair(mapping[pos - 1][state], c);
                    par[pos][new_state] = make_pair(state, c);
                }
            }
        }
        sort(sorted.begin(), sorted.end(), [&] (int i, int j) {
            return cur_pair[i] < cur_pair[j];
        });
        mapping[pos][sorted[0]] = 0;
        for(int i = 1; i < nodes; i++) {
            mapping[pos][sorted[i]] = mapping[pos][sorted[i - 1]] + (cur_pair[sorted[i - 1]] != cur_pair[sorted[i]]);
        }
    }
    int best = 0;
    int best_pos = 0;
    for(int pos = 0; pos <= l; pos++) {
        for(int state = 0; state < nodes; state++) {
            if(best < memo[pos][state]) {
                best = memo[pos][state];
                best_pos = pos;
            }
        }
    }
    if(best_pos == 0) {
        cout << '\n';
        return;
    }
    int start = -1;
    for(int i = 0; i < nodes; i++) {
        if(memo[best_pos][i] != best) continue;
        if(start == -1 or mapping[best_pos][start] > mapping[best_pos][i]) start = i;
    }
    cout << get_string(best_pos, start) << '\n';
}

void clear() {
    for(int i = 0; i <= l; i++) {
        sorted[i].clear();
        for(int j = 0; j < nodes; j++) {
            memo[i][j] = -inf;
        }
    }
}

int main() {
    cin.tie(0) -> sync_with_stdio(false);
    int t;
    cin >> t;
    for(int i = 0; i < L; i++) {
        for(int j = 0; j < SUML; j++) {
            memo[i][j] = -inf;
        }
    }
    while(t--) {
        cin >> l >> n;
        vector<int> a(n);
        vector<string> s(n);
        for(int i = 0; i < n; i++) cin >> s[i];
        for(int i = 0; i < n; i++) cin >> a[i];
        build_automaton(n, a, s);
        solve();
        if(t) clear();
    }
    return 0;
}