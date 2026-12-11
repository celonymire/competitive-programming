#include <bits/stdc++.h>
using namespace std;

#include <celony/miscellaneous/hilbert.hpp>
#include <celony/graph/mo_tree.hpp>

#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;

void solve() {
  int n;
  cin >> n;
  vector<int> b(n), f(n);
  for (auto &v : b) {
    cin >> v;
  }
  for (auto &v : f) {
    cin >> v;
  }
  vector<vector<int>> g(n);
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    cin >> a >> b;
    a--, b--;
    g[a].push_back(b);
    g[b].push_back(a);
  }
 
  gp_hash_table<int, array<int, 2>> cnt;
  long long ans = 0;
  auto add = [&](int u) {
    ans += cnt[f[u]][b[u] ^ 1];
    cnt[f[u]][b[u]]++;
  };
  auto remove = [&](int u) {
    ans -= 1ll * cnt[f[u]][b[u] ^ 1];
    cnt[f[u]][b[u]]--;
  };
  auto get_ans = [&]() {
    return ans;
  };
  lowest_common_ancestor lca(g, 0);
  mo_tree<long long> mo(add, remove, get_ans);
  int q;
  cin >> q;
  vector<pair<int, int>> qs;
  for (int i = 0; i < q; i++) {
    int a, b;
    cin >> a >> b;
    a--, b--;
    mo.add_query(a, b);
  }
  auto res = mo.solve(&hilbert, lca);
  for (auto v : res) {
    cout << v << '\n';
  }
}
 
int main() {
  cin.tie(0)->sync_with_stdio(false);
  int t = 1;
  if (0)
    cin >> t;
  while (t--)
    solve();
}