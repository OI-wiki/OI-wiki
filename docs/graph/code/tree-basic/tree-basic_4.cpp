#include <iostream>
#include <vector>
using namespace std;
constexpr int N = 100005;

// --8<-- [start:storage]
int parent[N];
int lch[N], rch[N];
// 也可以用二维数组记录左右子结点
int child[N][2];

// 以二维数组为例，-1 表示没有对应的子结点
void set_children(int u, int left, int right) {
  child[u][0] = left;
  child[u][1] = right;
  for (int v : child[u]) {
    if (v != -1) parent[v] = u;
  }
}

// --8<-- [end:storage]

struct BinaryNode {
  int key, val;
  BinaryNode *left = nullptr, *right = nullptr;
};

using BiTree = BinaryNode;
using TreeNode = BinaryNode;

// --8<-- [start:preorder]
void preorder(BiTree* root) {
  if (root) {
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
  }
}

// --8<-- [end:preorder]
// --8<-- [start:inorder]
void inorder(BiTree* root) {
  if (root) {
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
  }
}

// --8<-- [end:inorder]
// --8<-- [start:postorder]
void postorder(BiTree* root) {
  if (root) {
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
  }
}

// --8<-- [end:postorder]
// --8<-- [start:morris]
void morris(TreeNode* root) {
  TreeNode* cur = root;
  while (cur) {
    if (!cur->left) {
      // 如果当前节点没有左子节点，则输出当前节点的值并进入右子树
      std::cout << cur->val << " ";
      cur = cur->right;
      continue;
    }
    // 找到当前节点的左子树的最右节点
    TreeNode* mostRight = cur->left;
    while (mostRight->right && mostRight->right != cur) {
      mostRight = mostRight->right;
    }
    if (!mostRight->right) {
      // 如果最右节点的right指针为空，将其指向当前节点，并进入左子树
      mostRight->right = cur;
      cur = cur->left;
    } else {
      // 如果最右节点的right指针指向当前节点，说明左子树已经遍历完毕，输出当前节点的值并进入右子树
      mostRight->right = nullptr;
      std::cout << cur->val << " ";
      cur = cur->right;
    }
  }
}

// --8<-- [end:morris]

int main() {
  int n;
  cin >> n;
  vector<BinaryNode> nodes(n);
  for (int i = 0; i < n; ++i) {
    cin >> nodes[i].key >> lch[i] >> rch[i];
    nodes[i].val = nodes[i].key;
    parent[i] = -1;
  }
  for (int i = 0; i < n; ++i) {
    set_children(i, lch[i], rch[i]);
    if (child[i][0] != -1) nodes[i].left = &nodes[child[i][0]];
    if (child[i][1] != -1) nodes[i].right = &nodes[child[i][1]];
  }
  BinaryNode* root = nullptr;
  for (int i = 0; i < n; ++i)
    if (parent[i] == -1) root = &nodes[i];
  preorder(root);
  cout << '\n';
  inorder(root);
  cout << '\n';
  postorder(root);
  cout << '\n';
  morris(root);
  cout << '\n';
}
