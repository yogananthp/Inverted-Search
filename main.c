/*
Name        : Yogananth P
Date        : 12-07-2025
Discription : This project creates an inverted index from text files. It validates input files, builds a hash table that maps words
    to the files they appear in and their counts, and includes a search function designed to allow users to search for words within 
    this index.

New validations
- create after create not possible
- update after upadate not possible
- update after create not possible
- create after update not possible 
*/
int create_flag = 0, update_flag = 0;
#include"main.h"
int main(int argc, char*argv[])
{
    Slist *lhead = NULL;
    hash_t arr[27];
    main_node *temp;
    int i, choice;
    validate_file(argv,&lhead);
    for(i=0;i<27;i++)
    {
        arr[i].link = NULL;
        arr[i].key = i;
    }
    while(1)
    {
        printf("1. Create Database\n2. Display\n3. Search\n4. Update\n5. Save\n6. Exit\n\nEnter your Choice: ");
        scanf("%d",&choice);
        switch(choice)
        {
            case 1:
                create_database(lhead,arr);
                // printf("%d\n",create_flag);
                break;
            case 2:
                display_hast(arr);
                break;
            case 3:
                search_word(arr);
                break;
            case 4:
                update(&lhead,arr);
                break;
            case 5:
                save_database(arr);
                break;
            case 6:
                return 0;
            default:
                printf("Invalid Choice, Try Again!\n");
                break;
        }
    }
}