//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_SORT_H
#define 大二期末_SORT_H

#include <vector>
#include <iostream>
#include <functional>
using namespace std;

class Sort {
public:
    Sort() = default;
    // 冒泡排序
    static void bubbleSort(vector<int>& arr, bool log=false) {
        for (int i=0;i<arr.size()-1;i++){
            for (int j=0;j<arr.size()-1-i;j++){
                if (arr[j]>arr[j+1]) {
                    swap(arr[j],arr[j+1]);
                }
            }
            if (log) {
                for (int j: arr) {
                    cout<<j<<" ";
                }
                cout<<endl;
            }
        }
    }
    // 选择排序
    static void selectionSort(vector<int>& arr, bool log=false) {
        for (int i=0;i<arr.size()-1;i++){
            int minIdx = i;
            for (int j=i+1;j<arr.size();j++) {
                if (arr[j] < arr[minIdx]) {
                    minIdx = j;
                }
            }
            swap(arr[i], arr[minIdx]);
            if (log) {
                for (int j: arr) {
                    cout << j << " ";
                }
                cout << endl;
            }
        }
    }

    // 插入排序
    static void insertionSort(vector<int>& arr, bool log = false) {
        if (arr.empty() || arr.size() <= 1) return;
        vector<int> sorted;
        sorted.reserve(arr.size()); // ✅ 优化：预分配内存，提升效率
        for (int i = 0; i < arr.size(); i++) {
            int l = 0, r = (int)sorted.size() - 1;
            int idx = (int)sorted.size();
            // 二分查找插入位置（优化版插入排序，你的设计亮点保留）
            while (l <= r) {
                int mid = l + (r - l) / 2; // ✅ 修复：防整数溢出
                if (arr[i] <= sorted[mid]) {
                    idx = mid;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
            sorted.insert(sorted.begin() + idx, arr[i]);
        }
        arr = move(sorted); // ✅ 致命修复：将排序结果回写到原数组
        if (log) {
            for (int num : arr) cout << num << " ";
            cout << endl;
        }
    }

    // 希尔排序
    static void shellSort(vector<int>& arr, bool log=false) {
        for (int gap = arr.size()/2; gap > 0; gap /= 2) {
            for (int i = gap; i < arr.size(); i++) {
                int j = i;
                int temp = arr[i];
                while (j >= gap && arr[j-gap] > temp) {
                    arr[j] = arr[j-gap];
                    j -= gap;
                }
                arr[j] = temp;
            }
        }
        if (log) {
            for (int num: arr) {
                cout<<num<<" ";
            }
            cout<<endl;
        }
    }

    // 归并排序
    static void mergeSort(vector<int>& arr, bool log=false) {
        function<void (int, int)> mergeSort = [&](int left, int right) {
            if (left >= right) {
                return;
            }
            int mid = left + (right - left) / 2;
            mergeSort(left, mid);
            mergeSort(mid + 1, right);

            vector<int> temp(right - left + 1);
            int i = left, j = mid + 1, k = 0;
            while (i <= mid || j <= right) {
                if (i== mid+1) {
                    temp[k++] = arr[j++];
                } else if (j == right+1) {
                    temp[k++] = arr[i++];
                } else if (arr[i] <= arr[j]) {
                    temp[k++] = arr[i++];
                } else {
                    temp[k++] = arr[j++];
                }
            }

            for (int m=0;m<temp.size();m++) {
                arr[left+m] = temp[m];
            }
        };
        mergeSort(0, arr.size()-1);
        if (log) {
            for (int num:arr) {
                cout<<num<<" ";
            }
            cout<<endl;
        }
    }

    // 快速排序
    static void quickSort(vector<int>& arr, bool log=false, int randomType = 0) {
        function<void (int, int)> quickSort = [&](int left, int right) {
//            cnt++;
            if (left >= right) {
                return;
            }

            int pivot = getPivot(arr, left, right, randomType);

            int i = left, j = right;
            while (i <= j) {
                while (arr[i] < pivot)  i++;
                while (arr[j] > pivot)  j--;
                if (i <= j) {
                    swap(arr[i], arr[j]);
                    i++;
                    j--;
                }
            }
            quickSort(left, j);
            quickSort(i, right);

            if (log) {
                for (int num: arr) {
                    cout<<num<<" ";
                }
                cout<<endl;
            }
        };

        quickSort(0, arr.size()-1);
//        cout<<cnt<<endl;
    }
    static int getPivot(vector<int>& arr, int left, int right, int type) {
        int pivotIdx = left;
        switch (type) {
            case 0: pivotIdx = left; break;    // 左端点为基准
            case 1: pivotIdx = right; break;   // 右端点为基准
            case 2: pivotIdx = left + (right - left) / 2; break; // 中点为基准（防溢出）
            case 3: // ✅ 新增：随机基准（最优，推荐），解决有序数组退化问题
                srand((unsigned)time(nullptr));
                pivotIdx = left + rand() % (right - left + 1);
                break;
        }
        return arr[pivotIdx];
    }

    // 堆排序
    static void heapSort(vector<int>& arr, bool log = false) {
        function<void (int ,int, bool)> heapify = [&](int cur,int n, bool type) {
            if (type) {
                while (cur && arr[cur] < arr[(cur-1)/2]) {
                    swap(arr[cur], arr[(cur-1)/2]);
                    cur = (cur-1)/2;
                }
            } else {
                while (cur*2+1<n) {
                    int left = cur*2+1;
                    int right = cur*2+2;
                    int maxIdx = left;
                    if (right<n && arr[right]<arr[maxIdx]) {
                        maxIdx = right;
                    }
                    if (arr[cur]>arr[maxIdx]) {
                        swap(arr[cur], arr[maxIdx]);
                        cur = maxIdx;
                    } else {
                        break;
                    }
                }
            }

        };

        for (int i=0;i<arr.size();i++) {
            heapify(i, i+1, true);
        }

        vector<int> sortedArr;

        for (int i=0;i<arr.size();i++) {
            sortedArr.push_back(arr[0]);
            swap(arr[0], arr[arr.size()-1-i]);
            heapify(0, arr.size()-1-i, false);
            if (log) {
                for (int j: sortedArr) {
                    cout<<j<<" ";
                }
                cout<<endl;
            }
        }
        arr = sortedArr;
    }

    // 基数排序
    static void radixSort(vector<int>& arr, bool log = false) {
        if (arr.size() == 0) {
            return;
        }
        int maxVal = *max_element(arr.begin(), arr.end());
        int exp = 1;
        while (maxVal / exp > 0) {
            vector<vector<int>> buckets(10);
            for (int num: arr) {
                int bucketIdx = (num / exp) % 10;
                buckets[bucketIdx].push_back(num);
            }
            int idx = 0;
            for (const vector<int>& bucket: buckets) {
                for (int num: bucket) {
                    arr[idx++]= num;
                }
            }
            exp *= 10;
            if (log) {
                for (int num: arr) {
                    cout<<num<<" ";
                }
                cout<<endl;
            }
        }
    }
};

#endif //大二期末_SORT_H
