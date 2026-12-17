#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using std::size_t;

namespace {
constexpr bool LTYPE = false;
constexpr bool STYPE = true;
constexpr size_t MAX_SA_VALUE = std::numeric_limits<size_t>::max() / 2;
constexpr size_t EMPTY = MAX_SA_VALUE + 1;
constexpr size_t UNIQUE = MAX_SA_VALUE + 2;
constexpr size_t MULTI = MAX_SA_VALUE + 3;  // >= 258

// 递归时 pat1 和 sa1 共用原后缀数组的存储空间．
struct Slice {
  size_t* data;
  size_t size;

  size_t& operator[](size_t i) const {
    assert(i < size);
    return data[i];
  }

  Slice sub(size_t begin, size_t count) const {
    assert(begin <= size && count <= size - begin);
    return {data + begin, count};
  }
};

void induced_sort(Slice pat, Slice sa);
void compute_suffix_array_16_1(Slice pat, Slice sa);

int lms_str_cmp(Slice l1, Slice l2) {
  for (size_t i = 0; i < std::min(l1.size, l2.size); ++i) {
    if (l1[i] < l2[i]) return -1;
    if (l1[i] > l2[i]) return 1;
  }
  return 0;
}

inline bool pat_char_type(size_t cur, size_t prev, bool last_scanned_type) {
  if (cur < prev || (cur == prev && last_scanned_type == STYPE)) return STYPE;
  return LTYPE;
}

void rename_pat(Slice pat, Slice sa) {
  const size_t patlastpos = pat.size - 1;
  // 全部刷成bucket head
  for (size_t i = 0; i < sa.size; ++i) {
    sa[i] = 0;
  }

  for (size_t i = 0; i < pat.size; ++i) {
    sa[pat[i]] += 1;
  }
  for (size_t i = 1; i < sa.size; ++i) {
    sa[i] += sa[i - 1];
  }

  for (size_t i = 0; i < pat.size - 1; ++i) {
    pat[i] = sa[pat[i]] - 1;
  }
  // 将L-suffix刷成bucket head
  for (size_t i = 0; i < sa.size; ++i) {
    sa[i] = 0;
  }

  for (size_t i = 0; i < pat.size; ++i) {
    sa[pat[i]] += 1;
  }
  bool last_scanned_type = STYPE;
  pat[patlastpos] = 0;
  for (size_t i = pat.size - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == STYPE) {
      last_scanned_type = STYPE;
    } else {
      pat[i] -= sa[pat[i]] - 1;
      last_scanned_type = LTYPE;
    }
  }
}

size_t sort_lms_char(Slice pat, Slice sa) {
  for (size_t i = 0; i < sa.size; ++i) {
    sa[i] = EMPTY;
  }

  bool last_scanned_type = STYPE;
  for (size_t i = pat.size - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == STYPE) {
      last_scanned_type = STYPE;
    } else {
      if (last_scanned_type == STYPE) {  // pat[i + 1] is LMS type
        sa[pat[i + 1]] += 1;
      }

      last_scanned_type = LTYPE;
    }
  }

  size_t lms_cnt = 0;
  last_scanned_type = STYPE;
  for (size_t i = pat.size - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == STYPE) {
      last_scanned_type = STYPE;
    } else {
      const size_t e_i = i + 1;
      const size_t e = pat[e_i];

      if (last_scanned_type == STYPE) {  // pat[i + 1] is LMS type
        lms_cnt += 1;
        if (sa[e] == UNIQUE) {
          sa[e] = e_i;
        } else if (sa[e] >= MULTI && sa[e - 1] == EMPTY) {
          if (sa[e - 2] == EMPTY) {
            sa[e - 2] = e_i;
            sa[e - 1] = 1;  // set counter
          } else {          // MUL = 2
            sa[e] = e_i;
            sa[e - 1] = EMPTY;
          }
        } else if (sa[e] >= MULTI && sa[e - 1] != EMPTY) {
          const size_t c = sa[e - 1];  // get counter

          if (sa[e - 2 - c] == EMPTY) {
            sa[e - 2 - c] = e_i;
            sa[e - 1] += 1;  // update counter
          } else {
            for (size_t j = c; j > 0; --j) {
              sa[e - c + j] = sa[e - 2 - c + j];
            }
            sa[e - c] = e_i;
            sa[e - c - 1] = EMPTY;
          }
        } else if (sa[e] < EMPTY) {
          for (size_t j = e; j-- > 0;) {
            if (sa[j] == EMPTY) {
              sa[j] = e_i;
              break;
            }
          }
        }
      }

      last_scanned_type = LTYPE;
    }
  }

  for (size_t i = pat.size; i-- > 0;) {
    if (sa[i] >= MULTI) {
      const size_t c = sa[i - 1];
      for (size_t j = c; j > 0; --j) {  // 逆序防止前面的覆盖后面的
        sa[i - c + j] = sa[i - 2 - c + j];
      }
      sa[i - c - 1] = EMPTY;
      sa[i - c] = EMPTY;
    }
  }

  return lms_cnt;
}

