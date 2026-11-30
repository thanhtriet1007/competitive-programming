#include <bits/stdc++.h>

#define int long long

using namespace std;

const int N = 1e6 + 7;

vector<int> adj[N];
int color[N];

int sz[N], heavy[N];
int in[N], out[N], ver[N];
int timer = 0;

int cnt[N];      
int sumFreq[N]; 
int maxFreq = 0;
int ans[N];

void predfs(int u, int p)
{
   sz[u] = 1;
   heavy[u] = -1;
   in[u] = timer;
   ver[timer++] = u;

   for (int &v : adj[u])
   {
      if (v != p)
      {
         predfs(v, u);
         sz[u] += sz[v];
         if (heavy[u] == -1 || sz[v] > sz[heavy[u]])
            heavy[u] = v;
      }
   }
   out[u] = timer - 1;
}

void add_color(int c)
{
   int old = cnt[c];
   int now = ++cnt[c];

   if (old > 0)
   {
      sumFreq[old] -= c;
   }
   sumFreq[now] += c;

   if (now > maxFreq)
   {
      maxFreq = now;
   }
}

void dfs(int u, int p, bool keep)
{
   for (int v : adj[u])
   {
      if (v != p && v != heavy[u])
      {
         dfs(v, u, false);
      }
   }

   if (heavy[u] != -1)
   {
      dfs(heavy[u], u, true);
   }

   for (int v : adj[u])
   {
      if (v != p && v != heavy[u])
      {
         for (int i = in[v]; i <= out[v]; ++i)
         {
            add_color(color[ver[i]]);
         }
      }
   }

   add_color(color[u]);
   ans[u] = sumFreq[maxFreq];

   if (!keep)
   {
      for (int i = in[u]; i <= out[u]; ++i)
      {
         int c = color[ver[i]];
         sumFreq[cnt[c]] = 0;
         cnt[c] = 0;
      }
      maxFreq = 0;
   }
}

void solve()
{
   int n;
   cin >> n;
   for (int i = 1; i <= n; ++i)
   {
      cin >> color[i];
   }

   for (int i = 1; i < n; ++i)
   {
      int u, v;
      cin >> u >> v;
      adj[u].push_back(v);
      adj[v].push_back(u);
   }

   predfs(1, 0);
   dfs(1, 0, true);

   for (int i = 1; i <= n; ++i)
   {
      cout << ans[i] << ' ';
   }
}

signed main()
{
   ios_base::sync_with_stdio(false), cin.tie(0), cout.tie(0);
   if (fopen("input.txt", "r"))
   {
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
   }
   int t = 1;
   while (t--)
   {
      solve();
   }
   return 0;
}