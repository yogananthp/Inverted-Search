#include"main.h"
int display_hast(hash_t arr[])
{
    int i;
    
    main_node *main_temp;
    sub_node *sub_temp;
    const char* header_format = "%-5s    %-25s %-12s %-30s%-12s\n";
    const char* data_format =   "%-5d    %-25s %-12d %-30s%-12d\n";
    const char* sub_data_format = "%48s%-30s%-12d\n";
    printf("------------------------------------------------------------------------------------------\n");
    printf(header_format, "Index", "Word", "File Count", "File Name", "Word Count");
    printf("------------------------------------------------------------------------------------------\n");
    for(i=0;i<27;i++)
    {
        if(arr[i].link!=NULL)   
        {
            main_temp = arr[i].link;
            while(main_temp!=NULL)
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
                main_temp = main_temp->link;
            }
        }
    }
    printf("------------------------------------------------------------------------------------------\n\n");    
}