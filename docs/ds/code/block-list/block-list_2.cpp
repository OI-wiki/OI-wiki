#include <iostream>
#include <list>
#include <vector>
using namespace std;
constexpr int sqn = 3;
// --8<-- [start:example15]
list<vector<char>> orz_list;

// --8<-- [end:example15]
int main() {
  orz_list.emplace_back();
  char c;
  while (cin >> c) {
    auto& tail = orz_list.back();
    tail.push_back(c);
    if (tail.size() == 2 * sqn) {
      orz_list.emplace_back(tail.begin() + sqn, tail.end());
      tail.resize(sqn);
    }
  }
  for (const auto& block : orz_list) {
    for (char c : block) cout << c;
    cout << '\n';
  }
}
