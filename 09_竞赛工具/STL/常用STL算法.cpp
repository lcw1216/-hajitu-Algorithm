#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 常用 STL 算法整合（合并自原「常用stl算法上.cpp」与「常用stl算法下.cpp」）
// 目录：
//   1. find / reverse / unique / erase
//   2. sort / stable_sort / nth_element / binary_search
//   3. merge
//   4. lower_bound / upper_bound
//   5. next_permutation / prev_permutation
//   6. partial_sum / 向上取整
//   7. multiset 常用查找与删除

bool stl_less(int a, int b) { return a < b; }

// 调用一次演示所有操作，输出到指定流，默认标准输出
void stl_demo(ostream& out=cout){

    // ==================== 1. find / reverse / unique / erase ====================
    {
        vector<int> nums = {5, 3, 1, 3, 2, 3, 4};
        int tar = 3;

        // find: 顺序查找，返回第一个匹配元素的迭代器，未找到返回 end()
        auto it = find(nums.begin(), nums.end(), tar);
        if (it != nums.end()) {
            int pos = it - nums.begin(); // 下标（0 开始）
            out << "[find] pos = " << pos << '\n';
        }

        // reverse: 反转区间
        reverse(nums.begin(), nums.end());

        // unique: 将相邻重复元素去重并把不重复元素移到前面，返回新的逻辑末尾迭代器
        // 注意：不改变容器实际大小，需配合 erase 删除尾部多余元素；若想全局去重，先 sort
        sort(nums.begin(), nums.end(), stl_less);
        auto last = unique(nums.begin(), nums.end());
        nums.erase(last, nums.end()); // erase: 删除 [last, end) 区间

        // erase 删除中间一段，左闭右开 [begin()+1, begin()+2)，即删除下标 1 的元素
        if (nums.size() > 1) {
            nums.erase(nums.begin() + 1, nums.begin() + 2);
        }

        out << "[unique & erase] ";
        for (int num : nums) out << num << ' ';
        out << '\n';
    }

    // ==================== 2. sort / stable_sort / nth_element / binary_search ====================
    {
        vector<int> nums = {9, 5, 7, 1, 3, 8};

        // sort: 默认升序；传第三个参数 stl_less 自定义规则（这里是升序，用 greater<int>() 为降序）
        // stable_sort: 保证相等元素的相对顺序不变，需要稳定排序时使用
        sort(nums.begin(), nums.end(), stl_less);
        // stable_sort(nums.begin(), nums.end(), stl_less);

        // nth_element: 不做完整排序，只保证第 n 个位置（从 0 开始）是已排序时该位置的元素
        // 且左边都不大于它、右边都不小于它，平均时间复杂度 O(n)
        int idx = 3;
        nth_element(nums.begin(), nums.begin() + idx, nums.end(), stl_less);
        out << "[nth_element] 第 " << idx + 1 << " 小的数 = " << nums[idx] << '\n';

        // binary_search: 只返回是否存在（true/false），不返回迭代器
        // 要求区间已按相同规则排序，否则结果不确定（注意：是逻辑错误，不是编译报错）
        sort(nums.begin(), nums.end(), stl_less); // nth_element 后必须重新排序
        bool bs = binary_search(nums.begin(), nums.end(), 7, stl_less);
        out << "[binary_search] contains 7: " << (bs ? "true" : "false") << '\n';
    }

    // ==================== 3. merge ====================
    {
        vector<int> v1 = {1, 3, 5};
        vector<int> v2 = {2, 4, 6};
        vector<int> v3(v1.size() + v2.size());

        // merge: 将两个有序序列合并到目标迭代器（也常用 back_inserter(v3) 自动扩容）
        // 注意：v1、v2 的排序规则必须与第三个参数 stl_less 一致
        merge(v1.begin(), v1.end(), v2.begin(), v2.end(), v3.begin(), stl_less);

        out << "[merge] ";
        for (int x : v3) out << x << ' ';
        out << '\n';
    }

    // ==================== 4. lower_bound / upper_bound ====================
    {
        vector<int> v = {1, 2, 2, 3, 5};

        // 要求区间已排序，返回迭代器；若需自定义比较规则，追加第 4 个参数 stl_less
        auto it1 = lower_bound(v.begin(), v.end(), 2); // 第一个 >= 2 的位置
        auto it2 = upper_bound(v.begin(), v.end(), 2); // 第一个 > 2 的位置

        // 注意判断越界：若返回值等于 v.end()，不能直接解引用
        int pos1 = it1 - v.begin();
        int pos2 = it2 - v.begin();
        out << "[lower/upper_bound] pos1 = " << pos1 << ", pos2 = " << pos2 << '\n';
    }

    // ==================== 5. next_permutation / prev_permutation ====================
    {
        // 从升序排列开始循环，才能枚举出所有排列
        vector<int> v = {1, 2, 3};
        out << "[permutation]\n";
        do {
            for (int n : v) out << n << ' ';
            out << '\n';
            // next_permutation: 变为字典序下一个排列，没有下一个时返回 false 并变回最小排列
            // prev_permutation: 变为字典序上一个排列（通常从降序排列开始枚举）
        } while (next_permutation(v.begin(), v.end()));
    }

    // ==================== 6. partial_sum / 向上取整 ====================
    {
        vector<int> input = {1, 2, 3, 4, 5};
        vector<int> res(input.size());

        // partial_sum: 前缀和，res[i] = input[0] + ... + input[i]；也支持原地计算（res 与 input 相同迭代器）
        partial_sum(input.begin(), input.end(), res.begin());
        out << "[partial_sum] ";
        for (int x : res) out << x << ' ';
        out << '\n';

        int l = 1, r = 2;
        // 浮点向上取整：ceil 接收浮点数，直接写整数除法 (l+r-1)/r 会先截断小数
        int mx_float = (int)ceil(1.0 * l / r);
        // 正整数向上取整推荐直接用整数运算 a/b + (a%b != 0)，避免浮点精度误差
        int mx_int = l/r + (l%r != 0);
        out << "[ceil] mx_float = " << mx_float << ", mx_int = " << mx_int << '\n';
    }

    // ==================== 7. multiset 常用查找与删除 ====================
    {
        // multiset: 允许重复元素的有序集合，插入/查找/删除复杂度均为 O(log n)
        multiset<int> ms;
        ms.insert(1);
        ms.insert(3);
        ms.insert(3);
        ms.insert(5);

        int p = 0;
        // lower_bound: 查找第一个 >= key 的元素（multiset 成员函数复杂度 O(log n)，优先用成员函数）
        auto it = ms.lower_bound(1 - p);
        if (it != ms.end()) {
            int d = *it;
            out << "[multiset] found " << d << '\n';
            ms.erase(it); // 删除该迭代器指向的这一个元素
        }
        // 注意：ms.erase(value) 会删除所有等于 value 的元素；只想删一个时用 find/lower_bound 拿到迭代器再 erase
        // ms.erase(3); // 删除所有 3
    }


}

// 使用示例（放在 solve 里）
// ostringstream out;
// stl_demo(out);
// assert(out.str().find("contains 7: true")!=string::npos);
// // stl_demo(); // 直接输出到屏幕
