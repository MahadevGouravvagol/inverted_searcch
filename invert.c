#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include"invert.h"
#include"type.h"

//validating file names .txt or not

Status validate_filenames(int argc,char* argv[],filelist** head)
{
    // i=0;
    // while(argv)
    if(argc<2)
    {
        printf("files are not present\n");
        return failure;
    }

    for(int i=1;i<argc;i++)
    {
        char *dot=strchr(argv[i],'.');
        if(dot==NULL || strcmp(dot,".txt")!=0)
        {
            printf("%s is not .txt file",argv[i]);
            continue;
        }

        FILE *fptr=fopen(argv[i],"r");
        if(fptr==NULL)
        {
            printf("%s file is not present",argv[i]);
            continue;
        }
          

        if(fgetc(fptr)==EOF)
        {
            printf("%s file is empty\n",argv[i]);
            fclose(fptr);
            continue;
        }
           
        filelist *f_temp=*head;
        int duplicate=0;
        while(f_temp!=NULL)
        {
            if(strcmp(argv[i],f_temp->filename)==0)
            {
                printf("%s file is duplicate\n",argv[i]);
                duplicate=1;
                break;
            }
            f_temp=f_temp->link;
        }
        if(duplicate==1)
        {
            fclose(fptr);
            continue;
        }
            
        

        filelist *newnode=malloc(sizeof(filelist));
        if(newnode==NULL)
        {
            return failure;
        }
        strcpy(newnode->filename,argv[i]);
        newnode->link=NULL;

        if(*head==NULL)
        {
            *head=newnode;
        }
        else
        {
            filelist *f_temp=*head;
            while(f_temp->link!=NULL)
            {
                f_temp=f_temp->link;
            }
            f_temp->link=newnode;
        }
        //check file duplicate or not
        

    }
    filelist *f_temp=*head;
    while(f_temp!=NULL)
    {
        f_temp=f_temp->link;
      //  printf("%s ",f_temp->filename);
    }
    
    return success;
}

int get_index(char ch)
{
    int index;

    if(ch>='A' && ch<='Z')
    {
        index=ch-'A';
    }
    else if(ch>='a' && ch<='z')
    {
        index=ch-'a';
    }
    else
    {
        index=26;
    }
       
    return index;
}
Status create_mainnode(main_node** new_main,char *word)
{
    *new_main=malloc(sizeof(main_node));
    if(*new_main==NULL)
    {
        printf("ERROR:memory not allocated\n");
        return failure;
    }
    strcpy((*new_main)->word,word);
    (*new_main)->f_count=1;
    (*new_main)->sub_link=NULL;
    (*new_main)->m_link=NULL;
    return success;
}

Status create_subnode(sub_node** new_sub,char *filename)
{
    *new_sub=malloc(sizeof(sub_node));
    if(*new_sub==NULL)
    {
        printf("Error:memory not allocated\n");
        return failure;
    }
    strcpy((*new_sub)->f_name,filename);
    (*new_sub)->word_count=1;
    (*new_sub)->s_link=NULL;
    return success;
}



