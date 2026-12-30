#include <stdio.h>

extern void quick_sort(int *arr, int len);

int main(void) {
    int arr[] = {2,1};
    int len = sizeof(arr) / sizeof(arr[0]);

    quick_sort(arr, len);

    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
