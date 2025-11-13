#include"main.h"
int save_database(hash_t arr[])
{
    char file_name[20];
    while(1)
    {
        printf("\nEnter the file name to create database: ");
        scanf("%s",file_name);
        if(strstr(file_name,".txt")==NULL)
            printf("ERROE: Enter A Valid File Name With .txt Extension\n");
        else
            break;
    }
    int i;
    FILE *fp = fopen(file_name,"w");
    main_node *main_temp;
    sub_node *sub_temp;
    const char* data_format =   "#%d;%s;%d;";
    const char* sub_data_format = "%s;%d;";
    for(i=0;i<27;i++)
    {
        if(arr[i].link!=NULL)
        {
            main_temp = arr[i].link;
            while(main_temp!=NULL)
            {
                sub_temp = main_temp->sub_link;
                fprintf(fp,data_format, i, main_temp->word, main_temp->file_count);
                while(sub_temp!=NULL)
                {
                    fprintf(fp,sub_data_format, sub_temp->filename, sub_temp->word_count);
                    sub_temp = sub_temp->link;
                }
                fprintf(fp,"%s","#\n");
                main_temp = main_temp->link;
            }
        }
    }
    fclose(fp);
    printf("\nINFO: Database %s Is Created Successfully\n\n",file_name);
}