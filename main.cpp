
#include <cstdio>
#include <algorithm>

using namespace std;

const int MAXN = 1000005;
int tree[MAXN * 4];
int lazy[MAXN * 4];

void push_up(int node) {
    tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
}

void push_down(int node) {
    if (lazy[node] != 0) {
        tree[node * 2] += lazy[node];
        lazy[node * 2] += lazy[node];
        tree[node * 2 + 1] += lazy[node];
        lazy[node * 2 + 1] += lazy[node];
        lazy[node] = 0;
    }
}

void update(int node, int start, int end, int l, int r, int val) {
    if (l <= start && end <= r) {
        tree[node] += val;
        lazy[node] += val;
        return;
    }
    push_down(node);
    int mid = (start + end) / 2;
    if (l <= mid) update(node * 2, start, mid, l, r, val);
    if (r > mid) update(node * 2 + 1, mid + 1, end, l, r, val);
    push_up(node);
}

int query(int node, int start, int end, int l, int r) {
    if (l <= start && end <= r) {
        return tree[node];
    }
    push_down(node);
    int mid = (start + end) / 2;
    int res = 0;
    if (l <= mid) res = max(res, query(node * 2, start, mid, l, r));
    if (r > mid) res = max(res, query(node * 2 + 1, mid + 1, end, l, r));
    return res;
}

int main() {
    int x, k, p;
    if (scanf("%d %d %d", &x, &k, &p) != 3) return 0;
    
    for (int i = 0; i < p; ++i) {
        int u, v, n;
        scanf("%d %d %d", &u, &v, &n);
        // The segments are from u to v-1
        if (u >= v) {
            printf("T\n");
            continue;
        }
        if (query(1, 1, x - 1, u, v - 1) + n <= k) {
            update(1, 1, x - 1, u, v - 1, n);
            printf("T\n");
        } else {
            printf("N\n");
        }
    }
    
    return 0;
}

