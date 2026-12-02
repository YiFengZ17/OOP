# Assignment 007 支持权重和动态容量的 LRU 缓存

分数 60

作者 OOP Group

单位 浙江大学

## 1. 背景

LRU（Least Recently Used，最近最少使用）是一种常见的缓存淘汰策略：当容量不足时，优先淘汰距离上一次使用时间最久的记录。操作系统页表、数据库缓存、HTTP 缓存等场景都会用到类似思想。

本作业要求实现一个更实用的带权 LRU 缓存。每条记录由键、值和权重组成，权重由调用者指定，可以表示记录占用的字节数或其他资源开销。缓存容量限制的是所有记录的权重之和，因此一次插入、更新或缩容可能连续淘汰多条记录。

成功读取、插入或更新一条记录都算作一次使用，该记录随即成为最近使用的记录。

## 2. 你需要实现的内容

请在 `src/lru_cache.h` 中实现类模板 `LRUCache<Key, Value>`：

```cpp
#include <cstddef>

template <class Key, class Value>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity);

    const Value* get(const Key& key);
    bool put(const Key& key, const Value& value, std::size_t weight);
    bool erase(const Key& key);

    void set_capacity(std::size_t capacity);
    std::size_t capacity() const noexcept;
    std::size_t total_weight() const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;
};
```

## 3. 功能要求

| 接口 | 行为 |
|---|---|
| `LRUCache(capacity)` | 创建空缓存，并设置初始容量。 |
| `get(key)` | 键存在时，返回指向对应值的指针，并将该记录标记为最近使用。键不存在时，返回 `nullptr`，缓存顺序保持原样。 |
| `put(key, value, weight)` | 若 `weight` 为 0 或超过当前容量，返回 `false`，缓存内容、总权重和使用顺序保持原样。否则按下方规则插入或更新记录，成功后返回 `true`。 |
| `erase(key)` | 键存在时，删除该记录、扣除其权重并返回 `true`。键不存在时返回 `false`。其余记录的相对顺序保持原样。 |
| `set_capacity(capacity)` | 设置新的容量。若当前总权重超过新容量，按 LRU 顺序逐条淘汰，直到总权重满足限制。保留记录的相对顺序保持原样。 |
| `capacity()` | 返回当前容量。 |
| `total_weight()` | 返回当前所有记录的权重之和。 |
| `size()` | 返回当前保存的记录数。 |
| `clear()` | 删除所有记录，将记录数和总权重置为 0，保留当前容量。 |

### 插入与更新规则

- **插入新键。** 将新记录标记为最近使用。如果容量不足，从原有记录中按 LRU 顺序逐条淘汰，直到可以容纳新记录。
- **更新已有键。** 用新值和新权重替换原记录，并将该记录标记为最近使用。判断容量时，先从总权重中扣除该记录的旧权重。若仍需腾出空间，从其余记录中按 LRU 顺序逐条淘汰。本次更新的记录必须保留。
- **容量为 0。** 缓存始终为空，所有 `put` 请求均返回 `false`。之后可以通过 `set_capacity` 扩容并重新插入记录。

`get` 返回的指针指向缓存内部的值。调用者应在下一次可能修改缓存的接口前读取该值。

### 操作示例

初始容量为 10。表中的记录按最近使用到最久未使用排列，括号内为权重。

| 操作 | 结果 | 缓存中的记录 | 总权重 |
|---|---|---|---:|
| `put("A", 10, 3)` | 插入 A | A(3) | 3 |
| `put("B", 20, 3)` | 插入 B | B(3), A(3) | 6 |
| `put("C", 30, 3)` | 插入 C | C(3), B(3), A(3) | 9 |
| `get("A")` | 返回指向 10 的指针 | A(3), C(3), B(3) | 9 |
| `put("D", 40, 6)` | 依次淘汰 B、C | D(6), A(3) | 9 |
| `put("A", 11, 5)` | 更新 A，淘汰 D | A(5) | 5 |
| `put("A", 12, 11)` | 返回 `false`，A 的值仍为 11 | A(5) | 5 |
| `set_capacity(4)` | 淘汰 A | 空 | 0 |

## 4. 实现与效率要求

- 可以使用 C++ 标准库，自行选择数据结构和实现方式。`Key` 应支持哈希、相等比较和拷贝构造。`Value` 应支持拷贝构造和拷贝赋值。
- 关于缓存记录数，`get` 和 `erase` 的平均时间复杂度应为 $O(1)$。`put` 和 `set_capacity` 的平均时间复杂度应为 $O(1+k)$，其中 $k$ 是该次操作实际淘汰的记录数。`capacity()`、`total_weight()` 和 `size()` 的时间复杂度应为 $O(1)$。
- 所有公开操作完成后，总权重应等于当前记录的权重之和，且不超过当前容量。容量和权重使用 `std::size_t` 表示，判断剩余容量时应避免整数溢出。
- 可以显式禁用缓存对象的拷贝和移动操作。实现应正确管理资源和对象生命周期。
- **在保证正确性的前提下，请尽量提高运行效率。** 评测将使用统一的操作序列，考查高频读取命中、已有键更新、连续淘汰及容量变化时的运行表现。

### 实现提示

建议使用 `std::list` 保存记录（头部为最近使用，尾部为最久未使用），并使用 `std::unordered_map<Key, std::list<...>::iterator>` 建立键到节点的映射：

- `get`、`erase` 先用哈希表在平均 $O(1)$ 时间内定位，再用 `list` 的 `splice` / `erase` 调整顺序；
- 插入新键时用 `emplace_front` 加入头部；更新已有键时先 `splice` 到头部，再修改值和权重；
- 需要腾出空间时，从 `list::back()` 弹出记录，直到总权重不超过容量。

## 5. 测试

`test/test_student.cpp` 是学生自测样例，覆盖：访问顺序、带权插入与更新、无效权重、动态容量、两种键值类型下的固定随机种子差分测试（不少于 10,000 次操作）等场景。

完成 `src/lru_cache.h` 后，运行：

```bash
make student
```

也可以使用 CMake：

```bash
mkdir -p build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

请确保你的实现能通过 `make student`。你可以在 `test/test_student.cpp` 的基础上补充自己的测试用例。

评分由助教使用统一的评分测试程序完成，学生无需自行运行评分测试。

## 6. 评分标准

| 评分项 | 分值 |
|---|---:|
| 接口行为、带权淘汰、容量调整和边界条件 | 30 |
| 数据结构设计、时间复杂度和运行效率 | 15 |
| 测试覆盖与结果验证 | 10 |
| 代码可读性和注释质量 | 5 |
| **合计** | **60** |

## 7. 提交内容

请将以下文件打包为一个 `.zip` 压缩包：

- `lru_cache.h`，包含 `LRUCache` 类模板的完整实现（对应 `src/lru_cache.h`）。
- `test.cpp`，包含 `main` 函数的测试代码（可使用提供的 `test/test_student.cpp`）。
- `Makefile` 或 `CMakeLists.txt`，用于编译测试程序。

不要提交 `build/` 等编译产物目录。
