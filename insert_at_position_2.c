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
//双指针管理，注意考虑previous==NULL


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

    releaseNote(&head);

    return 0;
}