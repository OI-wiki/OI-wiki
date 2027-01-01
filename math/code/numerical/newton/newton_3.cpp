#include "newton_3.h"

#include <iostream>
#include <string>

// --8<-- [start:core]
BigInteger isqrtNewton(const BigInteger& n) {
  if (n.signum() == 0) return BigInteger(0);
  BigInteger a = BigInteger(1).shiftLeft(n.bitLength() / 2);
  bool p_dec = false;
  for (;;) {
    BigInteger b = n.divide(a).add(a).shiftRight(1);
    if (a.compareTo(b) == 0 || (a.compareTo(b) < 0 && p_dec)) break;
    p_dec = a.compareTo(b) > 0;
    a = b;
  }
  return a;
}

// --8<-- [end:core]

int main() {
  std::string n;
  std::cin >> n;
  // 测试用的 BigInteger 只支持非负整数．
  if (n[0] == '-') {
    std::cout << (n.find_first_not_of('0', 1) == std::string::npos ? 0 : -1)
              << '\n';
    return 0;
  }
  std::cout << isqrtNewton(BigInteger(n)).toString() << '\n';
}
