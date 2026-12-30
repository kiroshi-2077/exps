// 红黑树测试：随机插入/删除，并在每一步之后校验红黑树性质。
// 被测代码通过 #include 直接引入（rbt.c 没有单独的头文件）。
#include <stdio.h>
#include "rbt.c"

static int failed = 0;

#define CHECK(cond, ...)                                              \
        do {                                                          \
                if (!(cond)) {                                        \
                        fprintf(stderr, "  FAIL %s:%d: ", __FILE__, __LINE__); \
                        fprintf(stderr, __VA_ARGS__);                 \
                        fprintf(stderr, "\n");                        \
                        failed = 1;                                   \
                }                                                     \
        } while (0)

// 递归校验以 n 为根的子树，返回黑高；出错时设置 *ok = 0。
// 校验内容：BST 有序性、父指针正确、无连续红节点、各路径黑高相等、count >= 1。
static int check_subtree(Node *n, int *ok)
{
        if (n == NULL) return 1;
        if (n->count < 1) *ok = 0;
        if (n->color != RED && n->color != BLACK) *ok = 0;
        if (n->left) {
                if (n->left->parent != n || n->left->val >= n->val) *ok = 0;
                if (n->color == RED && n->left->color == RED) *ok = 0;
        }
        if (n->right) {
                if (n->right->parent != n || n->right->val <= n->val) *ok = 0;
                if (n->color == RED && n->right->color == RED) *ok = 0;
        }
        int lh = check_subtree(n->left, ok);
        int rh = check_subtree(n->right, ok);
        if (lh != rh) *ok = 0;
        return lh + (n->color == BLACK);
}

// 校验整棵树（传入虚拟根）
static int is_valid_rbt(Node *vroot)
{
        int ok = 1;
        if (vroot->parent != NULL || vroot->right != NULL) return 0;
        Node *root = vroot->left;
        if (root != NULL) {
                if (root->color != BLACK) return 0;
                if (root->parent != vroot) return 0;
        }
        check_subtree(root, &ok);
        return ok;
}

static int tree_size(Node *n)
{
        return n == NULL ? 0 : 1 + tree_size(n->left) + tree_size(n->right);
}

static int tree_height(Node *n)
{
        if (n == NULL) return 0;
        int l = tree_height(n->left), r = tree_height(n->right);
        return 1 + (l > r ? l : r);
}

static void test_empty(void)
{
        Node *t = new_rbt();
        CHECK(find(t, 1) == NULL, "空树 find 应返回 NULL");
        delete(t, 1);  // 删除不存在的值不应崩溃
        CHECK(t->left == NULL && is_valid_rbt(t), "空树删除后应仍为空树");
        free_tree(t);
}

static void test_duplicates(void)
{
        Node *t = new_rbt();
        for (int i = 0; i < 3; i++) insert(t, 42);
        Node *n = find(t, 42);
        CHECK(n != NULL && n->count == 3, "重复插入 3 次后 count 应为 3");
        CHECK(tree_size(t->left) == 1, "重复值只应占一个节点");
        delete(t, 42);
        delete(t, 42);
        n = find(t, 42);
        CHECK(n != NULL && n->count == 1, "删除 2 次后 count 应为 1");
        delete(t, 42);
        CHECK(find(t, 42) == NULL && t->left == NULL, "删除最后一次后节点应被移除");
        free_tree(t);
}

// 顺序插入是普通 BST 的最坏情况，红黑树高度应保持在 2*log2(n+1) 以内
static void test_sequential(void)
{
        const int n = 100000;
        Node *t = new_rbt();
        for (int i = 0; i < n; i++) insert(t, i);
        CHECK(is_valid_rbt(t), "顺序插入后红黑性质被破坏");
        CHECK(tree_size(t->left) == n, "节点数应为 %d", n);
        CHECK(tree_height(t->left) <= 34, "高度 %d 超过 2*log2(n+1) 上界", tree_height(t->left));
        // 按升序全部删除
        for (int i = 0; i < n; i++) delete(t, i);
        CHECK(t->left == NULL, "全部删除后应为空树");
        free_tree(t);
}

static void test_add_array(void)
{
        int arr[] = {5, 3, 8, 1, 4, 7, 9, 3, 5, 5};
        Node *t = new_rbt();
        addArray(t, arr, sizeof(arr) / sizeof(arr[0]));
        CHECK(is_valid_rbt(t), "addArray 后红黑性质被破坏");
        CHECK(tree_size(t->left) == 7, "去重后应有 7 个节点");
        CHECK(find(t, 5)->count == 3 && find(t, 3)->count == 2, "重复计数错误");
        free_tree(t);
}

// 随机操作，与计数数组对照，每一步都校验
static void test_random(void)
{
        enum { RANGE = 1000, ROUNDS = 100, OPS = 4000 };
        static int cnt[RANGE];
        srand(20261230);
        for (int r = 0; r < ROUNDS && !failed; r++) {
                Node *t = new_rbt();
                for (int i = 0; i < RANGE; i++) cnt[i] = 0;
                for (int op = 0; op < OPS; op++) {
                        int x = rand() % RANGE;
                        if (rand() % 3) {
                                insert(t, x);
                                cnt[x]++;
                        } else {
                                delete(t, x);
                                if (cnt[x]) cnt[x]--;
                        }
                        if (!is_valid_rbt(t)) {
                                CHECK(0, "第 %d 轮第 %d 次操作后红黑性质被破坏", r, op);
                                break;
                        }
                }
                for (int i = 0; i < RANGE; i++) {
                        Node *f = find(t, i);
                        int got = f ? f->count : 0;
                        if (got != cnt[i]) {
                                CHECK(0, "值 %d 的计数应为 %d，实际为 %d", i, cnt[i], got);
                                break;
                        }
                }
                free_tree(t);
        }
}

int main(void)
{
        struct { const char *name; void (*fn)(void); } tests[] = {
                {"empty",      test_empty},
                {"duplicates", test_duplicates},
                {"sequential", test_sequential},
                {"add_array",  test_add_array},
                {"random",     test_random},
        };
        int n = sizeof(tests) / sizeof(tests[0]), bad = 0;
        for (int i = 0; i < n; i++) {
                failed = 0;
                tests[i].fn();
                printf("[%s] rbt/%s\n", failed ? "FAIL" : " OK ", tests[i].name);
                bad += failed;
        }
        printf("rbt: %d/%d passed\n", n - bad, n);
        return bad ? 1 : 0;
}
