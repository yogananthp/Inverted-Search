#include "main.h"
extern int update_flag, create_flag;
int update(Slist **head, hash_t arr[])
{
    if(update_flag)
    {
        printf("\nINFO: Update Database Cant be executed Multiple Times.\n\n");
        return FAILURE;
    }
    if(create_flag)
    {
        printf("\nINFO: After Create, Update Database Is Not Possible\n\n");
        return FAILURE;
    }
    update_flag = 1;
    char file_n[25], ch, str[100],temp[20];
    int count, idx;
    FILE *fp;
    printf("Enter the Database File(.txt) name: ");
    scanf("%s", file_n);
    if (strstr(file_n, ".txt") == NULL)
    {
        printf("Error: Invalid File Format Try Again!\n");
        return FAILURE;
    }
    if ((fp = fopen(file_n, "r")) == NULL)
    {
        printf("Error: Invalid File Not Found In The Directory\n");
        return FAILURE;
    }
    if ((ch = fgetc(fp)) != '#')
    {
        printf("Error: Invalid Database File\n");
        return FAILURE;
    }
    fseek(fp, 0, SEEK_SET);
    main_node *main_new, *maintemp;
    sub_node *sub_new, *sub_pre;
    while ((fscanf(fp, " %[^;]", str)) == 1)
    {
        if (strstr(str, "#") == NULL)
        {
            main_new = malloc(sizeof(main_node));
            main_new->link = NULL;
            strcpy(main_new->word, str);
            fseek(fp, 1, SEEK_CUR);
            fscanf(fp, " %[^;]", str);
            main_new->file_count = atoi(str);
            count = main_new->file_count;
            main_new->sub_link = NULL;
            while (count)
            {
                sub_new = malloc(sizeof(sub_node));
                if (main_new->sub_link == NULL)
                    main_new->sub_link = sub_new;
                else
                    sub_pre->link = sub_new;
                fseek(fp, 1, SEEK_CUR);
                fscanf(fp, " %[^;]", str);
                strcpy(sub_new->filename, str);
                fseek(fp, 1, SEEK_CUR);
                fscanf(fp, " %[^;]", str);
                sub_new->word_count = atoi(str);
                sub_new->link=NULL;
                sub_pre = sub_new;
                delete_element(head,sub_new-> filename);
                count--;
            }
            switch (main_new->word[0]) // Check the first Character
            {
            case 'a' ... 'z': // Lowercase
                idx = main_new->word[0] - 'a';
                printf("idx-> %d\n", idx);
                break;
            case 'A' ... 'Z': // Uppercase
                idx = main_new->word[0] - 'A';
                break;
            default:
                idx = 26;
                break;
            }
            if (arr[idx].link == NULL)
                arr[idx].link = main_new;
            else
            {
                maintemp = arr[idx].link;
                while (maintemp->link != NULL)
                {
                    maintemp = maintemp->link;
                }
                maintemp->link = main_new;
            }
        }
        fseek(fp, 1, SEEK_CUR);
    }
    print_list(*head);
    create_database(*head,arr);
}
void delete_element(Slist **head, char element[])
{
    Slist *temp = *head, *prev = *head;
    if (*head == NULL)
    {
    }
    else if (strcmp((*head)->filename, element) == 0)
    {
        temp = (*head)->link;
        free(*head);
        *head = temp;
    }
    else
    {
        while(temp!=NULL)             // traverse using temp
        {
            if(strcmp(temp->filename,element)==0)
            {
                prev->link=temp->link;
                free(temp);
            }
            prev=temp;
            temp=temp->link;
        }
    }
}
