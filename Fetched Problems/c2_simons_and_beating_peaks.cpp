#include <bits/stdc++.h>

#define int            long long

using namespace        std;

typedef pair<int, int> ii;

const int       N      = 1e6 + 7;
const long long INF     = 1e18 + 7;
const long long MOD    = 1e9 + 7;

int a[N];
int n;

int st[N * 4], lz[N * 4];

void push(int id, int l, int r) {
   if (lz[id]) {
      st[id * 2] = lz[id];
      st[id * 2 + 1] = lz[id];
      lz[id * 2] = lz[id];
      lz[id * 2 + 1] = lz[id];
      lz[id] = 0; 
   }
}

void update(int id, int l, int r, int u, int v, int val) {
   push(id, l, r);
   if (l > v || r < u) return;
   if (l >= u && r <= v) {
      st[id] = val;  
      lz[id] = val;
      return;
   }

   int mid = (l + r) / 2;
   update(id * 2, l, mid, u, v, val);
   update(id * 2 + 1, mid + 1, r, u, v, val);
   st[id] = max(st[id * 2], st[id * 2 + 1]);
}

int get(int id, int l, int r, int u, int v) {
   push(id, l, r);
   if (l > v || r < u) return -INF;
   if (l >= u && r <= v) {
      return st[id];
   }

   int mid = (l + r) / 2;
   return max(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v));
}


void solve() {
   cin >> n;
   for (int i = 1; i <= n; i++) {
      cin >> a[i];
      //rmq[i][0] = a[i];
   }

   update(1,1,n,1,n,-INF);

   int ma = a[1];
   vector<int>f(n + 2, 0);

   f[1] = 1;
   update(1,1,n,a[1],a[1],f[1]);
   for (int i = 2; i <= n; ++i) {
      f[i] = max(1ll, get(1,1,n,a[i] + 1, n) + 1);

      update(1,1,n,1,a[i] - 1, -INF);

      update(1,1,n,a[i],a[i],f[i]);
      //cout << f[i] << ' ';
   }

   update(1,1,n,1,n,-INF);

   vector<int>g(n + 2, 0);

   ma = a[n];
   g[n] = 1;
   update(1,1,n,a[n],a[n],g[n]);

   for (int i = n - 1; i >= 1; --i) {
      g[i] = max(1ll, get(1,1,n,a[i] + 1, n) + 1);

      update(1,1,n,1,a[i] - 1, -INF);

      update(1,1,n,a[i],a[i],g[i]);
   }

   // for (int j = 1; (1 << j) <= n; ++j) {
   //    for (int i = 1; i <= N;
   // }

   // vector<int>f(n + 2, 0);

   // for (int i = 1; i <= n; ++i) {
   //    f[i] = 1;
   //    for (int j = i - 1; j >= 1; j--) {
   //       if (a[j] > a[i]) {
   //          bool ok = true;
   //          for (int k = j; k <= i; ++k) {
   //             if (a[k] > a[j]) {
   //                ok = false;
   //                break;
   //             }
   //          }
   //          if (ok) f[i] = max(f[j] + 1, f[i]);
   //       }
   //    }
   // }

   // vector<int>g(n + 2, 0);

   // for (int i = n; i >= 1; --i) {
   //    g[i] = 1;
   //    for (int j = n; j > i; --j) {
   //       if (a[j] > a[i]) {
   //          bool ok = true;
   //          for (int k = i; k <= j; ++k) {
   //             if (a[k] > a[j]) {
   //                ok = false;
   //                break;
   //             }
   //          }
   //          if (ok) g[i] = max(g[j] + 1, g[i]);
   //       }
   //    }
   // }

   int ans = INF;

   for (int i = 0; i <= n; ++i) {
      ans = min(ans, i - f[i] + (n - i) - g[i + 1]); 
      //cout << i << ' ' << f[i] << ' ' << g[i] << ' ' << i - f[i] + (n - i) - g[i + 1] << endl;
      //cout << f[i] << ' ' << g[i] << '\n';
   }

   cout << ans << '\n';

   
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
   cin >> t;
   while (t--)
   solve();
   return 0;
}