#include<stdio.h>
#include"invert.h"

int db_flag=0;
filelist* head=NULL;

int main(int argc,char* argv[])
{
     if(validate_filenames(argc,argv,&head)==failure)
     {
       // printf("files are mot present\n");
        return failure;
     }
     main_node *arr[HASHSIZE]={NULL};
     int choice;
    
   while(1)
   {
     printf(" 1.create database\n 2.display database\n 3.search database\n 4.save database\n 5.update database\n 6.exit\n");
     printf("enter the choice: ");
     scanf("%d",&choice);
      switch(choice)
      {
         case 1:
            if(db_flag==1)
            {
               printf("ERROR:database already created");
               break;
            }
            if(create_database(&head,arr)==success)
            {
               db_flag=1;
               
            }
            break;
           
         case 2:
            display_database(arr);
            break;
         case 3:
            search_database(arr);
            break;
         case 4:
            save_database(arr);
            break;
         case 5:
            if(db_flag==1)
            {

               printf("Error: Database already created/updated\n");
               break;
            }
            if(update_database(&head,arr)==success){
               db_flag=1;
            }
            break;
         case 6:
            return success;
         default:
            printf("Invalid choice, please try again");

      }
   };
}
