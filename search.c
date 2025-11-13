#include"main.h"
int search_word(hash_t arr[])
{
    char word[25];
    int i;
    printf("Enter the Word to search: ");
    scanf("%s",word);
    main_node *main_temp;
    sub_node *sub_temp;
    const char* header_format = "%-5s    %-25s %-12s %-30s%-12s\n";
    const char* data_format =   "%-5d    %-25s %-12d %-30s%-12d\n";
    const char* sub_data_format = "%48s%-30s%-12d\n";
    switch(word[0])                             // Check the first Character
    {
        case 'a'...'z':                         // Lowercase
            i = word[0] - 'a';
            break;
        case 'A'...'Z':                         // Uppercase
            i = word[0] - 'A';
            break;
        default:
            i = 26;
            break;
    }
    if(arr[i].link!=NULL)
    {
        printf("------------------------------------------------------------------------------------------\n");
        printf(header_format, "Index", "Word", "File Count", "File Name", "Word Count");
        printf("------------------------------------------------------------------------------------------\n");
        main_temp = arr[i].link;
        while(main_temp!=NULL)
        {
            if(strcmp(main_temp->word,word)==0)
            {
                sub_temp = main_temp->sub_link;
                printf(data_format, i, main_temp->word, main_temp->file_count, sub_temp->filename, sub_temp->word_count);
                if(sub_temp->link!=NULL)
                {
                    sub_temp = sub_temp->link;
                    while(sub_temp!=NULL)
                    {
                        printf(sub_data_format, "", sub_temp->filename, sub_temp->word_count);
                        sub_temp = sub_temp->link;
                    }
                }
                printf("------------------------------------------------------------------------------------------\n\n");
                return SUCCESS;
            }
            main_temp = main_temp->link;
        }
    }
    printf("\nINFO: Word \"%s\" Not Found In The Database\n\n",word);
}