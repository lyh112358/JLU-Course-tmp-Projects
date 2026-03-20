# C++ 课程项目集

这是一个高质量的 C++ 代码集合，展示了面向对象编程（OOP）和数据结构（Data Structures）等课程的学习成果中有代表性的部分，供交流参考。

## 目录结构

```
C++-Course-Projects/
├── DataStructures/                    # 数据结构课程项目
│   ├── AVL-Tree/                     # AVL 平衡二叉搜索树
│   ├── Splay-Tree/                   # Splay 伸展树（支持区间操作）
│   ├── MST-Uniqueness/               # 最小生成树唯一性判定
│   ├── Critical-Path/                 # AOE 网关键路径算法
│   ├── Binary-Tree-Reconstruction/    # 二叉树从前序中序重建
│   ├── Tree-Isomorphism/             # 树的同构判定
│   ├── Weighted-Tree-Distance/       # 加权树距离（Bellman-Ford）
│   ├── Forest-Level-Traversal/       # 森林的层次遍历
│   └── Union-Find/                   # 并查集（路径压缩+按秩合并）
│
├── OOP/                              # 面向对象编程课程
│   ├── Polynomial/                   # 多项式类（运算符重载、移动语义）
│   ├── MagicCube/                    # 3D & NxNxN 魔方模拟器
│   ├── LogSystem/                   # 日志系统（过滤器链+输出器链）
│   └── Logarithm/                   # 对数函数实现
│
└── Algorithms/                       # 经典算法
    ├── KMP/                         # KMP 字符串匹配
    ├── Huffman/                     # Huffman 编码（图像压缩）
    ├── Expression/                  # 表达式求值（中缀转后缀）
    ├── Sort-Detection/              # 排序算法判定
    ├── Train-Scheduling/            # 火车调度问题
    ├── Inverse-Pairs/               # 逆序对统计（归并排序）
    └── MinST-Problem/              # 修轻轨问题（最小生成树变种）
```

## 项目亮点

### 数据结构
| 项目 | 亮点 |
|------|------|
| **Splay Tree** | 支持区间反转、区间求和、区间最大值、区间赋值等8种操作，懒标记传播 |
| **AVL Tree** | 完整的平衡 BST 实现，旋转调整、插入删除、第 k 小元素查询 |
| **Critical Path** | AOE 网关键路径，拓扑排序 + 最早/最晚发生时间 |
| **MST Uniqueness** | Kruskal 算法 + 唯一性证明，理解 MST 性质 |
| **Tree Isomorphism** | 获取根节点 + 生成所有叶向根路径 + 排序比较 |
| **Union-Find** | 路径压缩 + 按秩合并优化 |

### 面向对象
| 项目 | 亮点 |
|------|------|
| **Polynomial** | 完整运算符重载、移动语义、拷贝构造、五法则 |
| **MagicCube** | 3D 和 NxNxN 魔方模拟，六面独立旋转，矩阵变换 |
| **LogSystem** | 工厂模式 + 策略模式，过滤器链和输出器链，单例模式 |
| **Logarithm** | 多技巧处理对数计算，收敛性优化 |

### 经典算法
| 项目 | 亮点 |
|------|------|
| **KMP** | 高效字符串匹配，next 数组计算 |
| **Huffman** | 优先级队列实现哈夫曼编码 |
| **Expression** | 中缀转后缀 + 栈计算，含除零检测 |
| **Inverse Pairs** | 归并排序分治思路，统计逆序对 |
| **Sort Detection** | 模拟排序过程，判断算法类型 |

## 编译方式

单文件编译：
```bash
g++ -std=c++17 -o output source.cpp
```

CMake 项目（如 Polynomial）：
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## 涉及主题

- 高级数据结构（AVL、Splay、堆、图）
- 面向对象设计模式
- 算法分析与实现
- 图论算法（最小生成树、最短路径、拓扑排序）
- 字符串算法（KMP、Huffman）
- 经典排序算法
