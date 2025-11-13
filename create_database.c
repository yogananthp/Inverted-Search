#include"main.h"
extern int create_flag, update_flag;
int create_database(Slist *head,hash_t arr[])
{
    if(create_flag)
    {
        printf("\nINFO: Create Database Cant be executed Multiple Times.\n\n");
        return FAILURE;
    }
    if(update_flag)
    {
        printf("\nINFO: After Update, Create Database Is Not Possible\n\n");
        return FAILURE;
    }
    FILE *fp;
    char str[20];
    int idx,subfound=0,word_added=0;
    create_flag = 1;
    main_node *main_new,*maintemp,*main_pre;
    sub_node *sub_new,*subtemp,*sub_pre;
    while(head!=NULL)                                   // Traverse till the SL file is equal to null
    {
        fp = fopen(head->filename,"r");                 // Open each file
        while((fscanf(fp,"%s",str))==1)
        {
            switch(str[0])                              // Check the first Character
            {
                case 'a'...'z':                         // Lowercase
                    idx = str[0] - 'a';
                    break;
                case 'A'...'Z':                         // Uppercase
                    idx = str[0] - 'A';
                    break;
                default:
                    idx = 26;
                    break;
            }
            main_new = malloc(sizeof(main_node));       // Create a main node
            if(arr[idx].link==NULL)
            {
                sub_new = malloc(sizeof(sub_node));     // If the hash array index is NULL update directly
                arr[idx].link = main_new;
                main_new->file_count = 1;
                strcpy(main_new->word,str);
                main_new->sub_link = sub_new;
                main_new->link = NULL;
                sub_new->word_count = 1;
                strcpy(sub_new->filename,head->filename);
                sub_new->link = NULL;
            }
            else                                        // Else traverse
            {
                maintemp = arr[idx].link;
                while(maintemp!=NULL)                   // Till main node gets NULL
                {
                    if(strcmp(maintemp->word,str)==0)   // Check if the main node contains the word already
                    {
                        subtemp = maintemp->sub_link;
                        while(subtemp!=NULL)            // if the word is found traverse the subnode to check it is same file
                        {
                            if(strcmp(subtemp->filename,head->filename)==0)
                            {
                                subtemp->word_count++;
                                subfound = 1;
                                word_added = 1;
                                break;
                            }
                            sub_pre = subtemp;
                            subtemp = subtemp->link;
                        }
                        if(!subfound)                   // if the file is not found, then it should be an new file, so create new subnode
                        {
                            sub_new = malloc(sizeof(sub_node));
                            sub_pre->link = sub_new;    
                            strcpy(sub_new->filename,head->filename);
                            sub_new->word_count = 1;
                            sub_new->link = NULL;
                            (maintemp->file_count)++;
                            word_added  = 1;
                        }
                    }
                    if(word_added)
                        break;
                    main_pre = maintemp;
                    maintemp = maintemp->link;
                }
                if(!word_added)                         // If the main node dosent contain the word then creat a new main node 
                {
                    sub_new = malloc(sizeof(sub_node));
                    main_pre->link = main_new;          // Link the new main node with the previouos main node
                    main_new->file_count = 1;
                    strcpy(main_new->word,str);
                    main_new->sub_link = sub_new;
                    main_new->link = NULL;
                    sub_new->word_count = 1;
                    strcpy(sub_new->filename,head->filename);
                    sub_new->link = NULL;
                }
            }
            subfound = 0;
            word_added = 0;
        }
        printf("INFO: FILE %s Is Added To The Database Successfully\n\n",head->filename);
        fclose(fp);                                     // Close the present file
        head=head->link;                                // Update the head -> move to the next file
    }
}