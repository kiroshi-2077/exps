// 快速排序测试：与标准库 qsort 的结果逐一对比。
// 同一份测试分别链接 qsort.c（C 版）和 qsort_asm.s（AArch64 版）。
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

extern void quick_sort(int *arr, int len);

static int failed = 0;

static int cmp_int(const void *a, const void *b)
{
        int x = *(const int *)a, y = *(const int *)b;
        return (x > y) - (x < y);
}

// 用 quick_sort 和 qsort 分别排序同一数组并比较
static void check_sort(const char *name, const int *data, int len)
{
        int *a = malloc(sizeof(int) * (len ? len : 1));
        int *b = malloc(sizeof(int) * (len ? len : 1));
        memcpy(a, data, sizeof(int) * len);
        memcpy(b, data, sizeof(int) * len);
        quick_sort(a, len);
        qsort(b, len, sizeof(int), cmp_int);
        if (memcmp(a, b, sizeof(int) * len) != 0) {
                fprintf(stderr, "  FAIL %s (len=%d)\n", name, len);
                failed = 1;
        }
        free(a);
        free(b);
}

static void test_edge(void)
{
        int one[] = {7};
        int two[] = {2, 1};
        int two_eq[] = {3, 3};
        int ext[] = {INT_MAX, INT_MIN, 0, -1, 1, INT_MIN, INT_MAX};
        check_sort("empty", one, 0);
        check_sort("single", one, 1);
        check_sort("two", two, 2);
        check_sort("two_equal", two_eq, 2);
        check_sort("extremes", ext, sizeof(ext) / sizeof(ext[0]));
}

static void test_patterns(void)
{
        enum { N = 5000 };
        static int a[N];
        for (int i = 0; i < N; i++) a[i] = i;
        check_sort("sorted", a, N);
        for (int i = 0; i < N; i++) a[i] = N - i;
        check_sort("reversed", a, N);
        // 全部相同是本实现的最坏情况（O(n^2)），这里只用中等规模验证正确性
        for (int i = 0; i < N; i++) a[i] = 7;
        check_sort("all_equal", a, N);
        for (int i = 0; i < N; i++) a[i] = (i % 2) ? i : -i;
        check_sort("alternating", a, N);
}

static void test_random(void)
{
        srand(20261230);
        int buf[128];
        for (int t = 0; t < 20000 && !failed; t++) {
                int len = rand() % 128;
                int range = (t % 2) ? 5 : 100000;  // 一半测试含大量重复值
                for (int i = 0; i < len; i++) buf[i] = rand() % range - range / 2;
                check_sort("random_small", buf, len);
        }
        enum { BIG = 1000000 };
        int *big = malloc(sizeof(int) * BIG);
        for (int i = 0; i < BIG; i++) big[i] = rand() - RAND_MAX / 2;
        check_sort("random_1e6", big, BIG);
        free(big);
}

int main(int argc, char **argv)
{
        const char *impl = argc > 1 ? argv[1] : "qsort";
        struct { const char *name; void (*fn)(void); } tests[] = {
                {"edge",     test_edge},
                {"patterns", test_patterns},
                {"random",   test_random},
        };
        int n = sizeof(tests) / sizeof(tests[0]), bad = 0;
        for (int i = 0; i < n; i++) {
                failed = 0;
                tests[i].fn();
                printf("[%s] %s/%s\n", failed ? "FAIL" : " OK ", impl, tests[i].name);
                bad += failed;
        }
        printf("%s: %d/%d passed\n", impl, n - bad, n);
        return bad ? 1 : 0;
}
