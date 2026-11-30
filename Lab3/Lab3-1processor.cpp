#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int NMAX = 500000;
const int CMAX = 500000;
const int MMAX = 500000;

struct item {
  int pid;
  int pos_this;
  int pos_next;
  item(int a, int b, int c) : pid(a), pos_this(b), pos_next(c) { }
  bool operator<(const item &that) const { return pos_next < that.pos_next; }
};

int N, C, M;
int A[MMAX];
int next_pos[MMAX];
bool R[NMAX]; // running?

int main() 
{
  ios::sync_with_stdio(false);
  cin >> N >> C >> M;
  for (int i = 0; i < M; i++) { cin >> A[i]; A[i]--; }
  vector<int> tmp(N, M);
  for (int i = M; --i >= 0; ) { next_pos[i] = tmp[A[i]]; tmp[A[i]] = i; }
  
  tmp.assign(N, -1);
  priority_queue<item> H;
  int working = 0, ans = 0;
  for (int i = 0; i < M; i++) {
    int pid = A[i];
    while (true) {
      if (R[pid]) {
        H.emplace(pid, i, next_pos[i]);
        break;
      }
      if (working < C) {
        H.emplace(pid, i, next_pos[i]);
        R[pid] = true;
        working++;
        ans++;
        break;
      }
      auto top = H.top();
      H.pop();
      if (top.pos_this == tmp[top.pid]) 
      {
        R[top.pid] = false;
        working--;
      }
    }
    tmp[pid] = i;
  }
  cout << ans << '\n';
  return 0;
}