//Student Name: Aseel Hamed
//Student ID: 1231891
//Student section: 3

#include <stdio.h>
#include <stdlib.h>
struct Task{
    int ID;
    char name[150] ;
    char date[15] ;
    float duration;
    int status; // 1 for preformed and 0 for unpreformed
    struct Task*left; // 2 pointers
    struct Task*right;
};
 int currentmode=0 ; // sort mode : 0 for id ,1 for name , 2 for date , 3 for duration
struct Task* loadTaskFile(struct Task* myTree);
struct Task* FindbyID(struct Task* myTree,int ID);
struct Task* addNewTaskbyID(struct Task* myTree);
struct Task* restrucreTreeByMood(struct Task* myTree,int mode);
struct Task* InsertByName(struct Task* myTree ,int ID,char name[],char date[],float duration,int status);
struct Task* InsertBydate(struct Task* myTree ,int ID,char name[],char date[],float duration,int status);
struct Task* InsertByID(struct Task* myTree ,int ID,char name[],char date[],float duration,int status);
struct Task* InsertByDuration(struct Task* myTree ,int ID,char name[],char date[],float duration,int status);
struct Task* FindMin(struct Task* myTree) ;
struct Task* DeletebyID(struct Task* myTree ,int ID);
struct Task* FindbyName(struct Task* myTree,char name[]);
struct Task* makeEmpty(struct Task* myTree);
struct Task* tranfertasks( struct Task* myTree,int mode,struct Task* restrucredTree);

int main()
{
   struct Task* myTree = NULL;
      int choice;
      int structuremode=0;
      int id=0;
    printf(" \n| Task Manegment System |\n\n");
     printf("\nyou can start with chooosing 1 to load the tasks or chooosing 2 to add Tasks \n\n");
    do{

        printf("\nMenu Options:\n\n");
        printf("1.Load Task File\n2.Add a New Task\n3.Delete a Task\n4.Search For a Task\n5.Perform a Task \n6.View Unpreformed Tasks\n7.View preformed Tasks\n8.Restructure the Task BST\n9.View the task BST info \n10.Exit\n ");
        printf("\nEnter your choice: ");
        scanf("%d",&choice);

        switch(choice){
    case 1:
       myTree = loadTaskFile(myTree);
        if (myTree == NULL)
           printf("Empty Tree\n");
      else {
            printf("\nList of Tasks:\n");
    printf("ID\tName\t\t\t\tDate\t\tDuration (hours)\tStatus ( 0-> UnPreformed , 1->Preformed)\n");
    PrintTree(myTree);
      }
        break;
    case 2:
           myTree = addNewTaskbyID(myTree);

        break;

    case 3:
        printf("Enter Task id to remove:");
        scanf("%d",&id);
        myTree = DeletebyID(myTree,id);
        printf("The operation is Done\n");

        break;
    case 4:
        myTree=restrucreTreeByMood(myTree,1);
           SearchForTask(myTree);
           myTree=restrucreTreeByMood(myTree,currentmode);
        break;

    case 5:
             myTree=restrucreTreeByMood(myTree,0);
             performTask(myTree);
             myTree=restrucreTreeByMood(myTree,currentmode);
        break;
    case 6:
            myTree=restrucreTreeByMood(myTree,1);

             if (myTree == NULL)
           printf("Empty Tree\n");
             else {
           printf("ID\tName\t\t\t\tDate\t\tDuration (hours)\tStatus ( 0-> UnPreformed , 1->Preformed)\n");
             viewUnpreformedTask(myTree);
          }
             myTree=restrucreTreeByMood(myTree,currentmode);

        break;
    case 7:
           myTree=restrucreTreeByMood(myTree,0);
           if (myTree == NULL)
           printf("Empty Tree\n");
             else {
           printf("ID\tName\t\t\t\tDate\t\tDuration (hours)\tStatus ( 0-> UnPreformed , 1->Preformed)\n");
           viewPreformedTask(myTree);
          }

             myTree=restrucreTreeByMood(myTree,currentmode);
        break;
    case 8:
        printf("Structure modes:\n");
         printf("1.Sorting by ID\n2.Sorting by Name\n3.Sorting by Date\n4.Sorting by Duration\n");
         printf("Enter the mode number:");
         scanf("%d",&structuremode);
         myTree=restrucreTreeByMood(myTree,(structuremode-1));
         currentmode=structuremode-1;
        if (myTree == NULL)
    printf("Empty Tree\n");
      else {
    printf("ID\tName\t\t\t\tDate\t\tDuration (hours)\tStatus ( 0-> UnPreformed , 1->Preformed)\n");
    PrintTree(myTree);
      }

        break;
    case 9:
            printf("size is: %d\n",countTasks(myTree));
            printf("Number of leaves  is: %d\n",countLeaves(myTree));
            printf("height is: %d\n",countHeight(myTree));
            printf("Number of internal nodes is: %d\n",countInternal(myTree));
        break;
    case 10:
           myTree= makeEmpty(myTree);
        printf("Tree Deleted\n");
        printf("Exiting Programe ...");
        exit(0);
         break;
    default :
        printf("This choice is not in the menu ... try again\n ");
        break;
        }



    }while(choice!=10);

    return 0;
}

