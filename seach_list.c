#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    char title[128];
    char author[40];
    struct Book *next;
};

void getInput(struct Book *book)
{
    printf("请输入书名：");
    scanf("%s", book->title);
    printf("请输入作者：");
    scanf("%s", book->author);
}

void addBook(struct Book **phead)
{
    static struct Book *tail = NULL;
    struct Book *newNode = (struct Book*)malloc(sizeof(struct Book));
    if (newNode == NULL)
    {
        printf("内存分配失败！\n");
        exit(1);
    }
    getInput(newNode);
    newNode->next = NULL;

    if (*phead == NULL)
    {
        *phead = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}


struct Book *searchBook(struct Book *head, char *target)
{
    struct Book *book ;

    book = head;
    while (book != NULL)
    {
        if (!strcmp(book->title, target)||!strcmp(book->author, target))//strcmp比较字符串，相等为0，取非
        {
            break;
        }
        book=book->next;
        
    }

    return book;
};

void printbook(struct Book *book)
{
    printf("书名：%s\n",book->title);
    printf("作者：%s\n",book->author);
}


void printLibrary(struct Book *head)
{
    struct Book *cur = head;
    int count = 1;
    while (cur != NULL)
    {
        printf("Book%d:\n", count);
        printf("书名：%s\n", cur->title);
        printf("作者：%s\n", cur->author);
        cur = cur->next;
        count++;
    }
}

void releaseLibrary(struct Book **phead)
{
    struct Book *temp;
    while (*phead != NULL)
    {
        temp = *phead;
        *phead = (*phead)->next;
        free(temp);
    }
}

int main(void)
{
    struct Book *book =NULL;
    struct Book *head = NULL;
    char input[100];
    char ch;
    

    while (1)
    {
        printf("请问是否需要录入数据? (Y/N)：");
        do
        {
            ch = getchar();
        } while (ch != 'Y' && ch != 'N');

        if (ch == 'Y')
            addBook(&head);
        else
            break;
    }

    printf("请问是否需要打印图书信息？(Y/N)：");
    do
    {
        ch = getchar();
    } while (ch != 'Y' && ch != 'N');

    if (ch == 'Y')
        printLibrary(head);



  printf("请输入书名或者作者：");
    scanf("%s", input);

    book=searchBook(head,input);
    if (book ==NULL)
    {
        printf("很抱歉，没有找到！\n");

    }
    else
    {
        do
        {
            printf("已找到符合条件的书籍...\n");
            printbook(book);
        } while ((book=searchBook(book->next,input))!=NULL);
        
    }
    

    releaseLibrary(&head);
    return 0;
}