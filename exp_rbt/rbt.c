#include <stdbool.h>
#include <stdlib.h>
#define RED   1
#define BLACK 0
//红黑树实现方法

//统一规定：所有输入的root都是虚拟根节点
typedef struct bst_node{
        int    val;
        int    count;
        int    color;
        struct bst_node *left;
        struct bst_node *right;
        struct bst_node *parent;
} Node;

//工具方法
//完全复制node的值的方法，需要根据node的定义更新。不会复制指针
void cp_val(Node* source, Node* target)
{
        target->val   = source->val;
        target->count = source->count;
}

//新建一个节点, 连接其parent节点,默认节点为红色(1),而不是黑色(0)
Node* new_node(Node* parent, int val)
{
        Node *new   = malloc(sizeof(Node));
        new->val    = val;
        new->count  = 1;
        new->color  = RED;
        new->left   = NULL;
        new->right  = NULL;
        new->parent = parent;
        return new;
}

//新建虚拟根的方法
Node* new_rbt()
{
        Node* result  = new_node(NULL, 520);
        result->color = BLACK;
        return result;
        
}

//判断是否为虚拟根的方法
int is_vroot(Node* node)
{
        if(node == NULL)  return false;
        return node->parent==NULL?true:false;
}

//获取parent指向这个节点的指针的地址,禁止传入虚拟根
Node** node_pr(Node* node)
{
        Node* parent = node->parent;
        return parent->left==node?
                &parent->left:
                &parent->right;
}

//左旋和右旋算法
//要求 node != NULL 且 node->right != NULL
void left_rotate(Node* node)
{
        //获取右节点的parent指针
        Node** node_ptr     = node_pr(node);
        //先把parent指针指向new node，同时更改new node的parent
        *node_ptr           = node->right;
        (*node_ptr)->parent = node->parent;
        //把node的parent改为new node，new nod的left child改为node
        node->parent        = *node_ptr; 
        node->right         = (*node_ptr)->left;
        (*node_ptr)->left   = node;
        //修改可能存在的node->right的parent
        if(node->right != NULL) node->right->parent = node;
}

//要求 node != NULL 且 node->left != NULL
void right_rotate(Node* node)
{
        //同理，不过right left反过来.
        Node** node_ptr     = node_pr(node);
        *node_ptr           = node->left;
        (*node_ptr)->parent = node->parent;
        node->parent        = *node_ptr; 
        node->left          = (*node_ptr)->right;
        (*node_ptr)->right  = node;
        if(node->left != NULL) node->left->parent = node;       
}

//红黑树插入修复算法
void i_repair(Node* node)
{
        //如果插入的是根节点，需要把颜色改为黑色。改完后修复结束
        if(is_vroot(node->parent))   {node->color=BLACK;return;}
        //如果parent的颜色是黑色，不用修复
        if(node->parent->color == BLACK) return;
        //获取G P U三个节点。注意由于vroot的存在，G必然存在.
        Node *parent = node->parent;
        Node *grandp = parent->parent;
        //保存parent是grand的l_child还是r_child.前者为1后者为0.
        int p_pos    = grandp->left==parent;
        //计算uncle,可以直接复用p_pos
        Node* uncle  = p_pos?
                grandp->right:
                grandp->left;
        //注意到由于root为灰色，故grandp必然不是vroot.
        //先判断uncle是否灰色.
        if(uncle==NULL || uncle->color == BLACK)
        {
                //此时G肯定是要变色的，先把G颜色变了
                grandp->color = 1;
                //是灰色，根据p_pos进行分类
                if(p_pos)
                {
                        //左侧情况
                        //如果是折线形，先转化为直线形
                        //这一步提前完成着色
                        if(node==parent->right) {left_rotate(parent);node->color=BLACK;}
                        else                    parent->color=BLACK;
                        //此时为折线形，右旋G即可
                        right_rotate(grandp);
                }else{
                        //右侧情况,同理.
                        if(node==parent->left) {right_rotate(parent);node->color=BLACK;}
                        else                    parent->color=BLACK;
                        //此时为折线形，右旋G即可
                        left_rotate(grandp);
                }
                //此时已经修复完成
                return;
        }
        //这个时候UNCLE必然存在而且是红色。变色然后向上传递即可
        parent->color = BLACK;
        uncle ->color = BLACK;
        grandp->color = RED;
        i_repair(grandp);
}