struct Task* makeEmpty(struct Task* myTree){ // to free all the tree
if(myTree!=NULL)
{
    makeEmpty(myTree->left);
    makeEmpty(myTree->right);
    free(myTree);
}
return NULL;
}

struct Task* loadTaskFile(struct Task* myTree)
{
    FILE *input = fopen("tasks.txt", "r");
    if (input == NULL) {
    printf("Error: Could not open tasks.txt\n");
    return myTree;
     }
    int count=0;
    int id;
    float duration;
    char name[100];
    char date[15];
    char line[300];
    while(fgets(line, sizeof(line), input) != NULL)// it keeps reading data until there is no data in the file (fgets returns a pointer)
    {
       char *p=strtok(line,"#"); // a pinter to split the string depending on #
       id=atoi(p);          //convert string to int
        p=strtok(NULL,"#");
        strcpy(name,p);
        p=strtok(NULL,"#");
        strcpy(date,p);
        p=strtok(NULL,"#");
        duration=atof(p);       //convert string to float

       myTree=InsertByID(myTree,id,name,date,duration,0);
       count++;

    }
 if (count<50){
    printf("you must have a least 50 tasks in the file\n");
    fclose(input);
    return myTree;}
 else
    printf("\nTasks loaded successfully\n");

 fclose(input);
 return myTree;

}
void PrintTree(struct Task* myTree) // InOrder traversal
{

    if (myTree != NULL)
    {
        PrintTree(myTree->left);
        printf("|%d\t| %-25s\t| %s\t| %.2f\t\t\t|%d\n",myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status); // -25 gives a field for 25-character starting  to write the string from the left and then adds spaces
        PrintTree(myTree->right);
    }

}
struct Task* addNewTaskbyID(struct Task* myTree)
{
    if (currentmode!=0)
        myTree=restrucreTreeByMood(myTree,0);
    int id;
    float duration;
    char name[150];
    char date[15];
    printf("Enter task ID: ");
    scanf("%d",&id);
    if(FindbyID(myTree,id)!=NULL)
    {
        printf("ID: %d is aready in the list ... Try another one\n ");
        return myTree;
    }
    getchar();// to remove the space after scanf
    printf("Enter task name: ");
    fgets(name,150,stdin);
    int len = strlen(name);
    if (len>0 &&name[len-1]=='\n') // to remove the new line that fgets have
        name[len-1]='\0';
    printf("Enter task date with the format DD/MM/YYYY: ");
    scanf("%s",date);
    printf("Enter task duration: ");
    scanf("%f",&duration);

    myTree=InsertByID(myTree,id,name,date,duration,0);
     printf("\nTask added successfully\n");

      myTree=restrucreTreeByMood(myTree,currentmode);
return myTree;
};
struct Task* FindbyID(struct Task* myTree,int ID) // to find a task  with id x in the tree or return null
{
  if (myTree==NULL)
        return NULL;
  else if (ID <myTree->ID)
   return FindbyID(myTree->left,ID);
  else if(ID>myTree->ID )
  return FindbyID(myTree->right,ID);
  else
    return myTree;
}

struct Task* DeletebyID(struct Task* myTree ,int ID)
{
 if (currentmode!=0)
    myTree=restrucreTreeByMood(myTree,0);
    struct Task* TmpCell;

    if (myTree==NULL){
        printf("Task not found\n");
        return myTree;}
    else if(ID <myTree->ID)       // go to the left
        myTree->left= DeletebyID(myTree->left,ID);
    else if(ID >myTree->ID)
        myTree->right= DeletebyID(myTree->right,ID); // go to the right
    else// found the ID we want to delete
        if(myTree->left&&myTree->right) // if the wanted node has 2 children
        {
            TmpCell=FindMin(myTree->right);            // replace the smallest in right subtree (just exchange the values)
            myTree->ID= TmpCell->ID;
           strcpy(myTree->name,TmpCell->name);
           strcpy(myTree->date,TmpCell->date);
            myTree->duration= TmpCell->duration;
            myTree->status= TmpCell->status;

            myTree->right= DeletebyID(myTree->right,myTree->ID);
        }

        else      // if the wanted node has 1 or 0 children
        {
            TmpCell=myTree;
            if(myTree->left==NULL)// handle the 0 children case
                myTree=myTree->right;
            else if (myTree->right==NULL)
                myTree=myTree->left;
            free(TmpCell);
        }


