//
// Created by HP on 2025/12/27.
//

#ifndef 大二期末_STL_H
#define 大二期末_STL_H
#include <stdexcept>
#include <string>
#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

// 定义默认最大容量（解决MAX_SIZE未定义问题）
const int MAX_SIZE = 100;

template <typename ElemType>
class SeqList {
private:
    ElemType* elem;  // 动态数组存储元素
    int length;      // 当前表长
    int max_size;    // 最大容量

public:
    // 构造函数（默认容量/自定义容量）
    SeqList(int size = MAX_SIZE) {
        if (size <= 0) {
            throw invalid_argument("Size must be positive");
        }
        max_size = size;
        elem = new ElemType[max_size];  // 动态分配内存
        length = 0;
    }

    // 拷贝构造函数（深拷贝，避免浅拷贝问题）
    SeqList(const SeqList& other) {
        max_size = other.max_size;
        length = other.length;
        elem = new ElemType[max_size];
        // 逐元素拷贝
        for (int i = 0; i < length; i++) {
            elem[i] = other.elem[i];
        }
    }

    // 赋值运算符重载（深拷贝）
    SeqList& operator=(const SeqList& other) {
        if (this == &other) {  // 防止自赋值
            return *this;
        }

        // 释放当前对象的内存
        delete[] elem;

        // 深拷贝其他对象的内容
        max_size = other.max_size;
        length = other.length;
        elem = new ElemType[max_size];
        for (int i = 0; i < length; i++) {
            elem[i] = other.elem[i];
        }

        return *this;
    }

    // 析构函数（释放动态内存）
    ~SeqList() {
        delete[] elem;
        elem = nullptr;  // 避免野指针
    }

    // 获取表长
    int getLength() const {
        return length;
    }

    // 按位查找（i从1开始）
    ElemType getElem(int i) const {
        if (i < 1 || i > length) {
            throw out_of_range("Index out of range (getElem)");
        }
        return elem[i - 1];
    }

    // 按值查找（返回位置，找不到返回0）
    int locateElem(ElemType e) const {
        for (int i = 0; i < length; i++) {
            if (elem[i] == e) {
                return i + 1;  // 位置从1开始
            }
        }
        return 0;  // 未找到
    }

    // 插入元素到第i位（核心修正：实现后移逻辑）
    void insertElem(int i, ElemType e) {
        // 插入位置范围：1 <= i <= length+1（支持表尾插入）
        if (i < 1 || i > length + 1) {
            throw out_of_range("Index out of range (insertElem)");
        }
        // 判断表是否已满
        if (isFull()) {
            throw overflow_error("List is full (insertElem)");
        }

        // 从后往前移动元素，腾出第i位的位置
        for (int j = length; j >= i; j--) {
            elem[j] = elem[j - 1];
        }
        elem[i - 1] = e;  // 插入新元素
        length++;         // 表长+1
    }

    // 追加元素到表尾
    void appendElem(ElemType e) {
        if (isFull()) {
            throw overflow_error("List is full (appendElem)");
        }
        elem[length++] = e;
    }

    // 删除第i位元素
    void deleteElem(int i) {
        if (i < 1 || i > length) {
            throw out_of_range("Index out of range (deleteElem)");
        }

        // 从i位置开始，后续元素前移
        for (int j = i; j < length; j++) {
            elem[j - 1] = elem[j];
        }
        length--;  // 表长-1
    }

    // 判断是否为空表
    bool isEmpty() const {
        return length == 0;
    }

    // 判断是否满表
    bool isFull() const {
        return length == max_size;
    }

    // 遍历打印顺序表（方便测试）
    void printList() const {
        if (isEmpty()) {
            cout << "SeqList is empty" << endl;
            return;
        }
        cout << "SeqList elements: ";
        for (int i = 0; i < length; i++) {
            cout << elem[i] << " ";
        }
        cout << endl;
    }
};

// 单链表类（带头结点，非循环）
template <typename ElemType>
class LinkList {
private:
    // 单链表结点结构体（内部嵌套）
    struct LNode {
        ElemType data;   // 数据域
        LNode* next;     // 后继指针
        // 结点构造函数（默认值更安全）
        LNode(ElemType val = ElemType(), LNode* nxt = nullptr)
                : data(val), next(nxt) {}
    };

