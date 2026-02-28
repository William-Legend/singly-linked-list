#include <stdio.h>
#include <stdlib.h>

struct Node 
{
    int data;
    struct Node *next;
};

// 创建节点
struct Node *createNode(int value) 
{
    struct Node *newNode = malloc(sizeof(struct Node));
    if (!newNode) { printf("内存分配失败\n"); exit(1); }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}



//=======使用二级指针有效避免了显示的分类，做到了大幅优化============
// 有序插入
void insertSorted(struct Node **head, int value) 
{
    struct Node **pp = head;
    while (*pp != NULL && (*pp)->data < value)
        pp = &((*pp)->next);
    struct Node *newNode = createNode(value);
    newNode->next = *pp;
    *pp = newNode;
}

// 删除节点
void deleteNode(struct Node **head, int value) 
{
    struct Node **pp = head;
    while (*pp != NULL && (*pp)->data != value)
        pp = &(*pp)->next;
    if (*pp == NULL) 
    {
        printf("值 %d 不存在\n", value);
        return;
    }
    struct Node *temp = *pp;
    *pp = (*pp)->next;
    free(temp);
}



// 查找
struct Node *searchNode(struct Node *head, int value) 
{
    while (head != NULL && head->data != value)
        head = head->next;
    return head;
}

// 打印
void printList(struct Node *head) 
{
    while (head) 
    {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// 释放
void freeList(struct Node **head) 
{
    struct Node *temp;
    while (*head) 
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// 安全输入整数
int getValidInt() 
{
    int val, ok;
    do 
    {
        printf("请输入整数：");
        ok = scanf("%d", &val);
        while (getchar() != '\n');
        if (!ok) printf("输入无效，重新输入。\n");
    } while (!ok);
    return val;
}

int main() 
{
    struct Node *head = NULL;
    int choice, val;

    while (1) 
    {
        printf("\n1.插入  2.删除  3.查找  4.打印  5.退出\n请选择：");
        choice = getValidInt();
        switch (choice) 
        {
            case 1:
                val = getValidInt();
                insertSorted(&head, val);
                printList(head);
                break;
            case 2:
                val = getValidInt();
                deleteNode(&head, val);
                printList(head);
                break;
            case 3:
                val = getValidInt();
                printf(searchNode(head, val) ? "存在\n" : "不存在\n");
                break;
            case 4:
                printList(head);
                break;
            case 5:
                freeList(&head);
                return 0;
            default:
                printf("无效选择\n");
        }
    }
}