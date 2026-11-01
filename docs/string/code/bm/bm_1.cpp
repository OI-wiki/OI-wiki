#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <sys/types.h>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

template <typename Sequence>
vector<size_t> compute_pi(const Sequence& p);

template <typename Sequence>
size_t compute_k(const Sequence& p);

// --8<-- [start:delta2-naive]
template <typename Sequence>
vector<size_t> build_delta_2_table_naive(const Sequence& p) {
  const size_t patlen = p.size();
  const size_t lastpos = patlen - 1;
  vector<size_t> delta_2;

  for (size_t i = 0; i < patlen; ++i) {
    const ssize_t subpatlen = (ssize_t)lastpos - i;

    if (subpatlen == 0) {
      delta_2.push_back(0);
      break;
    }

    for (ssize_t j = i; j >= -subpatlen; --j) {
      // subpat 匹配
      bool matches = true;
      for (ssize_t offset = 0; offset < subpatlen; ++offset) {
        const auto rpr_index = j + offset;
        const size_t subpat_index = i + 1 + (size_t)offset;
        if (rpr_index < 0 || p[(size_t)rpr_index] == p[subpat_index]) {
          continue;
        }
        matches = false;
        break;
      }

      if (matches && (j <= 0 || p[size_t(j - 1)] != p[i])) {
        delta_2.push_back(size_t((ssize_t)patlen - j));
        break;
      }
    }
  }

  return delta_2;
}

// --8<-- [end:delta2-naive]

// --8<-- [start:delta2-linear]
template <typename Sequence>
vector<size_t> build_delta_2_table_improved_minghu6(const Sequence& p) {
  const size_t patlen = p.size();
  const size_t lastpos = patlen - 1;
  vector<size_t> delta_2;
  delta_2.reserve(patlen);

  // 第一种情况
  // delta_2[j] = patlen + lastpos - j
  for (size_t i = 0; i < patlen; ++i) {
    delta_2.push_back(patlen + lastpos - i);
  }

  // 第二种情况
  // patlen <= delta_2[j] < patlen + lastpos - j
  auto pi = compute_pi(p);  // 计算前缀函数
  size_t i = lastpos;
  size_t last_i = lastpos;  // 只是为了初始化
  while (pi[i] > 0) {
    size_t start;
    if (i == lastpos) {
      start = 0;
    } else {
      start = patlen - pi[last_i];
    }

    const size_t end = patlen - pi[i];
    for (size_t j = start; j < end; ++j) {
      delta_2[j] = patlen + lastpos - j - pi[i];
    }

    last_i = i;
    i = pi[i] - 1;
  }

  // 第三种情况
  // delta_2[j] <= lastpos
  size_t j = lastpos;
  size_t t = patlen;
  auto f = std::move(pi);
  while (true) {
    f[j] = t;
    while (t < patlen && p[j] != p[t]) {
      // 使用 min 函数保证后面可能的回退不会覆盖前面的数据
      delta_2[t] = min(delta_2[t], lastpos - j);
      t = f[t];
    }

    --t;
    if (j == 0) {
      break;
    }
    --j;
  }

  // 没有实际意义，只是为了完整定义
  delta_2[lastpos] = 0;
  return delta_2;
}

// --8<-- [end:delta2-linear]

// --8<-- [start:galil]
#if SIZE_MAX == UINT64_MAX
constexpr size_t LARGE = 10'000'000'000'000'000'000ULL;
#else
constexpr size_t LARGE = 2'000'000'000;
#endif

struct BMPattern {
  const string& pat_bytes;
  array<size_t, 256> delta_1;
  vector<size_t> delta_2;
  size_t k;  // pat 的最短周期长度

  size_t delta0(char byte) const;

  vector<size_t> find_all(const string& string_bytes) const {
    vector<size_t> result;
    const size_t stringlen = string_bytes.size();
    const size_t patlen = pat_bytes.size();
    const size_t pat_last_pos = patlen - 1;
    size_t string_index = pat_last_pos;
    size_t pat_index;
    const size_t l0 = patlen - k;
    size_t l = 0;

    while (string_index < stringlen) {
      const size_t old_string_index = string_index;

      while (string_index < stringlen) {
        string_index += delta0(string_bytes[string_index]);
      }
      if (string_index < LARGE) {
        break;
      }

      string_index -= LARGE;

      // 如果 string_index
      // 发生移动，意味着自从上次成功匹配后发生了至少一次的失败匹配。 此时需要将
      // Galil 规则的二次匹配的偏移量归零。
      if (old_string_index < string_index) {
        l = 0;
      }

      pat_index = pat_last_pos;
      while (pat_index > l &&
             string_bytes[string_index] == pat_bytes[pat_index]) {
        --string_index;
        --pat_index;
      }

      if (pat_index == l &&
          string_bytes[string_index] == pat_bytes[pat_index]) {
        result.push_back(string_index - l);
        string_index += pat_last_pos - l + k;
        l = l0;
      } else {
        l = 0;
        string_index +=
            max(delta_1[static_cast<unsigned char>(string_bytes[string_index])],
                delta_2[pat_index]);
      }
    }
    return result;
  }
};