void sort_lms_substr(Slice pat, Slice sa) {
  // step 1
  induced_sort(pat, sa);

  // step 2
  const size_t pat_last_pos = pat.size - 1;
  size_t lms_cnt = 0;
  size_t i = pat_last_pos;
  size_t bucket_tail_ptr = pat_last_pos + 1;  // for renamed bucket ver
  size_t bucket = EMPTY;  // 可以省略，但是为了书写代码方便
  size_t num = 0;         // S type number of bucket
  while (i > 0) {
    if (pat[sa[i]] != bucket) {  // reach new bucket
      num = 0;

      size_t l = 0;
      // 扫描桶以计算桶中 S 字符的数量．根据定义，当 l = i 时循环必然终止．
      while (pat[sa[i - l]] == pat[sa[i]]) {
        const size_t pat_i =
            sa[i - l];  // l < i, 即 i - l > 0, 0 <= pat_i < patlen - 1
        if (pat[pat_i] < pat[pat_i + 1]) {
          size_t k = pat_i;
          while (k > 0 && pat[k - 1] == pat[pat_i]) {
            k -= 1;
          }
          num += pat_i - k + 1;
        } else {
          break;  // bucket不含S字符，结束扫描
        }

        l += 1;
      }

      bucket_tail_ptr = i;
      bucket = pat[sa[bucket_tail_ptr]];
    }

    if (num > 0 && i > bucket_tail_ptr - num && sa[i] > 0 &&
        pat[sa[i]] < pat[sa[i] - 1]) {
      sa[pat_last_pos - lms_cnt] = sa[i];
      lms_cnt += 1;
    }

    i -= 1;
  }

  sa[pat_last_pos - lms_cnt] = sa[i];  // i = 0
  lms_cnt += 1;

  for (size_t i = 0; i < pat_last_pos - lms_cnt + 1; ++i) {
    sa[i] = EMPTY;
  }
}

bool construct_pat1(Slice pat, Slice sa, size_t lms_cnt) {
  const size_t patlen = pat.size;

  size_t prev_lms_str_len = 1;
  size_t rank = 0;
  sa[(patlen - 1) / 2] = rank;
  bool has_duplicated_char = false;
  // 从警戒哨字符的下一个字符开始
  for (size_t i = patlen - lms_cnt + 1; i < patlen; ++i) {
    size_t j = sa[i];
    // 寻找 suf(sa[i]) 右边第一个 L 字符．排除了警戒哨这个 LMS
    // 后缀，所以不会越界．
    while (pat[j] <= pat[j + 1]) {
      j += 1;
    }
    size_t k = j;
    // 找到 suf(sa[i]) 右边第一个 LMS 字符
    while (k + 1 < patlen && pat[k] >= pat[k + 1]) {
      k += 1;
    }
    const size_t cur_lms_str_len = k + 1 - sa[i];
    const int cmp_res = lms_str_cmp(pat.sub(sa[i], cur_lms_str_len),
                                    pat.sub(sa[i - 1], prev_lms_str_len));

    if (cmp_res != 0) {
      rank += 1;
    }

    if (rank == sa[sa[i - 1] / 2]) {
      has_duplicated_char = true;
    }
    const size_t rank_index = sa[i] / 2;
    sa[rank_index] = rank;  // 整除

    prev_lms_str_len = cur_lms_str_len;
  }

  // move to head of sa
  size_t j = 0;
  for (size_t i = 0; i < patlen - lms_cnt; ++i) {
    if (sa[i] != EMPTY) {
      sa[j] = sa[i];
      if (i > j) {
        sa[i] = EMPTY;
      }
      j += 1;
    }
  }

  for (size_t i = lms_cnt; i < patlen; ++i) {
    sa[i] = EMPTY;
  }

  return has_duplicated_char;
}

