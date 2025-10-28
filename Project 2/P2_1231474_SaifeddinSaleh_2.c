#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node *TNode;
struct Node{
    int Id;
    char Name[50];
    char Date[11];
    float Duration;
    int Performed;
    TNode left;
    TNode right;
};
void printMenu(TNode *T, TNode *nameTree, TNode *durationTree);
void loadTasks(TNode *T);
TNode insertNode(TNode T, int, char[], char[], float, int);
void addTask(TNode *T);
void printInOrder(TNode T);
TNode findMin(TNode T);
TNode deleteTask(TNode T, int);
int searchByName(TNode T, char[]);
void performTask(TNode *T);
TNode Find(int X,TNode T);
TNode insertName(TNode nameTree, int, char[], char[], float,int);
void insertIntoNameTree(TNode *nameTree, TNode T);
void printPerformedTasks(TNode T);
void printUnperformedTasks(TNode T);
int treeHeight(TNode T);
int treeNodes(TNode T);
int treeLeaves(TNode T);
int treeInternalNodes(TNode T);
TNode insertNodeByDuration(TNode nameTree, int, char[], char[], float,int);
void insertIntoDurationTree(TNode *durationTree, TNode T);
void makeEmpty(TNode T);
int main()
{
    TNode T = NULL;
    TNode nameTree = NULL;
    TNode durationTree=NULL;
    printMenu(&T, &nameTree, &durationTree);
    return 0;
}
void printMenu(TNode *T, TNode *nameTree, TNode *durationTree){
    int operation = 0;
    char searchName[50];
    while(operation!=10){
        printf("1. Load Tasks File.\n");
        printf("2. Add a New Task.\n");
        printf("3. Delete a Task.\n");
        printf("4. Search for a Task.\n");
        printf("5. Perform a Task.\n");
        printf("6. View Unperformed Tasks.\n");
        printf("7. View Performed Tasks.\n");
        printf("8. Restructure the Tasks BST.\n");
        printf("9. View the tasks BST info.\n");
        printf("10. Exit.\n");
        printf("Enter your choice:\n");
        scanf("%d", &operation);
        int height = treeHeight(*T);
        int size = treeNodes(*T);
        int leaves = treeLeaves(*T);
        int internalNodes = treeInternalNodes(*T);
        int X;
        int restructure;
        switch(operation){
        case 1:
            loadTasks(T);
            printInOrder(*T);
            break;
        case 2:
            addTask(T);
            break;
        case 3:
            printf("Enter the task id: \n");
            scanf("%d", &X);
            if(Find(X, *T)==NULL){
                printf("Task not found or already deleted!\n");
            }
            else{
                *T = deleteTask(*T, X);
                printf("Task has been deleted successfully!\n");
            }
            break;
        case 4:
            printf("Enter the name of the task you want to search for: \n");
            getchar();
            fgets(searchName, 50, stdin);
            searchName[strlen(searchName)-1] = '\0';
            if(!searchByName(*T, searchName)){
                printf("Task not found!\n");
            }
            break;
        case 5:
            performTask(T);
            break;
        case 6:
            *nameTree=NULL;
            insertIntoNameTree(nameTree, *T);
            printf("Unperformed tasks sorted by name: \n");
            printUnperformedTasks(*nameTree);
            break;
        case 7:
            printf("Performed tasks: \n");
            printPerformedTasks(*T);
            break;
        case 8:
            printf("How do you want to rebuild the tree?\n");
            printf("1- Name\n");
            printf("2- Duration\n");
            scanf("%d", &restructure);
            if(restructure==1){
                *nameTree=NULL;
                insertIntoNameTree(nameTree, *T);
                makeEmpty(*T);
                *T=NULL;
                *T=nameTree;
                printInOrder(*nameTree);
            }
            else if(restructure==2){
                *durationTree=NULL;
                insertIntoDurationTree(durationTree, *T);
                makeEmpty(*T);
                *T=NULL;
                *T=durationTree;
                printInOrder(*durationTree);
            }
            else{
                printf("Invalid input!\n");
                break;
            }
            break;
        case 9:
            printf("Tree height: %d, Tree size: %d, Tree leaves: %d, Tree internal nodes: %d.\n", height, size, leaves, internalNodes);
            break;
        case 10:
            printf("GoodBye!\n");
            operation=10;
            break;
        default:
            printf("Invalid input!\n");
        }
    }
    printInOrder(*T);
}
void loadTasks(TNode *T){
    FILE *ptr_in = fopen("tasks.txt", "r");
    if (ptr_in==NULL) {
        printf("Error opening file or file is empty!\n");
        return;
    }
    char line[100];
    while(fgets(line, sizeof(line), ptr_in)!=NULL){
        char *token = strtok(line, "#");
        int ID = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            ID = ID*10+(token[i]-48);
        }
        token = strtok(NULL, "#");
        char name[50];
        strcpy(name, token);
        token = strtok(NULL,"#");
        char date[11];
        strcpy(date, token);
        token = strtok(NULL,"#");
        float duration= atof(token);
        *T = insertNode(*T, ID, name, date, duration, 0);
    }
    printf("Tasks loaded successfully!\n");
    fclose(ptr_in);
}
TNode insertNode(TNode T, int id, char name[50], char date[11], float duration, int performed){
    if(T==NULL){
        TNode newTask = (TNode)malloc(sizeof(struct Node));
        if(newTask==NULL){
            printf("No enough memory!\n");
            return NULL;
        }
        newTask->Id = id;
        strcpy(newTask->Name, name);
        strcpy(newTask->Date, date);
        newTask->Duration = duration;
        newTask->left = NULL;
        newTask->right=NULL;
        newTask->Performed=performed;
        return newTask;
        }
    else if(T->Id>id){
        T->left = insertNode(T->left, id, name, date, duration, performed);
    }
    else if(T->Id<id){
        T->right = insertNode(T->right, id, name, date, duration, performed);
    }
    return T;

}
TNode insertNodeByDuration(TNode T, int id, char name[50], char date[11], float duration, int performed){
    if(T==NULL){
        TNode newTask = (TNode)malloc(sizeof(struct Node));
        if(newTask==NULL){
            printf("No enough memory!\n");
            return NULL;
        }
        newTask->Id = id;
        strcpy(newTask->Name, name);
        strcpy(newTask->Date, date);
        newTask->Duration = duration;
        newTask->left = NULL;
        newTask->right=NULL;
        newTask->Performed=performed;
        return newTask;
        }
    else if(T->Duration>duration){
        T->left = insertNodeByDuration(T->left, id, name, date, duration, performed);
    }
    else if(T->Duration<duration){
        T->right = insertNodeByDuration(T->right, id, name, date, duration, performed);
    }
    return T;

}
void addTask(TNode *T){
    int id;
    float duration;
    char name[50];
    char date[11];
    printf("Enter task id: \n");
    scanf("%d", &id);
    getchar();
    printf("Enter task name: \n");
    fgets(name, 50, stdin);
    name[strlen(name)-1] = '\0';
    printf("Enter task date: \n");
    fgets(date, 11, stdin);
    date[strlen(date)-1] = '\0';
    printf("Enter task duration:\n");
    scanf("%f", &duration);
    getchar();
    *T = insertNode(*T, id, name, date, duration, 0);
    printf("Task added successfully!\n");
}
void printInOrder(TNode T){
    if (T==NULL)return;
    printInOrder(T->left);
    printf("ID: %d, Name: %s, Date: %s, Duration: %.2f\n", T->Id, T->Name, T->Date, T->Duration);
    printInOrder(T->right);
}
TNode findMin(TNode T){
    if(T==NULL) return NULL;
    while(T->left!=NULL)
        T=T->left;
    return T;
}
TNode deleteTask(TNode T, int X){
    if(T==NULL){
        printf("Task not found!\n");
        return NULL;
    }
    if(X<T->Id){
        T->left=deleteTask(T->left, X);
    }
    else if(X>T->Id){
        T->right=deleteTask(T->right, X);
    }
    else{
        if(T->left != NULL && T->right != NULL){
            TNode tmp = findMin(T->right);
            T->Id = tmp->Id;
            strcpy(T->Name,tmp->Name);
            strcpy(T->Date,tmp->Date);
            T->Duration = tmp->Duration;
            T->right = deleteTask(T->right, X);
        }
        else{
            TNode tmp = T;
            if(T->left==NULL){
                T = T->right;
            }
            else if(T->right==NULL){
                T = T->left;
            }
            free(tmp);
        }
    }
    return T;
}
int searchByName(TNode T, char name[50]){
    int found = 0;
    if(T==NULL){
      return found;
    }
    if (strcmp(T->Name, name)==0){
        printf("Task has been searched for successfully!\n");
        printf("Task ID: %d, Task Name: %s, Task Date: %s, Task Duration: %.2f\n", T->Id, T->Name, T->Date, T->Duration);
        found=1;
    }
    int foundleft = searchByName(T->left, name);
    int foundright = searchByName(T->right, name);
    return found||foundleft||foundright;
}
void performTask(TNode *T){
    int ID;
    printf("Enter the ID of the task to perform: \n");
    scanf("%d", &ID);
    TNode task = Find(ID, *T);
    if(task==NULL){
        printf("Task could not be found!\n");
        return;
    }
    task->Performed=1;
    printf("Task has been performed successfully!\n");
    printf("Task ID: %d, Task Name: %s, Task Date: %s, Task Duration: %.2f\n", task->Id, task->Name, task->Date, task->Duration);
    return;
}
void printPerformedTasks(TNode T){
    if(T==NULL)return;
    printPerformedTasks(T->left);
    if(T->Performed==1){
        printf("ID: %d, Name: %s, Date: %s, Duration: %.2f\n", T->Id, T->Name, T->Date, T->Duration);
    }
    printPerformedTasks(T->right);
}
void printUnperformedTasks(TNode T){
    if(T==NULL)return;
    printUnperformedTasks(T->left);
    if(T->Performed==0){
        printf("ID: %d, Name: %s, Date: %s, Duration: %.2f\n", T->Id, T->Name, T->Date, T->Duration);
    }
    printUnperformedTasks(T->right);
}
TNode Find(int X,TNode T){
    if(T==NULL)
        return NULL;
    else if(X<T->Id)
        return Find(X,T->left);
    else if(X>T->Id)
        return Find(X,T->right);
    else
        return T;
}
TNode insertName(TNode nameTree, int id, char name[50], char date[11], float duration, int performed){
    if(nameTree==NULL){
        TNode nameNode = (TNode)malloc(sizeof(struct Node));
        if(nameNode==NULL){
            printf("Not enough space!\n");
            return NULL;
        }
        nameNode->Id=id;
        strcpy(nameNode->Name, name);
        strcpy(nameNode->Date, date);
        nameNode->Duration=duration;
        nameNode->right=NULL;
        nameNode->left=NULL;
        nameNode->Performed=performed;
        return nameNode;
    }
    else if(strcmp(nameTree->Name, name)>0){
        nameTree->left = insertName(nameTree->left, id, name, date, duration, performed);
    }
    else if(strcmp(nameTree->Name, name)<0){
        nameTree->right = insertName(nameTree->right, id, name, date, duration, performed);
    }
    return nameTree;
}
void insertIntoNameTree(TNode *nameTree, TNode T){
    if(T==NULL){
        return;
    }
    *nameTree = insertName(*nameTree, T->Id, T->Name, T->Date, T->Duration,T->Performed);
    insertIntoNameTree(nameTree, T->left);
    insertIntoNameTree(nameTree, T->right);
}
int treeHeight(TNode T){
    if(T==NULL) return 0;
    int leftHeight = treeHeight(T->left);
    int rightHeight = treeHeight(T->right);
    return (leftHeight>rightHeight?leftHeight:rightHeight)+1;
}
int treeNodes(TNode T){
    if(T==NULL) return 0;
    return 1+treeNodes(T->left)+treeNodes(T->right);
}
int treeLeaves(TNode T){
    if(T == NULL) return 0;
    if(T->left==NULL && T->right==NULL) return 1;
    return treeLeaves(T->left)+treeLeaves(T->right);
}
int treeInternalNodes(TNode T){
    if(T==NULL) return 0;
    if(T->left!=NULL || T->right!=NULL){
        return 1+treeInternalNodes(T->left)+treeInternalNodes(T->right);
    }
    return 0;
}
void insertIntoDurationTree(TNode *durationTree, TNode T){
    if(T==NULL){
        return;
    }
    *durationTree = insertNodeByDuration(*durationTree, T->Id, T->Name, T->Date, T->Duration,T->Performed);
    insertIntoDurationTree(durationTree, T->left);
    insertIntoDurationTree(durationTree, T->right);
}
void makeEmpty(TNode T){
    if(T==NULL){
        return;
    }
    makeEmpty(T->left);
    makeEmpty(T->right);
    free(T);
}