Status create_database(filelist** head,main_node* arr[])
{
    filelist *f_temp=*head;
    while(f_temp!=NULL)
    {
        FILE *fptr=fopen(f_temp->filename,"r");
        if(fptr==NULL)
        {
            printf("ERROR:file is not opened\n");
            return failure;
        }
        char word[WORDSIZE];
        while(fscanf(fptr,"%29s",word)==1)
        {
            // to get the index value
            int index=get_index(word[0]);
            
            if(arr[index]==NULL)
            {
                 
                main_node *new_main=NULL;
                sub_node *new_sub=NULL;
            
                if(create_mainnode(&new_main,word)==failure)
                {
                    printf("Error:mainnode was not created\n");
                    fclose(fptr);
                    return failure;
                }
                if(create_subnode(&new_sub,f_temp->filename)==failure)
                {
                    printf("Error:subnode was not created\n");
                    fclose(fptr);
                    return failure;
                }
                new_main->sub_link=new_sub;
                arr[index]=new_main;
            }
            else
            {
                main_node *m_temp=arr[index];
                while(m_temp!=NULL)
                {
                    if(strcmp(m_temp->word,word)==0)
                        break;
                    m_temp=m_temp->m_link;
                }
                if(m_temp)
                {
                    sub_node *s_temp=m_temp->sub_link;
                    while(s_temp!=NULL)
                    {
                        if(strcmp(s_temp->f_name,f_temp->filename)==0)
                        {
                            break;
                        }
                        s_temp=s_temp->s_link;
                    }
                    if(s_temp)
                    {
                        s_temp->word_count++;
                    }
                    else
                    {
                        sub_node* new_sub=NULL;
                        if(create_subnode(&new_sub,f_temp->filename)==failure)
                        {
                            printf("Error:fails to create subnode\n");
                            fclose(fptr);
                            return failure;
                        }
                        sub_node* s_temp=m_temp->sub_link;
                        while(s_temp->s_link!=NULL)
                        {
                            s_temp=s_temp->s_link;
                        }
                        s_temp->s_link=new_sub;
                        m_temp->f_count++;
                    }
                }
                else
                {
                    main_node* new_main=NULL;
                    sub_node* new_sub=NULL;
                    if(create_mainnode(&new_main,word)==failure)
                    {
                        printf("Error: fails to create mainnode\n");
                        fclose(fptr);
                        return failure;
                    }
                    if(create_subnode(&new_sub,f_temp->filename)==failure)
                    {
                        printf("Error: fails to create subnode\n");
                        fclose(fptr);
                        return failure;
                    }
                    
                    new_main->sub_link=new_sub;
                    m_temp=arr[index];
                    while(m_temp->m_link!=NULL)
                    {
                        m_temp=m_temp->m_link;
                    }
                    m_temp->m_link=new_main;
                }
            }
           

        
        }
        fclose(fptr);
        f_temp=f_temp->link;
    }
    printf("database created successfully\n");
    return success;
}