//插入算法
void insert(Node *vroot, int num)
{
        //判断下一个节点是否为空，如果为空，新建节点并插入.
        //可以统一处理root为空的情况.
        //如果值重复，则只增加计数
        Node* target_p = vroot;
        Node** target = &vroot->left;
        //从root节点开始向下寻找
        while(*target != NULL)
        {
                target_p = *target;
                if((*target)->val>num)       target = &(*target)->left;
                else if((*target)->val<num)  target = &(*target)->right;
                else                         {(*target)->count++;return;}
        }
        //找到targent和它的parent, 新建node并建立关联.
        *target = new_node(target_p, num);
        //修复红黑树结构
        i_repair(*target);
}

//寻找节点算法,未找到则返回NULL.
Node*  find(Node* vroot, int num)
{
        Node* pos = vroot->left;
        while(pos != NULL && pos->val != num)
        {
                pos = pos->val > num?
                        pos->left:
                        pos->right;
        }
        return pos;
}

//删除部分修复算法 传入的节点具有亏黑高.
void d_repair(Node* node)
{
        //如果亏黑高传递到红节点或者root，执行变色或者直接消除
        if(is_vroot(node->parent)) return;
        if(node->color == RED)       {node->color = BLACK;return;}
        //修复以当前节点为代表的子树的黑亏
        //获取sister和parent与位置信息left-1 right-0
        Node* parent = node->parent;
        int n_pos    = parent->left==node;
        //此时sister必然存在
        Node* sister = n_pos?parent->right:parent->left;
        //如果sister是红色，先转化为黑色的情况
        if(sister->color == RED)
        {
                sister->color = BLACK;
                parent->color = RED;
                //旋转并重新获取sister
                if(n_pos)  {left_rotate(parent);sister=parent->right;}
                else      {right_rotate(parent);sister=parent->left;}
        }
        //此时sister一定是黑色，按照child颜色分类
        //如果sister颜色都是黑色
        if((sister->left == NULL||!sister->left->color)&&(sister->right==NULL||!sister->right->color))
        {
                //只需将sister变色并把亏黑向上传递
                sister->color=RED;
                d_repair(parent);
                return;
        }
        //此时兄弟节点必然存在至少一个red child.
        //左侧右侧child
        Node* left_r  = sister->left;
        Node* right_r = sister->right;
        //旋转使得黑高重新平衡
        if(!n_pos)
        {
                if(!(left_r==NULL) && left_r->color)
                {
                        //左child是red，执行变色
                        left_r->color = sister->color;
                        sister->color = parent->color;
                        parent->color = BLACK;
                        //右旋
                        right_rotate(parent);
                }else{
                        //右child是red
                        right_r->color = parent->color;
                        parent->color  = BLACK;
                        left_rotate(sister);
                        right_rotate(parent);
                }
        }else{
                //右侧,同理
                if(!(right_r==NULL) && right_r->color)
                {
                        right_r->color = sister->color;
                        sister->color  = parent->color;
                        parent->color  = BLACK;
                        left_rotate(parent);
                }else{
                        left_r->color  = parent->color;
                        parent->color  = BLACK;
                        right_rotate(sister);
                        left_rotate(parent);
                }               
        }
}

//移除根节点,返回删除完毕根节点的子树
void delete(Node *vroot, int num)
{
        //先找到要删除的节点。如果没有找到，不作任何处理
        Node* target = find(vroot, num);
        if(target == NULL)    return;
        if(--target->count>0) return;
        //先处理有两个子节点的情况，把它转化为一个子节点的情况
        if(target->left != NULL && target->right != NULL)
        {
                //先找到右侧最小节点
                Node* r_min = target->right;
                while(r_min->left != NULL) r_min = r_min->left;
                //把r_min的信息复制到target.然后把target转移到r_min.
                //-----以后可能把这里改成节点移动-----
                cp_val(r_min, target);
                target=r_min;
                //------------------------------------
        }
        //此时要删除掉的节点必然只存在一个child,或者不存在child.
        //找到target parent指向它的指针
        Node** target_pr = node_pr(target);
        //获取可能的child
        Node* psb_child  = target->left!=NULL?
                target->left:
                target->right;
        //如果child不为NULL，再更新它的parent，同时变色
        if(psb_child != NULL) {psb_child->parent = target->parent;psb_child->color=BLACK;}
        else                   d_repair(target);
        //最后彻底断开链接，同时释放内存
        *target_pr = psb_child;
        free(target);
}

//RBT批量添加数组
void addArray(Node* vroot, int *arr, int len)
{
        Node *root = vroot->left;
        //逐步添加每一个节点
        for(int i=0; i<len;i++) insert(vroot, arr[i]);
}

//释放树的内存
void free_tree(Node *root)
{
        if(root == NULL) return;
        free_tree(root->left);
        free_tree(root->right);
        free(root);
}