    LNode* head;   // 头结点指针（固定指向头结点，不存储数据）
    int length;    // 表长（直接维护，避免遍历）

public:
    // 构造函数：初始化空链表（带头结点）
    LinkList() {
        head = new LNode();  // 创建头结点
        length = 0;          // 空链表长度为0
    }

    // 析构函数：销毁所有结点（包括头结点）
    ~LinkList() {
        LNode* p = head;
        while (p != nullptr) {
            LNode* temp = p;
            p = p->next;
            delete temp;  // 释放当前结点
        }
        head = nullptr;  // 避免野指针
        length = 0;
    }

    // ========== 核心接口 ==========
    // 获取表长
    int getLength() const {
        return length;
    }

    // 按位查找（i从1开始），返回对应元素值
    // 异常：索引越界时抛出out_of_range
    ElemType getElem(int i) const {
        if (i < 1 || i > length) {
            throw out_of_range("LinkList::getElem: 索引越界，合法范围[1, " + to_string(length) + "]");
        }
        LNode* p = head->next;  // 从第一个数据结点开始
        for (int j = 1; j < i; j++) {  // 遍历到第i个结点
            p = p->next;
        }
        return p->data;
    }

    // 按值查找，返回第一个匹配元素的位置（i从1开始），未找到返回0
    int locateElem(const ElemType& e) const {
        LNode* p = head->next;
        int pos = 1;
        while (p != nullptr) {
            if (p->data == e) {
                return pos;  // 找到，返回位置
            }
            p = p->next;
            pos++;
        }
        return 0;  // 未找到
    }

    // 插入元素到第i位（i从1开始，支持表尾插入）
    // 异常：索引越界时抛出out_of_range
    void insertElem(int i, const ElemType& e) {
        if (i < 1 || i > length + 1) {
            throw out_of_range("LinkList::insertElem: 插入位置越界，合法范围[1, " + to_string(length + 1) + "]");
        }
        // 找到第i-1个结点（前驱结点）
        LNode* p = head;
        for (int j = 1; j < i; j++) {
            p = p->next;
        }
        // 创建新结点，插入到p之后
        LNode* newNode = new LNode(e, p->next);
        p->next = newNode;
        length++;  // 表长+1
    }

    // 尾插法添加元素（简化接口）
    void appendElem(const ElemType& e) {
        insertElem(length + 1, e);  // 复用插入逻辑，避免重复代码
    }

    // 删除第i位元素，返回被删除的元素值
    // 异常：索引越界时抛出out_of_range
    ElemType deleteElem(int i) {
        if (i < 1 || i > length) {
            throw out_of_range("LinkList::deleteElem: 删除位置越界，合法范围[1, " + to_string(length) + "]");
        }
        // 找到第i-1个结点（前驱结点）
        LNode* p = head;
        for (int j = 1; j < i; j++) {
            p = p->next;
        }
        LNode* temp = p->next;    // 待删除结点
        ElemType deletedVal = temp->data;  // 保存被删除值
        p->next = temp->next;     // 断开链表
        delete temp;              // 释放内存
        length--;                 // 表长-1
        return deletedVal;        // 返回被删除值
    }

    // 判断链表是否为空
    bool isEmpty() const {
        return length == 0;
    }

    // ========== 扩展接口 ==========
    // 头插法建表（数组元素逆序插入）
    void createListHead(const ElemType arr[], int n) {
        if (n < 0) {
            throw invalid_argument("LinkList::createListHead: 数组长度不能为负数");
        }
        // 先清空原有链表（可选，根据需求）
        while (!isEmpty()) {
            deleteElem(1);
        }
        for (int i = 0; i < n; i++) {
            insertElem(1, arr[i]);  // 每次插入到第1位
        }
    }

    // 尾插法建表（数组元素顺序插入）
    void createListTail(const ElemType arr[], int n) {
        if (n < 0) {
            throw invalid_argument("LinkList::createListTail: 数组长度不能为负数");
        }
        // 先清空原有链表（可选）
        while (!isEmpty()) {
            deleteElem(1);
        }
        for (int i = 0; i < n; i++) {
            appendElem(arr[i]);  // 每次插入到表尾
        }
    }