Status display_database(main_node* arr[])
{
    printf("\nIndex\tWord\t\tFile count\tFile name(wordcount)\n");
    printf("..............................................................\n");
    for(int i=0;i<27;i++)
    {
        if(arr[i]==NULL)
            continue;

        main_node* m_temp=arr[i];
        while(m_temp)
        {
            printf("%d\t%s\t\t%d\t\t",i,m_temp->word,m_temp->f_count);

            sub_node* s_temp=m_temp->sub_link;
            while(s_temp!=NULL)
            {
                printf("%s\t%d\t",s_temp->f_name,s_temp->word_count);
                s_temp=s_temp->s_link;
            }
            m_temp=m_temp->m_link;
            printf("\n");
        }
    }
    return success;
}
Status search_database(main_node* arr[])
{
    char word[WORDSIZE];
    printf("enter the word to search\n");
    scanf("%s",word);

    int index=get_index(word[0]);
    //printf("%d",index);
    
    if(arr[index]==NULL)
    {
        printf("word not found\n");
        return failure;
    }
    else
    {
        main_node* m_temp=arr[index];
        while(m_temp)
        {
            if(strcmp(m_temp->word,word)==0)
            {
                break;
            }
            m_temp=m_temp->m_link;
        }
        if(m_temp==NULL)
        {
            printf("word not found\n");
            return failure;
        }

        printf("\nword %s present in %d files\n",m_temp->word,m_temp->f_count);

        sub_node* s_temp=m_temp->sub_link;
        while(s_temp!=NULL)
        {
            printf("in %s -> %d times\n",s_temp->f_name,s_temp->word_count);
            s_temp=s_temp->s_link;
        }
    }
    return success;

}
Status save_database(main_node* arr[])
{
    char db_filename[FILESIZE];
    printf("enter the filename\n");
    scanf("%s",db_filename);

    char *dot=strchr(db_filename,'.');
    if(dot==NULL || strcmp(dot,".txt")!=0)
    {
        printf("filename must end with .txt\n");
        return failure;
    }

    FILE *fptr=fopen(db_filename,"w");
    if(fptr==NULL)
    {
        printf("Unable to open database file\n");
        return failure;
    }

    for(int i=0;i<27;i++)
    {
        main_node* m_temp=arr[i];
        if(m_temp==NULL)
        {
            continue;
        }
        fprintf(fptr,"#%d;%s;%d;",i,m_temp->word,m_temp->f_count);
        sub_node* s_temp=m_temp->sub_link;
        while(s_temp!=NULL)
        {
            fprintf(fptr,"%s;%d;",s_temp->f_name,s_temp->word_count);
            s_temp=s_temp->s_link;
        }
        fprintf(fptr,"#\n");
        
        m_temp=m_temp->m_link;
       
    }
    fclose(fptr);
    printf("database saved successfully\n");
    return success;
}
Status update_database(filelist** head,main_node* arr[])
{
    char db_filename[FILESIZE];
    printf("enter the database file name\n");
    scanf("%s",db_filename);
    char *dot=strchr(db_filename,'.');
    if(dot==NULL ||strcmp(dot,".txt")!=0)
    {
        printf("database file must be end with .txt");
        return failure;
    }
    FILE* fptr=fopen(db_filename,"r");
    if(fptr==NULL)
    {
        printf("file was not present");
        return failure;
    }
    if(fgetc(fptr)==EOF)
    {
        printf("Error:database file is empty\n");
        fclose(fptr);
        return failure;
    }
    fseek(fptr,0,SEEK_SET);
    char ch;
    fscanf(fptr,"%c",&ch);
    //printf("%c\n",ch);
    if(ch!='#')
    {
        printf("Invalid file: due to file must be starts with #\n");
        fclose(fptr);
        return failure;
    }

    fseek(fptr,-2,SEEK_END);
    fscanf(fptr,"%c",&ch);
    //printf("%c",ch);
    if(ch!='#')
    {
        printf("Invaild file:due to file must end with #\n");
        fclose(fptr);
        return failure;
    }

    rewind(fptr);

    int index,file_count;
    char word[WORDSIZE];
    while(!feof(fptr))
    {
        if(fscanf(fptr," #%d;%[^;];%d;",&index,word,&file_count)!=3)
        {
            break;
        }

        main_node* new_main=NULL;
        sub_node* new_sub=NULL;

        if(create_mainnode(&new_main,word)==failure)
        {
            printf("unable to creatte main node\n");
            fclose(fptr);
            return failure;
        }
        new_main->f_count=file_count;

        sub_node *s_temp=NULL;

        for(int i=0;i<file_count;i++)
        {
            char filename[FILESIZE];
            int word_count;

            if(fscanf(fptr,"%[^;];%d;",filename,&word_count)!=2)
                return failure;
            //to remove duplicate file
            filelist* f_temp=*head;
            filelist* f_prev=NULL;

            while(f_temp)
            {
                if(strcmp(f_temp->filename,filename)==0)
                {
                    if(f_prev==NULL)
                    {
                        *head=(*head)->link;
                    }
                    else
                    {
                        f_prev->link=f_temp->link;
                    }
                    free(f_temp);
                    break;
                }
                f_prev=f_temp;
                f_temp=f_temp->link;
            }
            if(create_subnode(&new_sub,filename)==failure)
            {
                printf("fails to create subnode\n");
                fclose(fptr);
                return failure;
            }
            new_sub->word_count=word_count;

            //link subnode
            if(new_main->sub_link==NULL)
            {
                new_main->sub_link = new_sub;
                s_temp = new_sub;
            }
            else
            {
                s_temp->s_link = new_sub;
                s_temp = s_temp->s_link;
            }
            
        }
        // consuming # and \n at last in line
        fscanf(fptr, "#\n");

        if(arr[index] == NULL){
            arr[index] = new_main;
        }
        else{
            main_node* m_temp = arr[index];

            while(m_temp->m_link != NULL)
                m_temp = m_temp->m_link;

            m_temp->m_link = new_main;
        }

    }
    fclose(fptr);

    if(*head != NULL){
        if(create_database(head,arr) == failure)
            return failure;
    }

    printf("Database updated Successfully\n");
    return success;
}

