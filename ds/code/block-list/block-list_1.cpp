#include <cstring>
#include <deque>
#include <iostream>
using namespace std;
constexpr int sqn = 3;

// --8<-- [start:example14]
struct node {
  node* nxt;
  int size;
  char d[(sqn << 1) + 5];

  node() { size = 0, nxt = NULL, memset(d, 0, sizeof(d)); }

  void pb(char c) { d[size++] = c; }
};

// --8<-- [end:example14]
int main() {
  deque<node> blocks(1);
  node* tail = &blocks.front();
  char c;
  while (cin >> c) {
    tail->pb(c);
    if (tail->size == 2 * sqn) {
      blocks.emplace_back();
      tail->nxt = &blocks.back();
      for (int i = sqn; i < tail->size; ++i) tail->nxt->pb(tail->d[i]);
      tail->size = sqn;
      tail = tail->nxt;
    }
  }
  for (node* p = &blocks.front(); p; p = p->nxt)
    cout.write(p->d, p->size) << '\n';
}
