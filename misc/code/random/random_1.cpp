constexpr int SEED = 5489u;

// --8<-- [start:core]

#include <iostream>
#include <random>

using namespace std;

int main() {
  // 将 SEED 替换为任意整数或换为 <ctime> 中的 time(nullptr)
  mt19937 myrand(SEED);
  cout << myrand() << endl;
  return 0;
}

// --8<-- [end:core]