void swap(int* a, int* b) {
        int temp = *a;
        *a = *b;
        *b = temp;
}
void quick_sort(int* arr, int len)
{
        if(len == 0 || len == 1) return;
        //选取pivot
        int k = (len - 1)/2, pivot = arr[k];
        //把pivot对应的空位换到首位
        swap(arr, arr + k);
        //创建两个指针，指向首尾元素
        int *p = arr, *q = arr + (len - 1);
        //表示现在privot在哪个指针上面。0:p指针，1:末指针
        int pos = 0;
        //开始排序，pq重合后退出
        while(p < q)
        {
                if(!pos && *q < pivot || pos && *p > pivot)
                {
                        swap(p,q);
                        pos = !pos;
                }else{
                        pos?++p:--q;
                }
        }
        //本轮排序完成，分割后递归排序
        quick_sort(arr, p - arr);
        quick_sort(q + 1, len - 1 -(p - arr));
}
