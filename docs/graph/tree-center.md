author: littleparrot12345

## 定义

在树中，如果节点 $x$ 作为根节点时，从 $x$ 出发的最长链最短，那么称 $x$ 为这棵树的中心，这条最长链的长度称为树的 **半径**．下文假设边权均为正，无权树的每条边视为长度为 $1$ 的边．

## 性质

-   树的中心不一定唯一，但最多有 $2$ 个，且这两个中心是相邻的．
-   树的中心一定位于树的直径上．
-   树上所有点到其最远点的路径一定交会于树的中心．
-   当树的中心为根节点时，其到达直径端点的两条链分别为最长链和次长链．
-   用一条边将两棵树合并时，连接两棵树的中心可以使新树的直径最小．
-   设树的直径长度为 $D$，则无权树的半径为 $\lceil D/2 \rceil$．对于带权树，中心是距离直径中点最近的节点．中点可能落在一条边的内部，此时半径大于 $D/2$．

???+ note "直径中点与树的半径"
    取一条直径 $AB$，记其中点为 $M$．对任意节点 $u$，从 $u$ 到 $A$ 和 $B$ 的两条路径中至少有一条经过 $M$，所以 $d(u,M)+D/2 \le D$，即 $d(u,M) \le D/2$．
    
    因此，对任意节点 $x$，都有 $d(x,u) \le d(x,M)+d(M,u) \le d(x,M)+D/2$．当 $u$ 取直径的某个端点时可以取到等号．所以从 $x$ 出发的最长链长为 $d(x,M)+D/2$，取离 $M$ 最近的节点作为根即可使它最短．

## 求法

寻找一个点 $x$，使其作为根节点时，最长链的长度最短．

### 具体步骤

1.  维护 $len1_x$，表示节点 $x$ 子树内的最长链．
2.  维护 $len2_x$，表示不与 $len1_x$ 重叠的最长链．
3.  维护 $up_x$，表示节点 $x$ 子树外的最长链，该链必定经过 $x$ 的父节点．
4.  找到点 $x$ 使得 $\max(len1_x, up_x)$ 最小，那么 $x$ 即为树的中心．

???+ note "参考代码"
    ```cpp
    --8<-- "docs/graph/code/tree-center/tree-center_1.cpp:core"
    ```

### 示例

假设我们有一棵树，如下所示：

```text
           A
          / \
         B   C
        / \   \
       D   E   F
```

-   树的直径为 $D \rightarrow B \rightarrow A \rightarrow C \rightarrow F$．直径长度为 $4$．
-   树的中心为节点 $A$，因为从 $A$ 出发的最长链（到 $D$ 或 $F$）均为 $2$．
-   如果将 $B$ 或 $C$ 作为树的根，则从这些节点出发的最长链将增加，因此它们不是树的中心．

### 时间复杂度

上述算法的时间复杂度为 $O(n)$，其中 $n$ 是树中节点的数量．

## 参考

-   [TutorialsPoint: Centers of a Tree](https://www.tutorialspoint.com/centers-of-a-tree)
-   [ProofWiki: Definition of Center of Tree](https://proofwiki.org/wiki/Definition:Center_of_Tree)
-   [Wikipedia: Tree (graph theory)](https://en.wikipedia.org/wiki/Tree_%28graph_theory%29#Properties)
