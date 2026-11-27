#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    long int num;
    char name[20];
    struct Node *next;
};

// 尾插法创建链表
struct Node * Create() {
    // 1. 准备阶段（建立空壳）
    struct Node *head = NULL; // 核心！全的老大。一开始队伍是空的，指向 NULL。
    struct Node *q = NULL;    // 侦察兵！它永远跟在队伍最后面，负责接新人。
    struct Node *newnode;     // 临时工！每次建出来的新，都先放在它手里。
    
    long int temp_num;
    char temp_name[20];
    // 这两个是临时用来接收键盘输入的变量，先不直接塞进箱，是为了方便判断是不是遇到负数了。
    printf("请输入学号和姓名（输入学号<=0结束）：\n");
    
    while (1) {
        scanf("%ld %s", &temp_num, temp_name);
        
        // 如果输入学号 <= 0，退出死循环
        if (temp_num <= 0) {
            break;
        }
        
        // 1. 申请新节点
        newnode = (struct Node *)malloc(sizeof(struct Node));
        if (newnode == NULL) {
            printf("内存不足！\n");
            return head;
        }
        newnode->num = temp_num;
        strcpy(newnode->name, temp_name); // 字符串赋值必须用 strcpy
        newnode->next = NULL;             // 新来的永远是最后一个，next 指向空
        
        // 2. 把新节点挂到队伍后面
        if (head == NULL) {
            // 如果队伍一开始是空的，新节点就是队长
            head = newnode;
            q = newnode;
        } else {
            // 如果队伍有人，让原来的队尾指向新来的
            q->next = newnode;
            // 队尾更新为新来的
            q = newnode;
        }
    }
    
    return head;
}

void print(struct Node *head) {
    struct Node *p = head; // 用 p 去遍历，不要动 head
    while (p != NULL) {
        printf("%10ld %10s\n", p->num, p->name);
        p = p->next; // 顺着线索找下一个
    }
}

void Nodesort(struct Node * head){
    // 空链表或只有一个结点，不用排序
    if(head == NULL || head->next == NULL){
        return;
    }
    
    struct Node * p, * q;
    long int t1;
    char t2[20];
    
    for(p = head; p != NULL; p = p->next){
        for(q = p->next; q != NULL; q = q->next){
            if(p->num > q->num){
                // 交换 num
                t1 = p->num;
                p->num = q->num;
                q->num = t1;
                // 交换 name
                strcpy(t2, p->name);
                strcpy(p->name, q->name);
                strcpy(q->name, t2);
            }
        }
    }
}

struct Node * Insert(struct Node * head, struct Node * node){
    // 1. 参数检查
    if(node == NULL){
        return head;
    }
    
    // 2. 空链表，node 直接当头结点
    if(head == NULL){
        node->next = NULL;
        return node;
    }
    
    // 3. 找插入位置
    struct Node * p = head;
    struct Node * prep = NULL;
    
    while(p != NULL && p->num < node->num){
        prep = p;
        p = p->next;
    }
    
    // 4. 检查是否已存在
    if(p != NULL && p->num == node->num){
        printf("%s已经存在！\n", node->name);
        free(node);   // 注意：要释放 node，否则内存泄漏
        return head;
    }
    
    // 5. 执行插入
    if(prep == NULL){
        // 插到最前面（p 是 head，prep 还是 NULL）
        node->next = head;
        head = node;
    }
    else{
        // 插到 prep 和 p 之间
        node->next = p;
        prep->next = node;
    }
    
    return head;
}

struct Node * Delete_node(struct Node * head, long num)
{
    // 1. 空链表检查
    if (head == NULL) {
        printf("链表为空，无法删除\n");
        return head;
    }
    
    struct Node * p = head;
    struct Node * prep = NULL;
    
    // 2. 找结点
    while (p != NULL && p->num != num) {
        prep = p;
        p = p->next;
    }
    
    // 3. 没找到
    if (p == NULL) {
        printf("不存在学号为 %ld 的结点！\n", num);
        return head;
    }
    
    // 4. 找到了，执行删除
    if (p == head) {
        head = p->next;        // 删第一个
    } else {
        prep->next = p->next;  // 删中间或最后一个（统一处理）
    }
    
    // 5. 释放内存
    free(p);
    p = NULL;  // 防止野指针
    
    return head;
}

int main() {
    struct Node * head = NULL, * p;
    struct Node * insnode;
    long int delnum;
    
    // 1. 创建链表（你的 Create 是无参数版本）
    head = Create();
    
    if (head == NULL) {
        printf("建立链表错误!\n");
        exit(0);
    }
    
    printf("建立的链表是:\n");
    print(head);
    
    // 2. 排序
    Nodesort(head);
    printf("排序后的链表是:\n");
    print(head);
    
    // 3. 插入
    printf("输入要插入结点的学号和姓名:\n");
    insnode = (struct Node *)malloc(sizeof(struct Node));
    scanf("%ld %s", &insnode->num, insnode->name);
    head = Insert(head, insnode);
    printf("插入结点后的链表是:\n");
    print(head);
    
    // 4. 删除
    printf("输入要删除结点的学号:\n");
    scanf("%ld", &delnum);
    head = Delete_node(head, delnum);
    printf("删除结点后的链表是:\n");
    print(head);
    
    system("pause");
    return 0;
}
