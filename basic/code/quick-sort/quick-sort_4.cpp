#include <iostream>
#include <random>
#include <utility>
#include <vector>

using namespace std;

// --8<-- [start:sort]
mt19937 rng(random_device{}());

// 模板的 T 参数表示元素的类型，此类型需要定义小于（<）运算
template <typename T>
// arr 为查找范围数组，rk 为需要查找的排名（从 0 开始），len 为数组长度
T find_kth_element(T arr[], int rk, const int len) {
  if (len <= 1) return arr[0];
  // 随机选择基准（pivot）
  const T pivot = arr[uniform_int_distribution<int>(0, len - 1)(rng)];
  // i：当前操作的元素下标
  // arr[0, j)：存储小于 pivot 的元素
  // arr[k, len)：存储大于 pivot 的元素
  int i = 0, j = 0, k = len;
  // 完成一趟三路快排，将序列分为：
  // 小于 pivot 的元素 ｜ 等于 pivot 的元素 ｜ 大于 pivot 的元素
  while (i < k) {
    if (arr[i] < pivot)
      swap(arr[i++], arr[j++]);
    else if (pivot < arr[i])
      swap(arr[i], arr[--k]);
    else
      i++;
  }
  // 根据要找的排名与两条分界线的位置，去不同的区间递归查找升序下标为 k 的数
  // 如果小于 pivot 的元素个数比 k 多，则升序下标为 k 的元素一定是一个小于 pivot
  // 的元素
  if (rk < j) return find_kth_element(arr, rk, j);
  // 否则，如果小于 pivot 和等于 pivot 的元素加起来也没有 k 多，
  // 则升序下标为 k 的元素一定是一个大于 pivot 的元素
  else if (rk >= k)
    return find_kth_element(arr + k, rk - k, len - k);
  // 否则，pivot 就是升序下标为 k 的元素
  return pivot;
}

// --8<-- [end:sort]

int main() {
  int n, k;
  if (!(cin >> n >> k) || n <= 0 || k < 0 || k >= n) return 0;
  vector<int> a(n);
  for (int& x : a) cin >> x;
  cout << find_kth_element(a.data(), k, n) << '\n';
}