// --8<-- [end:galil]

// --8<-- [start:horspool]
struct HorspoolPattern {
  const string& pat_bytes;
  array<size_t, 256> bm_bc;

  vector<size_t> find_all(const string& string_bytes) const {
    vector<size_t> result;
    const size_t stringlen = string_bytes.size();
    const size_t pat_last_pos = pat_bytes.size() - 1;
    size_t string_index = pat_last_pos;

    while (string_index < stringlen) {
      if (string_bytes.compare(string_index - pat_last_pos, pat_last_pos + 1,
                               pat_bytes) == 0) {
        result.push_back(string_index - pat_last_pos);
      }

      string_index += bm_bc[(size_t)string_bytes[string_index]];
    }

    return result;
  }
};

// --8<-- [end:horspool]

// --8<-- [start:sunday]
struct SundayPattern {
  const string& pat_bytes;
  array<size_t, 256> sunday_bc;

  static array<size_t, 256> build_sunday_bc(const string& p) {
    array<size_t, 256> sunday_bc_table;
    sunday_bc_table.fill(p.size() + 1);

    for (size_t i = 0; i < p.size(); ++i) {
      sunday_bc_table[(size_t)p[i]] = p.size() - i;
    }
    return sunday_bc_table;
  }

  vector<size_t> find_all(const string& string_bytes) const {
    vector<size_t> result;
    const size_t pat_last_pos = pat_bytes.size() - 1;
    const size_t stringlen = string_bytes.size();
    size_t string_index = pat_last_pos;

    while (string_index < stringlen) {
      if (string_bytes.compare(string_index - pat_last_pos, pat_last_pos + 1,
                               pat_bytes) == 0) {
        result.push_back(string_index - pat_last_pos);
      }

      if (string_index + 1 == stringlen) {
        break;
      }

      string_index += sunday_bc[(size_t)string_bytes[string_index + 1]];
    }
    return result;
  }
};

// --8<-- [end:sunday]

// --8<-- [start:b5s-time]
struct B5STimePattern {
  const string& pat_bytes;
  array<bool, 256> alphabet;
  array<size_t, 256> bm_bc;
  size_t k;

  explicit B5STimePattern(const string& pat) : pat_bytes(pat) {
    assert(!pat.empty());
    tie(alphabet, bm_bc, k) = build(pat_bytes);
  }

  static tuple<array<bool, 256>, array<size_t, 256>, size_t> build(
      const string& p) {
    array<bool, 256> alphabet{};
    array<size_t, 256> bm_bc;
    bm_bc.fill(p.size());
    const size_t lastpos = p.size() - 1;

    for (size_t i = 0; i < lastpos; ++i) {
      alphabet[(size_t)p[i]] = true;
      bm_bc[(size_t)p[i]] = lastpos - i;
    }

    alphabet[(size_t)p[lastpos]] = true;
    return {alphabet, bm_bc, compute_k(p)};
  }

  vector<size_t> find_all(const string& string_bytes) const {
    vector<size_t> result;
    const size_t pat_last_pos = pat_bytes.size() - 1;
    const size_t patlen = pat_bytes.size();
    const size_t stringlen = string_bytes.size();
    size_t string_index = pat_last_pos;
    size_t offset = pat_last_pos;
    const size_t offset0 = k - 1;

    while (string_index < stringlen) {
      if (string_bytes[string_index] == pat_bytes[pat_last_pos]) {
        if (string_bytes.compare(string_index - offset, offset, pat_bytes,
                                 pat_last_pos - offset, offset) == 0) {
          result.push_back(string_index - pat_last_pos);
          offset = offset0;

          // Galil rule
          string_index += k;
          continue;
        }
      }

      if (string_index + 1 == stringlen) {
        break;
      }

      offset = pat_last_pos;
      if (!alphabet[(size_t)string_bytes[string_index + 1]]) {
        string_index += patlen + 1;  // sunday
      } else {
        string_index += bm_bc[(size_t)string_bytes[string_index]];  // horspool
      }
    }
    return result;
  }
};

