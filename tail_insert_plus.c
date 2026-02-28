// tail_insert_list.c
#include <stdio.h>
#include <stdlib.h>

struct Book
{
    char title[128];
    char author[40];
    struct Book *next;
};

struct List
{
    struct Book *head;
    struct Book *tail;
};

void getInput(struct Book *book)
{
    printf("请输入书名：");
    scanf("%s", book->title);
    printf("请输入作者：");
    scanf("%s", book->author);
}

void addBook(struct List *list)
{
    struct Book *newNode = (struct Book*)malloc(sizeof(struct Book));
    if (newNode == NULL)
    {
        printf("内存分配失败！\n");
        exit(1);
    }
    getInput(newNode);
    newNode->next = NULL;

    if (list->head == NULL)
    {
        list->head = newNode;
        list->tail = newNode;
    }
    else
    {
        list->tail->next = newNode;
        list->tail = newNode;
    }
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

void releaseLibrary(struct List *list)
{
    struct Book *temp;
    while (list->head != NULL)
    {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
    list->tail = NULL;
}

int main(void)
{
    struct List library = {NULL, NULL};
    char ch;

    while (1)
    {
        printf("请问是否需要录入数据? (Y/N)：");
        do
        {
            ch = getchar();
        } while (ch != 'Y' && ch != 'N');

        if (ch == 'Y')
            addBook(&library);
        else
            break;
    }

    printf("请问是否需要打印图书信息？(Y/N)：");
    do
    {
        ch = getchar();
    } while (ch != 'Y' && ch != 'N');

    if (ch == 'Y')
        printLibrary(library.head);

    releaseLibrary(&library);
    return 0;
}