void sort_lms_suf(Slice pat, Slice sa, size_t lms_cnt,
                  bool has_duplicated_char) {
  // solve T1 recursively
  const size_t patlen = pat.size;
  const size_t salen = sa.size;
  {
    Slice pat1 = sa.sub(0, lms_cnt);
    Slice sa1 = sa.sub(patlen - lms_cnt, salen - (patlen - lms_cnt));

    if (has_duplicated_char) {
      compute_suffix_array_16_1(pat1, sa1);
    } else {
      for (size_t i = 0; i < lms_cnt; ++i) {
        sa1[pat1[i]] = i;
      }
    }
  }

  // move SA1 to SA[0...n1-1]
  for (size_t i = 0; i < lms_cnt; ++i) {
    sa[i] = sa[patlen - lms_cnt + i];
  }

  // put all LMS-suffixes in SA tail
  bool last_scanned_type = STYPE;
  size_t j = 0;
  for (size_t i = pat.size - 1; i-- > 0;) {
    if (pat[i] < pat[i + 1] ||
        (pat[i] == pat[i + 1] && last_scanned_type == STYPE)) {
      last_scanned_type = STYPE;
    } else {
      if (last_scanned_type == STYPE) {
        sa[patlen - 1 - j] = i + 1;
        j += 1;
      }

      last_scanned_type = LTYPE;
    }
  }

  // backward map the LMS-suffixes rank
  for (size_t i = 0; i < lms_cnt; ++i) {
    const size_t relative_rank = sa[i];
    sa[i] = sa[patlen - lms_cnt + relative_rank];
    sa[patlen - lms_cnt + relative_rank] = EMPTY;
  }

  size_t tail = EMPTY;
  size_t rfp = EMPTY;
  for (size_t i = lms_cnt; i-- > 1;) {  // sa[0] 保持原位
    if (pat[sa[i]] != tail) {
      tail = pat[sa[i]];
      rfp = tail;
    }

    sa[rfp] = sa[i];
    if (rfp != i) {
      sa[i] = EMPTY;
    }
    rfp -= 1;
  }
}

// PASS!
void induced_sort(Slice pat, Slice sa) {
  const size_t patlen = pat.size;

  // place L-suff in SA
  // init
  bool last_scanned_type = STYPE;
  for (size_t i = patlen - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == LTYPE) {
      sa[pat[i]] += 1;  // >= EMPTY
      last_scanned_type = LTYPE;
    } else {
      last_scanned_type = STYPE;
    }
  }
  // place
  size_t i = 0;
  while (i < patlen) {
    if (sa[i] < EMPTY && sa[i] > 0) {
      const size_t j = sa[i] - 1;
      bool is_ltype = false;
      if (pat[j] > pat[j + 1]) {
        is_ltype = true;
      } else if (pat[j] == pat[j + 1]) {  // 判断sa[i]是否是L后缀的编号
        const size_t next_i = sa[pat[sa[i]]];
        if (next_i >= MULTI) {
          is_ltype = true;
        } else if (next_i < EMPTY && pat[sa[i]] + 1 < patlen) {
          if (sa[pat[sa[i]] + 1] == EMPTY) {
            is_ltype = true;
          } else if (sa[pat[sa[i]] + 1] < EMPTY) {
            if (pat[sa[pat[sa[i]] + 1]] == pat[sa[i]]) {
              is_ltype = true;
            }
          }
        }
      }

      if (is_ltype) {
        if (sa[pat[j]] == UNIQUE) {
          sa[pat[j]] = j;
        } else if (sa[pat[j]] >= MULTI && sa[pat[j] + 1] == EMPTY) {
          if (sa[pat[j]] - EMPTY > 2) {
            sa[pat[j] + 2] = j;
            sa[pat[j] + 1] = 1;  // set counter
          } else {
            sa[pat[j]] = j;
          }
        } else if (sa[pat[j]] >= MULTI && sa[pat[j] + 1] != EMPTY) {
          const size_t e = pat[j];
          const size_t c = sa[e + 1];
          const size_t lfp = e + c + 2;
          if (c + 2 < sa[pat[j]] - EMPTY) {  // 没到bucket尾部
            sa[lfp] = j;
            sa[e + 1] += 1;  // update counter
          } else {
            for (size_t k = 1; k < c + 1; ++k) {
              sa[e + k - 1] = sa[e + k + 1];
            }
            sa[e + c] = j;
            sa[e + c + 1] = EMPTY;
            if (i >= e + 2 && i <= e + c + 1) {
              i -= 2;
            }
          }
        } else if (sa[pat[j]] < EMPTY) {
          for (size_t k = pat[j]; k < patlen; ++k) {
            if (sa[k] == EMPTY) {
              sa[k] = j;
              break;
            }
          }
        }
      }
    } else if (sa[i] >= MULTI) {
      i += 1;
    }

    i += 1;
  }

  // remove LMS-suff from SA, 一个桶里可能有多个LMS后缀
  last_scanned_type = STYPE;
  for (size_t i = pat.size - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == STYPE) {
      last_scanned_type = STYPE;
    } else {
      if (last_scanned_type == STYPE) {  // pat[i + 1] is LMS type
        if (sa[pat[i + 1]] <= EMPTY) {
          sa[pat[i + 1]] = UNIQUE;
        } else {
          sa[pat[i + 1]] += 1;
        }
      }

      last_scanned_type = LTYPE;
    }
  }
  i = patlen - 1;
  while (i > 0) {
    if (sa[i] > EMPTY) {
      const size_t c = sa[i] - EMPTY;
      for (size_t k = 0; k < c; ++k) {
        sa[i - k] = EMPTY;
      }
      i -= c - 1;
    }

    i -= 1;
  }
  sa[0] = pat.size - 1;

  // place S-suff in SA
  // init
  last_scanned_type = STYPE;
  for (size_t i = patlen - 1; i-- > 0;) {
    if (pat_char_type(pat[i], pat[i + 1], last_scanned_type) == STYPE) {
      if (sa[pat[i]] >= EMPTY) {
        sa[pat[i]] += 1;
      } else {
        sa[pat[i]] = UNIQUE;
      }
      last_scanned_type = STYPE;
    } else {
      last_scanned_type = LTYPE;
    }
  }
  i = patlen - 1;
  while (i > 0) {
    if (sa[i] < EMPTY && sa[i] > 0) {
      const size_t j = sa[i] - 1;
      bool is_stype = false;
      if (pat[j] < pat[j + 1]) {
        is_stype = true;
      } else if (pat[j] == pat[j + 1]) {  // 判断sa[i]是否是S后缀的编号
        const size_t next_i = sa[pat[sa[i]]];
        if (next_i >= MULTI) {
          is_stype = true;
        } else if (next_i < EMPTY && pat[sa[i]] - 1 > 0) {
          if (sa[pat[sa[i]] - 1] == EMPTY) {
            is_stype = true;
          } else if (sa[pat[sa[i]] - 1] < EMPTY) {
            if (pat[sa[pat[sa[i]] - 1]] == pat[sa[i]]) {
              is_stype = true;
            }
          }
        }
      }

      if (is_stype) {
        if (sa[pat[j]] == UNIQUE) {
          sa[pat[j]] = j;
        } else if (sa[pat[j]] >= MULTI && sa[pat[j] - 1] == EMPTY) {
          if (sa[pat[j]] - EMPTY > 2) {
            sa[pat[j] - 2] = j;
            sa[pat[j] - 1] = 1;  // set counter
          } else {
            sa[pat[j]] = j;
          }
        } else if (sa[pat[j]] >= MULTI && sa[pat[j] - 1] != EMPTY) {
          const size_t e = pat[j];
          const size_t c = sa[e - 1];
          const size_t num = sa[pat[j]] - EMPTY;
          if (c + 2 < num) {  // 没到bucket头部
            const size_t rfp = e - c - 2;
            sa[rfp] = j;
            sa[e - 1] += 1;
          } else {
            for (size_t k = 1; k < c + 1; ++k) {
              sa[e - k + 1] = sa[e - k - 1];
            }
            sa[e - c] = j;
            sa[e - c - 1] = EMPTY;
            if (i >= e - num + 1 && i <= e - 2) {
              i += 2;
            }
          }
        } else if (sa[pat[j]] < EMPTY) {
          for (size_t k = pat[j]; k-- > 0;) {
            if (sa[k] == EMPTY) {
              sa[k] = j;
              break;
            }
          }
        }
      }
    } else if (sa[i] >= MULTI) {
      i -= 1;
    }
    i -= 1;
  }
}

