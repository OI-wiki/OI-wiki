本页面将简要介绍链表．

## 引入

链表是一种存储数据的结构，用指针将元素连接成链．它的特点是插入与删除数据十分方便，但寻找与读取数据的表现欠佳．

## 与数组的区别

链表和数组都可用于存储数据．与链表不同，数组将所有元素依次存储．不同的存储结构各有优势：

链表因其链状的结构，能方便地删除、插入数据，操作次数是 $O(1)$．但也因为这样，寻找、读取数据的效率不如数组高，随机访问数据的操作次数是 $O(n)$．

数组可以方便地寻找并读取数据，在随机访问中操作次数是 $O(1)$．但删除、插入的操作次数是 $O(n)$ 次．

## 构建链表

???+ tip "Tip"
    构建链表时，使用指针的部分比较抽象，光靠文字描述和代码可能难以理解，建议配合作图来理解．

### 单向链表

单向链表中包含数据域和指针域，其中数据域用于存放数据，指针域用来连接当前结点和下一节点．

![](images/list.svg)

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_1.cpp:example103"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_1.py:example104"
        ```

### 双向链表

双向链表中同样有数据域和指针域．不同之处在于，指针域有左右（或上一个、下一个）之分，用来连接上一个结点、当前结点、下一个结点．

![](images/double-list.svg)

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_2.cpp:example105"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_2.py:example106"
        ```

## 向链表中插入（写入）数据

### 单向链表

流程大致如下：

1.  初始化待插入的数据 `node`；
2.  将 `node` 的 `next` 指针指向 `p` 的下一个结点；
3.  将 `p` 的 `next` 指针指向 `node`．

具体过程可参考下图：

1.  ![](./images/list-insert-1.svg)
2.  ![](./images/list-insert-2.svg)
3.  ![](./images/list-insert-3.svg)

代码实现如下：

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_1.cpp:example107"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_1.py:example108"
        ```

### 单向循环链表

将链表的头尾连接起来，链表就变成了循环链表．向空表插入第一个结点时，需要更新头指针 `p`．
大致流程如下：

1.  初始化待插入的数据 `node`；
2.  若链表为空，令 `node` 的 `next` 指针指向自身，令 `p` 指向 `node`，插入结束；
3.  否则，将 `node` 的 `next` 指针指向 `p` 的下一个结点；
4.  将 `p` 的 `next` 指针指向 `node`．

具体过程可参考下图：

1.  ![](./images/list-insert-cyclic-1.svg)
2.  ![](./images/list-insert-cyclic-2.svg)
3.  ![](./images/list-insert-cyclic-3.svg)

代码实现如下：

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_3.cpp:example109"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_3.py:example110"
        ```

### 双向循环链表

在向双向循环链表插入数据时，除了要判断给定链表是否为空外，还要同时修改左、右两个指针．

大致流程如下：

1.  初始化待插入的数据 `node`；
2.  若链表为空，令 `node` 的 `left` 和 `right` 指针都指向自身，令 `p` 指向 `node`，插入结束；
3.  否则，将 `node` 的 `left` 指针指向 `p`；
4.  将 `node` 的 `right` 指针指向 `p` 的右结点；
5.  将 `p` 右结点的 `left` 指针指向 `node`；
6.  将 `p` 的 `right` 指针指向 `node`．

代码实现如下：

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_2.cpp:example111"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_2.py:example112"
        ```

## 从链表中删除数据

### 单向（循环）链表

若 `p` 是单向循环链表中唯一的结点，它的后继就是自身．此时删除该结点，将头指针置空即可．

若 `p` 是非循环单向链表的尾结点，它没有后继．删除它时要将指向它的链接置空．

若 `p` 有一个不同于自身的后继，可以用后继的值覆盖 `p`，再删除后继：

1.  将 `p` 下一个结点的值赋给 `p`，以抹掉 `p->value`；
2.  新建一个临时指针 `t` 存放 `p->next` 的地址；
3.  将 `p` 的 `next` 指针指向 `p` 的下下个结点，以抹掉 `p->next`；
4.  删除 `t`．此时虽然原结点 `p` 的地址还在使用，删除的是原结点 `p->next` 的地址，但 `p` 的数据被 `p->next` 覆盖，`p` 名存实亡．

具体过程可参考下图：

1.  ![](./images/list-delete-1.svg)
2.  ![](./images/list-delete-2.svg)
3.  ![](./images/list-delete-3.svg)

代码实现如下：

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_1.cpp:example113"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_1.py:example114"
        ```

### 双向循环链表

若 `p` 是唯一的结点，它的左右指针都指向自身．删除该结点后将头指针置空，操作结束．有多个结点时，按以下步骤删除：

1.  将 `p` 左结点的右指针指向 `p` 的右节点；
2.  将 `p` 右结点的左指针指向 `p` 的左节点；
3.  新建一个临时指针 `t` 存放 `p` 的地址；
4.  将 `p` 的右节点地址赋给 `p`，以避免 `p` 变成悬垂指针；
5.  删除 `t`．

代码实现如下：

???+ note "实现"
    === "C++"
        ```cpp
        --8<-- "docs/ds/code/linked-list/linked-list_2.cpp:example115"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/ds/code/linked-list/linked-list_2.py:example116"
        ```

## 技巧

### 异或链表

异或链表（XOR Linked List）本质上还是 **双向链表**，但它利用按位异或的值，仅使用一个指针的内存大小便可以实现双向链表的功能．

我们在结构 `Node` 中定义 `lr = left ^ right`，即前后两个元素地址的 **按位异或值**．正向遍历时用前一个元素的地址异或当前节点的 `lr` 可得到后一个元素的地址，反向遍历时用后一个元素的地址异或当前节点的 `lr` 又可得到前一个元素的地址．这样一来，便可以用一半的内存实现双向链表同样的功能．
