#include <stdio.h>
#include <stdlib.h>



struct Node
{
    int value;
    struct Node* next;
};

void insertNode(struct Node **head, int value)
{
    struct Node *previous;//循环遍历，寻找vlaue所要插入的位置的后面一个
    struct Node *current;//循环遍历，寻找vlaue所要插入的位置的前面一个
    struct Node *new;//新插入的结构体


    current = *head;
    previous = NULL;

    while (current !=NULL && current->value < value)
    {
        previous = current;//指向current的上一个地址
        current = current->next;
    }

    new= (struct Node*)malloc(sizeof(struct Node));
    if (new == NULL)
    {
        printf("内存分配失败！");
        exit(1);
    }
    new->value = value;
    new->next= current;

    if (previous == NULL)//空链表或者current比第一个值还小，没有进入while循环
    {
        *head = new;
    }
    else
    {
        previous->next=new;
    }

   
}


void deleteNode(struct Node **head , int value)
{
    struct Node *previous;
    struct Node *current;

    current = *head;
    previous = NULL;

    while (current != NULL && current->value != value)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)//空指针或者已经到了链表的末尾
    {
        printf("找不到匹配的节点");
        return;
    }
    else
    {
        if (previous==NULL)//说明找到的要删除的位置在第一个位置
        {
            *head = current->next;
        }
        else
        {
            previous->next = current->next;
        }
        free(current);
        
    }
    
    
}



 void printNode(struct Node *head)
    {
        struct Node *current;

        current=head;
        while (current != NULL)
        {
            printf("%d",current->value);
            current=current->next;
        }
        putchar('\n');
        
    }
    
    void releaseNote(struct Node **phead)
{
    struct Node *temp;
    while (*phead!=NULL)
    {
        temp=*phead;
        *phead=(*phead)->next;
        free(temp);
    }
    

}
    



int main(void)
{
    struct Node *head =NULL;
    int input;
    printf("下面开始插入整数...");
    while (1)
    {
        printf("请输入一个整数：（-1表示结束）");
        scanf("%d",&input);
        if(input == -1)
        {
            break;
        }
        insertNode(&head,input);
        printNode(head);
    }

    printf("下面开始删除整数...");


    while (1)
    {
        printf("请输入一个整数：（-1表示结束）");
        scanf("%d",&input);
        if(input == -1)
        {
            break;
        }
        deleteNode(&head,input);
        printNode(head);
    }
    




    releaseNote(&head);

    return 0;
}