// --8<-- [end:b5s-time]

// --8<-- [start:bloom]
struct BytesBloomFilter {
  uint64_t mask = 0;

  void insert(unsigned char byte) { mask |= uint64_t{1} << (byte & 63); }

  bool contains(unsigned char byte) const {
    return (mask & (uint64_t{1} << (byte & 63))) != 0;
  }
};

// --8<-- [end:bloom]

// --8<-- [start:b5s-space]
struct B5SSpacePattern {
  const string& pat_bytes;
  BytesBloomFilter alphabet;
  size_t skip;

  explicit B5SSpacePattern(const string& pat) : pat_bytes(pat) {
    assert(!pat.empty());
    tie(alphabet, skip) = build(pat_bytes);
  }

  static pair<BytesBloomFilter, size_t> build(const string& p) {
    BytesBloomFilter alphabet;
    const size_t lastpos = p.size() - 1;
    size_t skip = p.size();

    for (size_t i = 0; i < p.size() - 1; ++i) {
      alphabet.insert(p[i]);

      if (p[i] == p[lastpos]) {
        skip = lastpos - i;
      }
    }

    alphabet.insert(p[lastpos]);
    return {alphabet, skip};
  }

  vector<size_t> find_all(const string& string_bytes) const {
    vector<size_t> result;
    const size_t pat_last_pos = pat_bytes.size() - 1;
    const size_t patlen = pat_bytes.size();
    const size_t stringlen = string_bytes.size();
    size_t string_index = pat_last_pos;

    while (string_index < stringlen) {
      if (string_bytes[string_index] == pat_bytes[pat_last_pos]) {
        if (string_bytes.compare(string_index - pat_last_pos, pat_last_pos,
                                 pat_bytes, 0, patlen - 1) == 0) {
          result.push_back(string_index - pat_last_pos);
        }

        if (string_index + 1 == stringlen) {
          break;
        }

        if (!alphabet.contains(string_bytes[string_index + 1])) {
          string_index += patlen + 1;  // sunday
        } else {
          string_index += skip;  // horspool
        }
      } else {
        if (string_index + 1 == stringlen) {
          break;
        }

        if (!alphabet.contains(string_bytes[string_index + 1])) {
          string_index += patlen + 1;  // sunday
        } else {
          string_index += 1;
        }
      }
    }
    return result;
  }
};

// --8<-- [end:b5s-space]

template <typename Sequence>
vector<size_t> compute_pi(const Sequence& p) {
  vector<size_t> pi(p.size(), 0);
  for (size_t i = 1; i < p.size(); ++i) {
    size_t j = pi[i - 1];
    while (j > 0 && p[i] != p[j]) {
      j = pi[j - 1];
    }
    if (p[i] == p[j]) {
      ++j;
    }
    pi[i] = j;
  }
  return pi;
}

template <typename Sequence>
size_t compute_k(const Sequence& p) {
  return p.size() - compute_pi(p)[p.size() - 1];
}

size_t BMPattern::delta0(char byte) const {
  if (byte == pat_bytes[pat_bytes.size() - 1]) {
    return LARGE;
  } else {
    return delta_1[byte];
  }
}

string read_line() {
  string line;
  getline(cin, line);
  if (!cin.eof() && !line.empty() && line.back() == '\r') line.pop_back();
  return line;
}

int main() {
  const string pattern = read_line();
  const string text = read_line();
  const string& pat_bytes = pattern;
  const B5STimePattern time(pattern);
  auto delta_2 = build_delta_2_table_improved_minghu6(pat_bytes);
  assert(delta_2 == build_delta_2_table_naive(pat_bytes));

  const BMPattern bm{pat_bytes, time.bm_bc, std::move(delta_2), time.k};
  const HorspoolPattern horspool{pat_bytes, time.bm_bc};
  const SundayPattern sunday{pat_bytes,
                             SundayPattern::build_sunday_bc(pat_bytes)};
  const B5SSpacePattern space(pattern);
  const auto matches = bm.find_all(text);
  assert(matches == horspool.find_all(text));
  assert(matches == sunday.find_all(text));
  assert(matches == time.find_all(text));
  assert(matches == space.find_all(text));

  for (size_t i = 0; i < matches.size(); ++i) {
    if (i != 0) cout << ' ';
    cout << matches[i];
  }
  cout << '\n';
}
