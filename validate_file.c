#include"main.h"
int validate_file(char*argv[],Slist **head)
{
    FILE *fp;
    Slist *temp,*new;
    int i=1,file_data_count,file_dup_flag=0;
    while(argv[i]!=NULL)
    {
        file_dup_flag = 0; 
        temp = *head;                                           // Reset temp with the head
        if(strstr(argv[i],".txt")==NULL)                        // check if it is .txt file
        {
            printf("INFO: %s Is Not A Valid FILE\n\n",argv[i]);
            i++;
            continue;
        }
        if((fp = fopen(argv[i],"r"))==NULL)                     // Check if the file is present or not
        {
            printf("INFO: FILE %s Not FOUND\n\n",argv[i]);
            i++;
            continue;
        }
        fseek(fp,0,SEEK_END);
        file_data_count = ftell(fp);
        if(file_data_count == 0)                                // Check if the file has any content or not
        {
            printf("INFO: FILE %s Contains No Data\n\n",argv[i]);
            i++;
            fclose(fp); 
            continue;
        }
        fclose(fp);                                             // Close the File
        if(*head != NULL)                                       // Check for the Dduplicates
        {
            while(temp != NULL) 
            {
                if(strcmp(temp->filename,argv[i])==0)
                {
                    printf("INFO: FILE %s Is A Duplicate File\n\n",argv[i]);
                    file_dup_flag = 1;
                    break;
                }
                temp=temp->link;
            }
        }
        if(!file_dup_flag)                                      // If it is not an duplicate File then update the Slist
        {
            new = malloc(sizeof(Slist));
            if (new == NULL) 
            { 
                printf("ERROR: Malloc failed for new node\n\n");
                return FAILURE; 
            }
            strcpy(new->filename,argv[i]);
            new->link=NULL;
            if(*head==NULL) 
            {
                *head=new;
            }
            else 
            {
                temp = *head; 
                while(temp->link!=NULL)
                {
                    temp=temp->link;
                }
                temp->link=new;
            }
            printf("INFO: FILE %s Is Added to the List Successfully\n\n",argv[i]);
        }
        i++;
    }
    return SUCCESS;
}