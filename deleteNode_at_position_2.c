#include <stdio.h>
#include <stdlib.h>

struct Note
{
    int note;
    struct Note*next;
};

void getInput(struct Note* newNode )
{
    int success;
    do {
        printf("请输入需要插入的数字：");
        success = scanf("%d", &newNode->note);//scanf的返回值如果格式匹配则为1，格式有误则为0
        while (getchar() != '\n'); 
        if (!success)
            printf("输入无效，请重新输入一个整数。\n");
    } while (!success);

}
//改进：加上错误信息处理


void addnote(struct Note **phead)
{
    struct Note *newNode;

    newNode=(struct Note*)malloc(sizeof(struct Note));
    if(newNode == NULL)
    {
        printf("内存申请失败");
        exit(1);
    }

    getInput(newNode);

     if (*phead == NULL || newNode->note < (*phead)->note)
     {
        newNode->next = *phead;
        *phead = newNode;
        return;
     }

    struct Note *current = *phead;
    while (current->next != NULL && current->next->note < newNode->note)
    {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;   
    
}

void deleteNode(struct Note **phead, int value) {
    struct Note **pp = phead;  // pp 指向当前节点指针的地址

    while (*pp != NULL && (*pp)->note != value) {
        pp = &((*pp)->next);      // 移动到下一个节点的指针地址
    }

    if (*pp == NULL) {
        printf("未找到值为 %d 的节点\n", value);
        return;
    }

    // 删除节点
    struct Note *temp = *pp;
    *pp = (*pp)->next;          // 将前一个节点的 next 指向目标节点的下一个
    free(temp);
}


void printNote(struct Note *note)
{
    struct Note* cur ;
    cur=note ;
    while (cur !=NULL)
    {
        printf("%d", cur->note);
        cur = cur->next;
    }
    

}

void releaseNote(struct Note **phead)
{
    struct Note *temp;
    while (*phead!=NULL)
    {
        temp=*phead;
        *phead=(*phead)->next;
        free(temp);
    }
    

}


int main(void)
{
    char ch;
    int input;
    struct Note *head=NULL;

   while (1)
{
   printf("请问是否需要录入数据? (Y/N)：");
   scanf(" %c", &ch);  // 空格跳过空白字符，确保读到有效输入
   while (getchar() != '\n');  // 清空缓冲区（安全起见）
   
   if (ch == 'Y' || ch == 'y')
       addnote(&head);
   else if (ch == 'N' || ch == 'n')
       break;
   else
       printf("输入错误，请重新输入。\n");
}
 

    printf("请问是否需要打印数据信息？(Y/N)：");
    do
    {
        ch = getchar();
    } while (ch != 'Y' && ch != 'N');

    if (ch == 'Y')
        printNote(head);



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
        printNote(head);
    }

    releaseNote(&head);


   

    return 0;
}