   myTree=restrucreTreeByMood(myTree,currentmode);
    return myTree;

}
struct Task* FindMin(struct Task* myTree) // to find min value in the tree using recursion
{
  if (myTree==NULL)
        return NULL;
  else if (myTree->left==NULL)
  return myTree;
  else
    return FindMin(myTree->left );

}
struct Task* restrucreTreeByMood(struct Task* myTree,int mode)// mode the type of sorting we want to restrucre the tree with it
{
    struct Task* restrucredTree=NULL;
    if(myTree==NULL)
        return NULL;
   restrucredTree= tranfertasks(myTree,mode,restrucredTree);
    makeEmpty(myTree);
    return restrucredTree;
};
struct Task* tranfertasks( struct Task* myTree,int mode,struct Task* restrucredTree)
{
    if (myTree==NULL)
        return restrucredTree;

    if (myTree != NULL) {
           restrucredTree=tranfertasks(myTree->left,mode,restrucredTree);

          switch (mode)
          {
          case 0:
            restrucredTree= InsertByID(restrucredTree,myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);
            break;
             case 1:
            restrucredTree= InsertByName(restrucredTree,myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);
            break;
             case 2:
            restrucredTree= InsertBydate(restrucredTree,myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);
            break;
             case 3:
            restrucredTree= InsertByDuration(restrucredTree,myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);
            break;
             default:
                printf("invalid mode \n");
          }
             restrucredTree=tranfertasks(myTree->right,mode,restrucredTree);
        }
        return restrucredTree;
}

struct Task* InsertByName(struct Task* myTree ,int ID,char name[],char date[],float duration,int status)
{
    if (myTree==NULL)
    {
        myTree =(struct Task*)malloc(sizeof(struct Task)); // if the tree is empty we creat the first Task;
        if (myTree==NULL)
            printf("Out of space");
        else
        {
            myTree->ID=ID;
            strcpy(myTree->name,name);
            strcpy(myTree->date,date);
            myTree->duration=duration;
            myTree->status=status;
            myTree->left=NULL;
            myTree->right=NULL;
        }
    }
else if(strcmp(name,myTree->name)<0)       // if there is tasks we need to find the position of the new task
   myTree->left=InsertByName(myTree->left,ID,name,date,duration,status);
else if(strcmp(name,myTree->name)>0)
   myTree->right=InsertByName(myTree->right,ID,name,date,duration,status); // if task is already in the list it will do nothing
return myTree;
}

struct Task* InsertBydate(struct Task* myTree ,int ID,char name[],char date[],float duration,int status)
{
    if (myTree==NULL)
    {
        myTree =(struct Task*)malloc(sizeof(struct Task)); // if the tree is empty we creat the first Task;
        if (myTree==NULL)
            printf("Out of space");
        else
        {
            myTree->ID=ID;
            strcpy(myTree->name,name);
            strcpy(myTree->date,date);
            myTree->duration=duration;
            myTree->status=status;
            myTree->left=NULL;
            myTree->right=NULL;
        }
    }
    else{

        if(strcmp(date,myTree->date)<0)       // if there is tasks we need to find the position of the new task
            myTree->left=InsertBydate(myTree->left,ID,name,date,duration,status);
        else if(strcmp(date,myTree->date)>0)
        myTree->right=InsertBydate(myTree->right,ID,name,date,duration,status);
        else           // if task is already in the list it will insert by id
        {
            if(ID<myTree->ID)
                 myTree->left=InsertBydate(myTree->left,ID,name,date,duration,status);
            else
                myTree->right=InsertBydate(myTree->right,ID,name,date,duration,status);
        }

    }

return myTree;
}

