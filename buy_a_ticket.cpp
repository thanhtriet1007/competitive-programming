#include <bits/stdc++.h>

#define int            long long

using namespace        std;

typedef pair<int, int> ii;

const int       N      = 1e6 + 7;
const long long INF     = 1e18 + 7;
//const long long MOD    = 1e9 + 7;

int n, m;

vector<ii>adj[N];

int a[N];

void solve() {
   cin >> n >> m;
   for (int i = 1; i <= m; ++i) {
      int u, v, w; cin >> u >> v >> w; 
      adj[u].push_back({v, w});
      adj[v].push_back({u, w});
   }

   vector<ii>costNode(n + 1);

   for (int i = 1; i <= n; ++i) {
      cin >> a[i];
      //costNode[i] = {a[i], i};
   }

   // sort(costNode.begin() + 1, costNode.begin() + 1 + n);

   // priority_queue<ii, vector<ii>, greater<ii>>pq;
   // vector<int>dist(n + 1, INF);

   // vector<int>ans(n + 1, 0);

   // for (int i = 1; i <= n; ++i) {
   //    auto [cost, node] = costNode[i];
   //    ans[node] = min(cost, dist[node]);

   //    dist[node] = cost;
   //    pq.push({dist[node], node});

   //    while (!pq.empty()) {
   //       auto [du, u] = pq.top();
   //       pq.pop(); 

   //       if (dist[u] != du) continue;

   //       for (auto [v, w] : adj[u]) {
   //          if (dist[v] > dist[u] + 2 * w && a[v] > dist[u] + w * 2) {
   //             dist[v] = dist[u] + 2 * w;
   //             pq.push({dist[v], v});
   //          }
   //       }
   //    }
   // }

   // for (int i = 1; i <= n; ++i) {
   //    cout << ans[i] << ' ';
   // }

   vector<int>dist(n + 1, INF);
   priority_queue<ii, vector<ii>, greater<ii>>pq;
   for (int i = 1; i <= n; ++i) {
      dist[i] = a[i];
      pq.push({dist[i], i});
   }

   while (!pq.empty()) {
      auto [du, u] = pq.top();
      pq.pop();

      if (dist[u] != du) continue;

      for (auto [v, w] : adj[u]) {
         if (dist[v] > dist[u] + 2 * w) {
            dist[v] = dist[u] + 2 * w;
            pq.push({dist[v], v});
         }
      }
   }

   for (int i = 1; i <= n; ++i) {
      cout << dist[i] << ' ';
   }

}

#define TASK "test"

signed main()
{
   ios_base::sync_with_stdio(false), cin.tie(0), cout.tie(0);
   if (fopen("input.txt", "r")) {
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
   }
   int t = 1;
   //cin >> t;
   while (t--) {
      solve();
   }
   return 0;
}