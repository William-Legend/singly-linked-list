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
//单指针优化，注意考虑头部插入的情况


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
    struct Note *head=NULL;
//    while (1)
//     {
//         printf("请问是否需要录入数据? (Y/N)：");
//         do
//         {
//             ch = getchar();
//         } while (ch != 'Y' && ch != 'N');

//         if (ch == 'Y')
//             addnote(&head);
//         else
//             break;
//     }


//这一段代码之所以会报错，是因为getchar函数只是一次读取一个字符（包括空白字符），在第一次调用了addnote函数后，我们在缓存区会有一个回车，这个会被getchar函数读到，所以会被卡住。而scanf虽然对于缓存区同样敏感，但可以通过格式控制（如空格）跳过空白，或通过返回值检测错误，所以在读取单个字符时，使用 scanf(" %c") 可以避免被之前残留的空白字符干扰。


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

    releaseNote(&head);
   

    return 0;
}
