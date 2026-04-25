//
// Created by HP on 2025/12/27.
//

#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <vector>
#include <functional>
#include <algorithm>
#include <stdexcept>




// 通用优先级队列（堆实现）
// ElemType: 元素类型
// STL: 底层存储容器（默认vector，需支持push_back/pop_back/[]/size/empty）
// Compare: 比较器（默认less<ElemType>，实现大顶堆；greater则为小顶堆）
template <typename ElemType,
        typename STL = std::vector<ElemType>,
        typename Compare = std::less<ElemType>>
class PriorityQueue {
private:
    STL heap;          // 底层存储容器（堆的物理结构）
    Compare cmp;       // 比较器（决定堆的类型：大顶/小顶）

    // 向上调整（插入元素后，维护堆性质）
    void up(int idx) {
        // idx为当前元素下标，从0开始
        while (idx > 0) {
            int parent = (idx - 1) / 2;  // 父节点下标
            // 若父节点不满足比较规则，则交换并继续向上
            if (cmp(heap[parent], heap[idx])) {
                std::swap(heap[parent], heap[idx]);
                idx = parent;
            } else {
                break;  // 堆性质已满足，退出
            }
        }
    }

    // 向下调整（删除堆顶后，维护堆性质）
    void down(int idx) {
        int size = heap.size();
        while (true) {
            int left = 2 * idx + 1;   // 左子节点
            int right = 2 * idx + 2;  // 右子节点
            int target = idx;         // 记录需要交换的节点（初始为自身）

            // 找到子节点中满足比较规则的最大/最小节点
            if (left < size && cmp(heap[target], heap[left])) {
                target = left;
            }
            if (right < size && cmp(heap[target], heap[right])) {
                target = right;
            }

            // 若目标节点不是自身，交换并继续向下
            if (target != idx) {
                std::swap(heap[idx], heap[target]);
                idx = target;
            } else {
                break;  // 堆性质已满足，退出
            }
        }
    }

public:
    // 默认构造函数
    PriorityQueue() = default;

    // 禁用拷贝（如需拷贝可自行实现深拷贝）
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    // 移动构造/赋值（提高性能）
    PriorityQueue(PriorityQueue&&) = default;
    PriorityQueue& operator=(PriorityQueue&&) = default;

    // 析构函数（依赖容器自身的析构）
    ~PriorityQueue() = default;

    /**
     * @brief 插入元素到优先级队列
     * @param val 待插入的元素
     */
    void push(const ElemType& val) {
        heap.push_back(val);          // 插入到容器尾部
        up(heap.size() - 1);          // 向上调整，维护堆性质
    }

    // 移动版本push（优化右值引用）
    void push(ElemType&& val) {
        heap.push_back(std::move(val));
        up(heap.size() - 1);
    }

    /**
     * @brief 弹出堆顶元素（优先级最高的元素）
     * @throw out_of_range 队列为空时抛出
     */
    void pop() {
        if (empty()) {
            throw std::out_of_range("PriorityQueue::pop: queue is empty");
        }
        // 堆顶与最后一个元素交换，删除最后一个元素
        std::swap(heap[0], heap.back());
        heap.pop_back();
        // 向下调整堆顶，维护堆性质
        if (!empty()) {
            down(0);
        }
    }

    /**
     * @brief 获取堆顶元素（不弹出）
     * @return 堆顶元素的引用
     * @throw out_of_range 队列为空时抛出
     */
    ElemType& top() {
        if (empty()) {
            throw std::out_of_range("PriorityQueue::top: queue is empty");
        }
        return heap[0];
    }

    // const版本top
    const ElemType& top() const {
        if (empty()) {
            throw std::out_of_range("PriorityQueue::top: queue is empty");
        }
        return heap[0];
    }

    /**
     * @brief 判断队列是否为空
     * @return 空返回true，否则false
     */
    bool empty() const noexcept {
        return heap.empty();
    }

    /**
     * @brief 获取队列中元素个数
     * @return 元素个数
     */
    size_t size() const noexcept {
        return heap.size();
    }

    /**
     * @brief 清空队列
     */
    void clear() noexcept {
        heap.clear();
    }
};

#endif //PRIORITYQUEUE_H
