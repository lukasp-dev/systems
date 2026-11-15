// 핵심: 구간을 절반씩 나누고, 각 구간의 합을 저장한다.
// if you keep doing this, at the leaf level there are just one node elements.
// 예를 들어, [2..7] 의 합을 물으면, 원소 6개를 더할 필요 없이:
// [2..3]의 합 + [4..7]의 합을 구하면 된다.

// 보통 코드 상에서 트리를 저장할 때는 배열 하나를 사용한다.
// 규칙:
// 왼쪽 자식 번호 = node * 2;
// 오른쪽 자식 번호 = node * 2 + 1;
// 예: 노드 5의 왼쪽과 오른쪽 자식 번호:
// 각각 10, 11

#include <bits/stdc++.h>
using namespace std;

vector<int> a;
vector<long long> tree;

// node 는 저장 위치, start 와 end 는 담당 구간
void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = a[start];
        return;
    }

    int mid = start + (end - start)/2;
    
    build(node * 2, start, mid);
    build(node * 2 + 1, mid + 1, end);

    tree[node] = tree[node * 2] + tree[node * 2 + 1];
}

// 원하는 구간의 합을 구하는 query
long long query(int node, int start, int end, int left, int right) {
    // [start, end]: the range of the current node
    // [left, right] the target range of the range sum

    // 1. not overlapping
    if(end < left || right < start) {
        return 0;
    }

    // 2. curr node range is fully within the targeted range
    if (left <= start && end <= right) {
        return tree[node];
    }

    // 3. part of the targeted range overlaps with curr range
    int mid = start + (end - start) / 2;

    return query(node * 2, start, mid, left, right)
        + query(node * 2 + 1, mid + 1, end, left, right);
}

// 값 하나를 바꾸는 update
void update(int node, int start, int end,
                int index, int value) {
    if (start == end) {
        a[index] = value;
        tree[node] = value;
        return;
    }

    int mid = start + (end - start) / 2;

    if (index <= mid) {
        update(node*2, start, mid, index, value);
    } else {
        update(node*2+1, mid + 1, end, index, value);
    }

    tree[node] = tree[node*2] + tree[node*2 + 1];
}

int main() {
    a = {2, 1, 5, 3, 4, 7, 6, 8};
    int n = a.size();
    tree.resize(4 * n);

    build(1, 0, n - 1);

    cout << query(1, 0, n - 1, 2, 5) << '\n'; // 19

    update(1, 0, n - 1, 2, 10); // a[2] = 10

    cout << query(1, 0, n - 1, 2, 5) << '\n'; // 24
}