#ifndef TYPE_H
#define TYPE_H

#define FILESIZE 30
#define WORDSIZE 30
#define HASHSIZE 27
#include<stdio.h>

typedef enum{
    success,
    failure
}Status;

typedef struct file
{
    char filename[FILESIZE];
    struct file* link;
}filelist;

typedef struct sub
{
    char f_name[FILESIZE];
    int word_count;
    struct sub* s_link;
}sub_node;

typedef struct main
{
    char word[WORDSIZE];
    int f_count;
    sub_node* sub_link;
    struct main* m_link;
}main_node;



#endif