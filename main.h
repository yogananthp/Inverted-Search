#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define SUCCESS 1;
#define FAILURE 0;

typedef struct node
{
    int word_count;
    char filename[20];
    struct node* link;
}sub_node;

typedef struct node1
{
    int file_count;
    char word[25];
    struct node* sub_link;
    struct node1* link;
}main_node;

typedef struct t
{
    int key;
    struct node1* link;
}hash_t;

typedef struct node2
{
    char filename[20];
    struct node2* link;
}Slist; 

void print_list(Slist *head);
int validate_file(char**,Slist**);
int create_database(Slist*,hash_t*);
int save_database(hash_t*);
int search_word(hash_t*);
int display_hast(hash_t*);
int update(Slist**, hash_t*);  
void delete_element(Slist**,char*);