    // 打印链表（调试用）
    void printList() const {
        if (isEmpty()) {
            cout << "LinkList is empty" << endl;
            return;
        }
        LNode* p = head->next;
        cout << "LinkList: ";
        while (p != nullptr) {
            cout << p->data << " -> ";
            p = p->next;
        }
        cout << "nullptr (length: " << length << ")" << endl;
    }
};

// 双向循环链表类（带头结点，循环设计）
template <typename ElemType>
class DuLinkList {
private:
    // 双向链表结点结构体
    struct DulNode {
        ElemType data;    // 数据域
        DulNode* prior;   // 前驱指针
        DulNode* next;    // 后继指针
        // 结点构造函数
        DulNode(ElemType val = ElemType(), DulNode* pre = nullptr, DulNode* nxt = nullptr)
                : data(val), prior(pre), next(nxt) {}
    };

    DulNode* head;  // 头结点指针（循环链表的固定头）
    int length;     // 表长

public:
    // 构造函数：初始化双向循环空链表
    DuLinkList() {
        head = new DulNode();        // 创建头结点
        head->prior = head;          // 前驱指向自身（循环）
        head->next = head;           // 后继指向自身（循环）
        length = 0;                  // 空链表长度为0
    }

    // 析构函数：销毁所有结点
    ~DuLinkList() {
        if (isEmpty()) {
            delete head;
            head = nullptr;
            return;
        }
        DulNode* p = head->next;     // 从第一个数据结点开始
        while (p != head) {          // 循环终止条件：回到头结点
            DulNode* temp = p;
            p = p->next;
            delete temp;
        }
        delete head;                 // 释放头结点
        head = nullptr;
        length = 0;
    }

    // ========== 核心接口 ==========
    // 获取表长
    int getLength() const {
        return length;
    }

    // 按位查找（i从1开始），返回对应元素值
    ElemType getElem(int i) const {
        if (i < 1 || i > length) {
            throw out_of_range("DuLinkList::getElem: 索引越界，合法范围[1, " + to_string(length) + "]");
        }
        DulNode* p = head->next;     // 第一个数据结点
        for (int j = 1; j < i; j++) {
            p = p->next;
        }
        return p->data;
    }

    // 按值查找，返回第一个匹配元素的位置，未找到返回0
    int locateElem(const ElemType& e) const {
        if (isEmpty()) return 0;
        DulNode* p = head->next;
        int pos = 1;
        while (p != head) {          // 遍历到循环头结束
            if (p->data == e) {
                return pos;
            }
            p = p->next;
            pos++;
        }
        return 0;
    }

    // 插入元素到第i位（i从1开始）
    void insertElem(int i, const ElemType& e) {
        if (i < 1 || i > length + 1) {
            throw out_of_range("DuLinkList::insertElem: 插入位置越界，合法范围[1, " + to_string(length + 1) + "]");
        }
        // 找到第i-1个结点（前驱结点）
        DulNode* p = head;
        for (int j = 1; j < i; j++) {
            p = p->next;
        }
        // 创建新结点，调整前驱后继指针
        DulNode* newNode = new DulNode(e, p, p->next);
        p->next->prior = newNode;    // 原后继的前驱指向新结点
        p->next = newNode;           // 前驱的后继指向新结点
        length++;                    // 表长+1
    }

    // 删除第i位元素，返回被删除的元素值
    ElemType deleteElem(int i) {
        if (i < 1 || i > length) {
            throw out_of_range("DuLinkList::deleteElem: 删除位置越界，合法范围[1, " + to_string(length) + "]");
        }
        // 找到第i个结点
        DulNode* p = head->next;
        for (int j = 1; j < i; j++) {
            p = p->next;
        }
        ElemType deletedVal = p->data;  // 保存被删除值
        // 调整前驱后继指针
        p->prior->next = p->next;
        p->next->prior = p->prior;
        delete p;                       // 释放内存
        length--;                       // 表长-1
        return deletedVal;              // 返回被删除值
    }

    // 判断链表是否为空
    bool isEmpty() const {
        return length == 0;
    }

    // 打印链表（调试用）
    void printList() const {
        if (isEmpty()) {
            cout << "DuLinkList is empty" << endl;
            return;
        }
        DulNode* p = head->next;
        cout << "DuLinkList: ";
        while (p != head) {
            cout << p->data << " <-> ";
            p = p->next;
        }
        cout << "head (length: " << length << ")" << endl;
    }
};