struct Task* InsertByDuration(struct Task* myTree ,int ID,char name[],char date[],float duration,int status)
{
    if (myTree==NULL)
    {
        myTree =(struct Task*)malloc(sizeof(struct Task)); // if the tree is empty we creat the first Task;
        if (myTree==NULL)
            printf("Out of space");
        else
        {
            myTree->ID=ID;
            strcpy(myTree->name,name);
            strcpy(myTree->date,date);
            myTree->duration=duration;
            myTree->status=status;
            myTree->left=NULL;
            myTree->right=NULL;
        }
    }
    else
    {
         if(duration <myTree->duration)       // if there is tasks we need to find the position of the new task
          myTree->left=InsertByDuration(myTree->left,ID,name,date,duration,status);
        else if(duration>myTree->duration)
            myTree->right=InsertByDuration(myTree->right,ID,name,date,duration,status);
            else                   // if task is already in the list it will insert by id
            {

                if(ID<myTree->ID)
                 myTree->left=InsertByDuration(myTree->left,ID,name,date,duration,status);
                else
                   myTree->right=InsertByDuration(myTree->right,ID,name,date,duration,status);
            }

    }

return myTree;
}
struct Task* InsertByID(struct Task* myTree ,int ID,char name[],char date[],float duration,int status)
{
    if (myTree==NULL)
    {
        myTree =(struct Task*)malloc(sizeof(struct Task)); // if the tree is empty we creat the first Task;
        if (myTree==NULL)
            printf("Out of space");
        else
        {
            myTree->ID=ID;
            strcpy(myTree->name,name);
            strcpy(myTree->date,date);
            myTree->duration=duration;
            myTree->status=status;
            myTree->left=NULL;
            myTree->right=NULL;
        }
    }
else if(ID <myTree->ID)       // if there is tasks we need to find the position of the new task
   myTree->left=InsertByID(myTree->left,ID,name,date,duration,status);
else if(ID >myTree->ID)
   myTree->right=InsertByID(myTree->right,ID,name,date,duration,status); // if task is already in the list it will do nothing
return myTree;
}
void SearchForTask(struct Task* myTree )
{
char name[100];
     getchar();
      printf("Enter Name :");
                fgets(name,150,stdin);
                int len = strlen(name);
                if (name[len-1]=='\n') // Removes the newline character at the end of the string name added by fgets() by replacing it with null
                   name[len-1]='\0';

               struct Task* p=FindbyName(myTree,name);
               if (p==NULL)
               printf("\nTask is not in the List");
               else
               {
                   printf(" Task Information:\n ");
                   printf("ID\tName\t\t\t\tDate\t\tDuration (hours)\tStatus ( 0-> UnPreformed , 1->Preformed)\n");
                    printf("|%d\t| %-25s\t| %s\t| %.2f\t\t\t|%d\n",p->ID,p->name,p->date,p->duration,p->status); // -25 gives a field for 25-character starting  to write the string from the left and then adds spaces

               }

};
struct Task* FindbyName(struct Task* myTree,char name[]) // to find a task  with id x in the tree or return null
{
  if (myTree==NULL)
        return NULL;
  else if (strcmp(name,myTree->name) <0)
   return FindbyName(myTree->left,name);
  else if(strcmp(name,myTree->name) >0)
  return FindbyName(myTree->right,name);
  else
    return myTree;
}
void performTask(struct Task* myTree )
{
    int id=0;
    getchar();
    printf("Enter  Task ID to preform :");
    scanf("%d",&id);

    struct Task* p=FindbyID(myTree,id);
    if (p==NULL)
    {
        printf("Task with ID %d not found.\n", id);
        return;
    }
    else if(p->status==1)
    {
        printf("Task with ID %d is already performed.\n", id);
    }
    else
    {
        p->status = 1;
        printf("Task with ID %d marked as performed successfully.\n", id);
    }

}

void viewUnpreformedTask(struct Task* myTree ){
     if (myTree==NULL)
        return;
    viewUnpreformedTask(myTree->left);
    if (myTree->status==0)
        printf("|%d\t| %-25s\t| %s\t| %.2f\t\t\t|%d\n",
               myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);

    viewUnpreformedTask(myTree->right);
}
void viewPreformedTask(struct Task* myTree ){
     if (myTree==NULL)
        return;
    viewPreformedTask(myTree->left);
    if (myTree->status==1)
        printf("|%d\t| %-25s\t| %s\t| %.2f\t\t\t|%d\n",
               myTree->ID,myTree->name,myTree->date,myTree->duration,myTree->status);

    viewPreformedTask(myTree->right);
}
int countTasks(struct Task* myTree)
{
    int count=0;
    if (myTree == NULL)
        return count;

    count+=countTasks(myTree->left);
    count++;
    count+=countTasks(myTree->right);
    return count;
}
int countLeaves(struct Task* myTree) {
    int count=0;
    if (myTree == NULL)
        return count;
    if (myTree->left==NULL&&myTree->right==NULL)
        count= 1;
   count+=countLeaves(myTree->left);
    count+=countLeaves(myTree->right);

    return count;
}
int countHeight(struct Task* myTree) {
    int left=0,right=0;
     int height=0;
    if (myTree==NULL)
        return height;        // if the tree is empty return 0
    left=countHeight(myTree->left);
    right=countHeight(myTree->right);

    if (left>right)
    {
        height=left+1;
         return height;
    }

    else
        {
        height=right+1;
         return height;
       }
}
int countInternal(struct Task* myTree) {
    int count=0;
    if (myTree == NULL)
        return count;
    if (myTree->left!=NULL||myTree->right!=NULL)
        count= 1;
   count+=countInternal(myTree->left);
    count+=countInternal(myTree->right);

    return count;
}
