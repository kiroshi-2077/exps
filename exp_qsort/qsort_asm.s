.text
.globl _swap
.globl _quick_sort

_swap:
    ldr w8, [x0]
    ldr w9, [x1]
    str w8, [x1]
    str w9, [x0]
    ret

_quick_sort:
    // 判断返回情况,如果len比1小，跳转到return
    cmp w1, #1
    b.le L_return
   
    // 保存stack frame
    
    //分配64字节stack, 然后保存x29 old sp, x30 linkr
    stp x29, x30, [sp, #-64]!
    // 保存新sp
    mov x29, sp
    // 保存x19~x24
    stp x19, x20, [sp, #16]
    stp x21, x22, [sp, #32]
    stp x23, x24, [sp, #48]


    // 把arr & len保存到callee-saved
    mov x19, x0
    mov w20, w1

    // 初始化pivot, p, q, pos

    // 计算len - 1
    sub w8, w20, #1
    // 除以2，得到pivot的下标
    lsr w8, w8, #1
    // 得到pivot的值
    ldr w21, [x19, w8, uxtw #2]
    // 交换privot对应元素和首位元素
    mov x0, x19
    add x1, x19, w8,  uxtw #2
    bl _swap
    // 得到p, q, pos的值
    mov x22, x19
    // 得到len - 1的值
    sub w8, w20, #1
    // 得到q
    add x23, x19, w8, uxtw #2
    // 初始化pos
    mov w24, #0

    //实现while循环

    //循环体部分
L_loop:
    //如果p == q 跳出循环.
    cmp x22, x23
    b.hs L_loop_end

    //循环体
    
    //检查p是否为0.如果为0，跳转到右指针部分，否则跳转到左指针部分
    cbz w24, L_check_q
    b L_check_p

    //p, q指针部分
L_check_q:
    //检查*q是否小于pivot,满足则跳转到swap部分，否则减少q的地址
    ldr w8, [x23]
    cmp w8, w21
    b.lt L_check_result_swap
    sub x23, x23, #4 
    b L_check_complete

L_check_p:
    //p检查代码，同理
    ldr w8, [x22]
    cmp w8, w21
    b.gt L_check_result_swap
    add x22, x22, #4
    b L_check_complete

L_check_result_swap:
    //交换p, q对应的值，并反转pos
    mov x0, x22
    mov x1, x23
    bl _swap
    eor w24, w24, #1


L_check_complete:
    //判断结束

    //跳回循环入口
    b L_loop


L_loop_end:
    //循环结束
    //递归调用quick_sort,递归排序左右两个数组.
    //计算左数组元素个数
    sub x8, x22, x19
    lsr x8, x8, #2 
    //存放调用参数
    mov w1, w8
    mov x0, x19
    //调用递归
    bl _quick_sort

    //计算右数组的元素个数，存放调用参数以及递归
    sub x8, x22, x19
    lsr x8, x8, #2
    sub w8, w20, w8
    sub w8, w8, #1
    mov w1, w8
    //保存正确的首地址
    add x0, x23, #4
    bl _quick_sort

    //返回前释放栈帧，恢复寄存器

    ldp x23, x24, [sp, #48]
    ldp x21, x22, [sp, #32]
    ldp x19, x20, [sp, #16]
    ldp x29, x30, [sp], #64
    // 返回
L_return:
    ret


    

    