template <typename ElemType>
class SeqStack {
private:
    static const int MAX_STACK_SIZE = 100;  // 栈的最大容量
    ElemType stack_array[MAX_STACK_SIZE];  // 存储栈元素的数组
    int top;                               // 栈顶指针（top=-1 表示空栈）

public:
    // 构造函数（初始化空栈）
    SeqStack() : top(-1) {}

    // 核心接口
    bool isEmpty() const {
        return top == -1;
    }                  // 判断栈是否为空
    bool isFull() const {
        return top == MAX_STACK_SIZE - 1;
    }                  // 判断栈是否满
    void push(ElemType e) {
        if (isFull()) {
            throw overflow_error("SeqStack::push: 栈已满，无法压栈");
        }
        stack_array[++top] = e;
    }                 // 入栈（压栈）
    ElemType pop() {
        if (isEmpty()) {
            throw underflow_error("SeqStack::pop: 栈为空，无法弹栈");
        }
        return stack_array[top--];
    }                 // 出栈（弹栈）
    ElemType getTop() const {
        if (isEmpty()) {
            throw underflow_error("SeqStack::getTop: 栈为空，无法获取栈顶元素");
        }
        return stack_array[top];
    }                 // 获取栈顶元素（不弹出）
    int getLength() const {
        return top + 1;
    }                 // 获取栈中元素个数
};

template <typename ElemType>
class LinkStack {
private:
    // 链栈结点（内部嵌套类）
    struct StackNode {
        ElemType data;
        StackNode* next;
        // 结点构造函数
        StackNode(ElemType val = 0, StackNode* nxt = nullptr)
                : data(val), next(nxt) {}
    };

    StackNode* top;  // 栈顶指针（兼作头指针，无额外头结点）
    int length;      // 栈长（直接维护，避免遍历）

public:
    // 构造函数（初始化空栈）
    LinkStack() : top(nullptr), length(0) {}

    // 析构函数（释放所有结点）
    ~LinkStack() {
        while (top != nullptr) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    // 核心接口
    bool isEmpty() const {
        return top == nullptr;
    }                  // 判断栈是否为空
    void push(ElemType e) {
        top = new StackNode(e, top);
        length++;
    }                  // 入栈
    ElemType pop() {
        if (isEmpty()) {
            throw underflow_error("LinkStack::pop: 栈为空，无法弹栈");
        }
        ElemType poppedVal = top->data;
        StackNode* temp = top;
        top = top->next;
        delete temp;
        length--;
        return poppedVal;
    }                 // 出栈
    ElemType getTop() const {
        if (isEmpty()) {
            throw underflow_error("LinkStack::getTop: 栈为空，无法获取栈顶元素");
        }
        return top->data;
    }                 // 获取栈顶元素（不弹出）
    int getLength() const {
        return length;
    }                 // 获取栈长
};

template <typename ElemType>
class CircularQueue {
private:
    static const int MAX_QUEUE_SIZE = 100;  // 队列的最大容量
    ElemType queue_array[MAX_QUEUE_SIZE];  // 存储队列元素的数组
    int front;                             // 队首指针（指向队首元素前一个位置）
    int rear;                              // 队尾指针（指向队尾元素）

public:
    // 构造函数（初始化空队列）
    CircularQueue() : front(0), rear(0) {}

    // 核心接口
    bool isEmpty() const {
        return front == rear;
    }                  // 判断队列是否为空（front == rear）
    bool isFull() const {
        return (rear + 1) % MAX_QUEUE_SIZE == front;
    }                  // 判断队列是否满（(rear+1)%MAX_QUEUE_SIZE == front）
    void enQueue(ElemType e) {
        if (isFull()) {
            throw overflow_error("CircularQueue::enQueue: 队列已满，无法入队");
        }
        rear = (rear + 1) % MAX_QUEUE_SIZE;
        queue_array[rear] = e;
    }               // 入队（队尾插入）
    ElemType deQueue() {
        if (isEmpty()) {
            throw underflow_error("CircularQueue::deQueue: 队列为空，无法出队");
        }
        ElemType dequeuedVal = queue_array[(front + 1)%MAX_QUEUE_SIZE];
        front = (front + 1) % MAX_QUEUE_SIZE;
        return dequeuedVal;
    }              // 出队（队首删除）
    ElemType getHead() const {
        if (isEmpty()) {
            throw underflow_error("CircularQueue::getHead: 队列为空，无法获取队首元素");
        }
        // 修正：直接返回，无需临时变量e
        return queue_array[(front + 1) % MAX_QUEUE_SIZE];
    }       // 获取队首元素（不删除）
    int getLength() const {
        return (rear - front + MAX_QUEUE_SIZE) % MAX_QUEUE_SIZE;
    }                 // 获取队列长度
};

template <typename ElemType>
class LinkQueue {
private:
    // 链队列结点（内部嵌套类）
    struct QNode {
        ElemType data;
        QNode* next;
        // 结点构造函数
        QNode(ElemType val = 0, QNode* nxt = nullptr)
                : data(val), next(nxt) {}
    };