void compute_suffix_array_16_1(Slice pat, Slice sa) {
  rename_pat(pat, sa);
  const size_t lms_cnt = sort_lms_char(pat, sa);
  sort_lms_substr(pat, sa);
  const bool has_duplicated_char = construct_pat1(pat, sa, lms_cnt);
  sort_lms_suf(pat, sa, lms_cnt, has_duplicated_char);
  induced_sort(pat, sa);
}

}  // namespace

std::vector<size_t> suffix_array_16(const std::string& bytes) {
  std::vector<size_t> pat;
  pat.reserve(bytes.size() + 1);
  for (unsigned char byte : bytes) pat.push_back(byte);
  pat.push_back(0);
  std::vector<size_t> sa(std::max<size_t>(pat.size(), 256), 0);
  compute_suffix_array_16_1({pat.data(), pat.size()}, {sa.data(), sa.size()});
  return sa;
}

std::string input() {
  std::string line;
  std::getline(std::cin, line);
  size_t first = line.size(), last = first;
  for (size_t i = 0; i < line.size();) {
    const size_t start = i;
    const unsigned char lead = line[i++];
    char c = lead;
    if (!isspace(c)) {
      first = std::min(first, start);
      last = i;
    }
  }
  return line.substr(first, last - first);
}

int main() {
  const std::string pat = input();
  const auto sa_16 = suffix_array_16(pat);
  for (size_t i = 1; i <= pat.size(); ++i)
    std::cout << sa_16[i] + 1 << (i == pat.size() ? '\n' : ' ');
  return 0;
}
