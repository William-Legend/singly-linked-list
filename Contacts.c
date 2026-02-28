#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Person 
{
    char name[40];
    char number[15];
    struct Person* next;

};

struct Person *createNode(char *number, char *name) 
{
    struct Person *newNode = malloc(sizeof(struct Person));
    if (!newNode) 
    { 
        printf("内存分配失败\n");
        exit(1); 
    }
    strcpy(newNode->number, number);
    strcpy(newNode->name, name);
    newNode->next = NULL;
    return newNode;
}

void addPerson(struct Person **head)
{
    char number[40];
    char name[30];
    printf("请输入联系人姓名：");
    scanf("%s",name);
    printf("请输入电话号码：");
    scanf("%s",number);

    struct Person*newnode = createNode(number,name);
    static struct Person*tail=NULL;

    newnode->next=NULL;

    if (*head == NULL)
    {
        *head=newnode;
        tail=newnode;
    }
    else
    {
        tail->next=newnode;
        tail=newnode;
    }
}

void  displayContacts(struct Person*head)
{
    struct Person *current;
    current=head;
    while (current != NULL)
    {
        printf("姓名：%s\n",current->name);
        printf("电话号码：%s\n",current->number);
        current=current->next;
    }
    printf("\n");
    
}

struct Person *findPerson(struct Person*head, char*target)
{
    struct Person *search = head;
    while (search != NULL)
    {
        if (!strcmp(search->name, target)||!strcmp(search->number,  target))
        {
            break;
        }
        search=search->next;
    }

    return search;
}

void changePerson(struct Person*head, char*target)
{
    struct Person* person = findPerson(head, target);
    if (person == NULL)
    {
        printf("未找到联系人：%s\n", target);
        return;   
    }

    printf("该联系人现有信息如下：\n");
    printf("姓名：%s\n", person->name);
    printf("号码：%s\n", person->number);

    char ch;
    printf("您是否要进行修改？(Y/N)：");
    scanf(" %c", &ch);   

    if (ch == 'Y' || ch == 'y')
    {
        char name_last[40];   
        char number_last[15];

        printf("请输入修改后的联系人姓名：");
        scanf("%s", name_last);
        printf("请输入修改后的联系人号码：");
        scanf("%s", number_last);

    
        strcpy(person->name, name_last);
        strcpy(person->number, number_last);
        printf("修改成功！\n");
    }
    else if (ch == 'N' || ch == 'n')
    {
        printf("取消修改。\n");
        return ; 
    }
    else
    {
        printf("无效输入，操作取消。\n");
    }

    return ;
}


void delPerson(struct Person **head, char* target)
{
    struct Person **pp = head;  
    while (*pp != NULL && strcmp((*pp)->name, target)) 
    {
        pp = &((*pp)->next);    
    }

    if (*pp == NULL) 
    {
        printf("未找到该联系人");
        return;
    }

    struct Person *temp = *pp;
    *pp = (*pp)->next;        
    free(temp);
    printf("删除成功！");

}


void freeContacts(struct Person **head)
{
    struct Person *temp;
    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

 
int main(void)
{
    struct Person *head=NULL;
    int choice;
    while (1)
    {
         printf("请执行操作（按下对应操作序号）：\n");
         printf("1.插入新的联系人\n");
         printf("2.查找已有联系人\n");
         printf("3.更改已有联系人\n");
         printf("4.删除已有联系人\n");
         printf("5.显示当前通讯录\n");
         printf("6.退出通讯录程序\n");
         scanf("%d",&choice);
        switch (choice)
        {
        case 1:
        {
        addPerson(&head);
        displayContacts(head);
        break;

        }
       
        case 2:
        {
         char input[40];
         printf("请输入联系人姓名或电话号码：");
         scanf("%s", input);
         struct Person *person = findPerson(head, input);
        if (person == NULL) 
        {
            printf("抱歉，没有找到\n");
        } 
         else 
         {
        printf("姓名：%s\n", person->name);
        printf("号码：%s\n", person->number);
         }
        break;
        }
        
           
        case 3:
        {
        char change_target[50];
        printf("请输入你要修改的联系人名称或其电话号码：");
        scanf("%s",change_target);
        changePerson(head,change_target);
        break;

        }
        
        case 4:
        {
        char person[50];
        printf("请输入你要删除的联系人：");
        scanf("%s",person);
        delPerson(&head,person);
        break;

        }
      
        case 5:
        displayContacts(head);
        break;
        case 6:
        freeContacts(&head);
        printf("已退出程序...");
        return 0;

        default:
        break;
        }

    }
    return 0;
}