    QNode* front;  // 队首指针（指向头结点）
    QNode* rear;   // 队尾指针（指向队尾元素）
    int length;    // 队列长度

public:
    // 构造函数（初始化空队列，创建头结点）
    LinkQueue() {
        front = rear = new QNode();
        front->next = nullptr;
        length = 0;
    }

    // 析构函数（释放所有结点）
    ~LinkQueue() {
        while (front != nullptr) {
            QNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    // 核心接口
    bool isEmpty() const {
        return front == rear;
    }                 // 判断队列是否为空
    void enQueue(ElemType e) {
        rear->next = new QNode(e);
        rear = rear->next;
        length++;
    }               // 入队
    ElemType deQueue() {
        if (isEmpty()) {
            throw underflow_error("LinkQueue::deQueue: 队列为空，无法出队");
        }
        ElemType dequeuedVal = front->next->data;
        QNode* temp = front->next;
        front->next = temp->next;
        if (rear == temp) {
            rear = front;
        }
        delete temp;
        length--;
        return dequeuedVal;
    }             // 出队
    ElemType getHead() const {
        if (isEmpty()) {
            throw underflow_error("LinkQueue::getHead: 队列为空，无法获取队首元素");
        }
        return front->next->data;
    }        // 获取队首元素
    int getLength() const {
        return length;
    }                 // 获取队列长度
};

const int MAX_STRLEN = 100;  // 定义最大串长（可根据需要调整）
class FixedString {
private:
    char str[MAX_STRLEN];  // 存储串的字符数组
    int length;                // 串的实际长度（不含结束符）

public:
    // 构造函数（初始化空串）
    FixedString() : length(0) { str[0] = '\0'; }

    // 核心接口
    bool isEmpty() const {
        return length == 0;
    }                                  // 判断串是否为空
    int getLength() const {
        return length;
    }                                 // 获取串长
    int strAssign(const char* chars) {
        if (strlen(chars) >= MAX_STRLEN) {
            throw invalid_argument("FixedString::strAssign: 输入字符串长度超过最大限制");
        }
        strcpy(str, chars);
        length = strlen(chars);
        return length;
    }                        // 赋值（chars为字符串常量）
    void strConcat(const FixedString& s) {
        if (length + s.getLength() >= MAX_STRLEN) {
            throw overflow_error("FixedString::strConcat: 连接后字符串长度超过最大限制");
        }
        strcat(str, s.str);
        length += s.getLength();
    }                   // 串连接（将s连接到当前串末尾）
    FixedString subString(int pos, int len) const {
        if (pos < 0 || pos >= length || len < 0 || pos + len > length) {
            throw invalid_argument("FixedString::subString: 子串位置或长度无效");
        }
        FixedString sub;
        strncpy(sub.str, str + pos, len);
        sub.length = len;
        sub.str[len] = '\0';
        return sub;
    } // 求子串（从pos位置取len个字符）
    int index(const FixedString& pattern) const {
        if (pattern.isEmpty()) {
            throw invalid_argument("FixedString::index: 模式串为空");
        }
        for (int i = 0; i <= length - pattern.length; ++i) {
            if (strncmp(str + i, pattern.str, pattern.length) == 0) {
                return i;
            }
        }
        return -1;
    }           // 模式匹配（朴素BF算法）
    void clear() {
        length = 0;
        str[0] = '\0';
    }                                          // 清空串
};

class HeapString {
private:
    char* ch;  // 动态分配的字符数组指针
    int length;    // 串的实际长度

public:
    // 构造函数（初始化空串）
    HeapString() : ch(nullptr), length(0) {}

    // 析构函数（释放动态内存）
    ~HeapString() {
        if (ch != nullptr) {
            delete[] ch;
            ch = nullptr;
        }
    }

    // 核心接口
    bool isEmpty() const {
        return length == 0;
    }                                  // 判断串是否为空
    int getLength() const {
        return length;
    }

    char* getCh() const { return ch; }  // 获取字符数组指针

// 获取串长
    void strAssign(const char* chars) {
        if (ch != nullptr) {
            delete[] ch;
        }
        length = strlen(chars);
        ch = new char[length + 1];
        strcpy(ch, chars);
    }                  // 赋值（动态分配内存）
    void strConcat(const HeapString& s) {
        if (ch == nullptr) {
            ch = new char[length + 1];
            strcpy(ch, s.getCh());
        } else {
            char* temp = new char[length + s.length + 1];
            strcpy(temp, ch);
            strcat(temp, s.getCh());
            delete[] ch;
            ch = temp;
        }
        length += s.length;
    }                   // 串连接
    HeapString subString(int pos, int len) const {
        if (pos < 0 || pos >= length || len < 0 || pos + len > length) {
            throw invalid_argument("HeapString::subString: 子串位置或长度无效");
        }
        HeapString sub;
        sub.ch = new char[len + 1]; // 分配len+1空间（含结束符）
        strncpy(sub.ch, ch + pos, len);
        sub.ch[len] = '\0'; // 手动添加结束符
        sub.length = len;
        return sub;
    } // 求子串
    int indexKMP(const HeapString& pattern) const {
        vector<int> next(pattern.getLength(),0);
        char *p = pattern.getCh();
        int j=0;
        for (int i=1;i<pattern.getLength();++i) {
            while (j>0 && p[i]!=p[j]) {
                j=next[j-1];
            }
            if (p[i]==p[j]) {
                ++j;
            }
            next[i]=j;
        }

        for (int i=0,j=0;i<length;++i) {
            while (j>0 && ch[i]!=p[j]) {
                j=next[j-1];
            }
            if (ch[i]==p[j]) {
                ++j;
            }
            if (j==pattern.getLength()) {
                return i-j+1;
            }
        }
        return -1;
    }         // 模式匹配（KMP算法）
    void makeNext(const HeapString& pattern, int* next) const {
        if (next == nullptr) return;
        char* p = pattern.getCh();
        int j = 0;
        next[0] = 0; // 第一个位置next值固定为0
        for (int i = 1; i < pattern.getLength(); ++i) {
            while (j > 0 && p[i] != p[j]) {
                j = next[j - 1];
            }
            if (p[i] == p[j]) {
                ++j;
            }
            next[i] = j;
        }
    }// 生成KMP算法的next数组
};

template <typename ElemType>
class TwoDArray {
private:
    ElemType* data;  // 动态分配的一维数组（模拟二维数组）
    int rows;        // 数组行数
    int cols;        // 数组列数
    bool rowMajor;   // 存储顺序：true=行优先，false=列优先

public:
    // 构造函数（初始化rows行cols列的二维数组）
    TwoDArray(int r, int c, bool rowMajor = true) {
        data = new ElemType[r * c];
        rows = r;
        cols = c;
        this->rowMajor = rowMajor;
    }

    // 析构函数（释放动态内存）
    ~TwoDArray() { delete[] data; }

    // 核心接口
    ElemType getElem(int i, int j) const {
        if (i < 0 || i >= rows || j < 0 || j >= cols) {
            throw invalid_argument("TwoDArray::getElem: 索引超出范围");
        }
        ElemType e;
        if (rowMajor) {
            e = data[i * cols + j];
        } else {
            e = data[j * rows + i];
        }
        return e;
    }  // 获取(i,j)位置的元素
    void setElem(int i, int j, ElemType e) {
        if (i < 0 || i >= rows || j < 0 || j >= cols) {
            throw invalid_argument("TwoDArray::setElem: 索引超出范围");
        }
        if (rowMajor) {
            data[i * cols + j] = e;
        } else {
            data[j * rows + i] = e;
        }
    }         // 设置(i,j)位置的元素
    int getRows() const { return rows; }                            // 获取行数
    int getCols() const { return cols; }                            // 获取列数
};
#endif //大二期末_STL_H