#ifndef INVERT_H
#define INVERT_H
#include "type.h"

Status validate_filenames(int argc,char* argv[],filelist** head);
Status create_database(filelist** head,main_node* arr[]);
int get_index(char ch);
Status create_mainnode(main_node** new_main,char *word);
Status create_subnode(sub_node** new_sub,char *filename);
Status display_database(main_node* arr[]);
Status search_database(main_node* arr[]);
Status update_database(filelist** head,main_node* arr[]);
Status save_database(main_node* arr[]);

#endif