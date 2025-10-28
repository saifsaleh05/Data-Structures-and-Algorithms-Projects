#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node *task;
struct node {
    int id;
    char name[50];
    char date[15];
    float duration;
    task next;
};
typedef struct nodeS* PtrToNode;
typedef PtrToNode Stack;
struct nodeS {
    task Element;
    PtrToNode Next;
};
void printMenu(task , Stack, task *);
void loadTask(task *head);
void printTask(task head);
void addTask(task *head, int, char[], char[], float);
int isEmpty(task head);
void deletetask(task *head, int);
int searchById(task head, int);
int searchByName(task head, char[]);
Stack CreateStack();
int IsEmpty(Stack);
void Pop(Stack);
void Push(task,Stack);
task Top(Stack);
void MakeEmpty(Stack);
void performTask(task *head, int, Stack S);
void printStack(Stack S);
void removetask(task *head, int);
void undoLastTask(Stack S, task *head, task *undoneTasks);
void viewPerformedTasks(Stack S);
void generate_Report(task head, Stack S, task undoneTasks);
task returnedSearchById(task head, int Id);
task returnedSearchByName(task head, char Naem[50]);
int main() {
    task head = NULL;
    Stack S = CreateStack();
    task undoneTasks = NULL;
    printMenu(head, S, &undoneTasks);
    return 0;
}
void printMenu(task head, Stack S, task *undoneTasks){
    int operation = 0;
    while(operation!=10){
    printf("Choose operation number:\n");
    printf("1. Load Tasks File\n");
    printf("2. Add a New Task\n");
    printf("3. Delete a Task\n");
    printf("4. Search for a Task\n");
    printf("5. View Unperformed Tasks\n");
    printf("6. Perform a Task\n");
    printf("7. Undo Last Performed Task\n");
    printf("8. View Performed Tasks\n");
    printf("9. Generate Summary Report\n");
    printf("10. Exit\n");
    scanf("%d", &operation);
    int Id;
    int removeID;
    char Name[50];
    char Date[15];
    float Duration;
    int isValid=0;
    int searchid;
    char searchname[50];
    int op;
    int performId;
        switch(operation){
        case 1:
            printf("Loading tasks file...\n");
            loadTask(&head);
            printTask(head);
        break;
        case 2:
            printf("Enter task id:\n");
            scanf("%d", &Id);
            getchar();
            if(searchById(head,Id)==1){
                printf("The ID you entered is already used!\n");
                break;
            }
            printf("Enter task name:\n");
            fgets(Name, 50, stdin);
            Name[strlen(Name)-1] = '\0';
            if(searchByName(head,Name)==1){
                printf("This task already exists!\n");
                break;
            }
            printf("Enter task date:\n");
            fgets(Date, 15, stdin);
            Date[strlen(Date)-1] = '\0';
            printf("Enter task duration:\n");
            scanf("%f", &Duration);
            getchar();
            addTask(&head, Id, Name, Date, Duration);
            printf("Task added successfully!\n");
            break;
        case 3:
            if(isEmpty(head)==1){
                printf("The list is empty!\n");
                break;
            }
            else{
            printf("Enter the task ID you want to remove:\n");
            scanf("%d", &removeID);
            if(searchById(head,removeID)==1) deletetask(&head, removeID);
            else{
                printf("The ID you entered is invalid!\n");
                break;
            }
        }
        printf("Task has been deleted successfully!\n");
            break;
        case 4:
            printf("1-Enter task ID\n");
            printf("2-Enter task name\n");
            printf("3-Exit\n");
            scanf("%d", &op);
            if(op==1){
                printf("Please enter task ID:\n");
                scanf("%d", &searchid);
                task temp2=returnedSearchById(head,searchid);
                if(temp2){
                    printf("Task has been searched for successfully!\n");
                    printf("ID: %d, Name: %s, Date: %s, Duration: %.1f hours\n", temp2->id, temp2->name, temp2->date, temp2->duration);
                    break;
                }
                printf("The ID you entered is invalid!\n");
                break;
            }
            else if(op==2){
                getchar();
                fgets(searchname, 50, stdin);
                searchname[strlen(searchname)-1] = '\0';
                task temp2=returnedSearchByName(head, searchname);
                if(temp2){
                    printf("Task has been searched for successfully!\n");
                    printf("ID: %d, Name: %s, Date: %s, Duration: %.1f hours\n", temp2->id, temp2->name, temp2->date, temp2->duration);
                    break;
                }
                printf("The name you entered is invalid!\n");
                break;
            }
            else if(op==3) break;
            else{
                printf("Invalid input!\n");
                break;
            }
            break;
        case 5:
            printf("Tasks List:\n");
            printTask(head);
            break;
        case 6:
            printf("Enter the Id of the task that you want to perform:\n");
            scanf("%d", &performId);
            if(searchById(head,performId)!=1){
                printf("Invalid ID!\n");
                break;
            }
            else{
                performTask(&head, performId, S);
                printf("Task has been performed successfully\n");
            }
            break;
        case 7:
            undoLastTask(S,&head, &undoneTasks);
            break;
        case 8:
            viewPerformedTasks(S);
            break;
        case 9:
            generate_Report(head, S, undoneTasks);
            printf("Report generated successfully!\n");
            break;
        case 10:
            printf("GoodBye!\n");
            operation=10;
            break;

        default:
            printf("Invalid input!\n");
    }
    }
}
void loadTask(task *head) {
    FILE *ptr_in = fopen("tasks.txt", "r");
    if (ptr_in==NULL) {
        printf("Error opening file or file is empty!\n");
        return;
    }

    char line[100];
    while(fgets(line, sizeof(line), ptr_in)){
        task newTask = (task)malloc(sizeof(struct node));
        if (isEmpty(newTask)) {
            printf("There no enough space in the memory!\n");
            fclose(ptr_in);
            return;
        }
        char *token = strtok(line, "#");
        newTask->id = atoi(token);
        token = strtok(NULL, "#");
        strcpy(newTask->name, token);
        token = strtok(NULL, "#");
        strcpy(newTask->date, token);
        token = strtok(NULL, "#");
        newTask->duration = atof(token);
        newTask->next = *head;
        *head = newTask;
    }

    fclose(ptr_in);
}
void addTask(task *head, int Id, char Name[50], char Date[15], float Duration){
   task addtask = (task)malloc(sizeof(struct node));
   if(isEmpty(addtask)){
    printf("No enough memory!\n");
    return;
   }
   addtask->id=Id;
   strcpy(addtask->name, Name);
   strcpy(addtask->date, Date);
   addtask->duration=Duration;
   addtask->next= *head;
   *head=addtask;
   return;
}
void printTask(task head) {
    if(isEmpty(head)){
        printf("The list is empty!\n");
        return;
    }
    while (!isEmpty(head)) {
        if(head->id!=0)
            printf("\nID: %d, Name: %s, Date: %s, Duration: %.1f hours\n", head->id, head->name, head->date, head->duration);
        head = head->next;
    }
}
void deletetask(task *head, int Id){
    task temp=*head;
    if(temp->id==Id){
        *head = temp->next;
        free(temp);
        return;
    }
    task prev = temp;
    temp = temp->next;
    while(temp!=NULL && temp->id!=Id){
        prev = temp;
        temp = temp->next;
    }
    prev->next=temp->next;
    free(temp);
}
void removetask(task *head, int Id){
    task temp=*head;
    if(temp->id==Id){
        *head = temp->next;
        return;
    }
    task prev = temp;
    temp = temp->next;
    while(temp!=NULL && temp->id!=Id){
        prev = temp;
        temp = temp->next;
    }
    prev->next=temp->next;
}
int isEmpty(task head){
    return head == NULL;
}
int searchById(task head, int Id){
    while(!isEmpty(head)){
        if(head->id==Id) return 1;
        head = head->next;
    }
    return 0;
}
task returnedSearchById(task head, int Id){
    while(!isEmpty(head)){
        if(head->id==Id) return head;
        head = head->next;
    }
    return head;
}

int searchByName(task head, char Name[50]){
    while(!isEmpty(head)){
        if(strcmp(head->name, Name)==0) return 1;
        head = head->next;
    }
    return 0;
}

task returnedSearchByName(task head, char Name[50]){
    while(!isEmpty(head)){
        if(strcmp(head->name, Name)==0) return head;
        head = head->next;
    }
    return head;
}

Stack CreateStack(){
    Stack S;
    S = (Stack)malloc(sizeof(struct nodeS));
    if(S==NULL){
    printf("Out of space!");
    return;
    }
    S->Next = NULL;
    MakeEmpty(S);
    return S;
}
void Pop(Stack S){
    if(IsEmpty(S)){
    printf("Empty stack");
    return;
    }
    PtrToNode firstCell=S->Next;;
    S->Next = S->Next->Next;
    free(firstCell);

}
task Top(Stack S){
    if(!IsEmpty(S))
    return S->Next->Element;
    printf("Empty stack");
    return NULL;
}
void Push(task X, Stack S){
    PtrToNode temp;
    temp = (Stack)malloc(sizeof(struct nodeS));
    if(temp == NULL){
    printf("Out of space!");
    return;
    }
    else{
    temp->Element = X;
    temp->Next = S->Next;
    S->Next = temp;
    }
}
int IsEmpty(Stack S){
    return S->Next == NULL;
}
void MakeEmpty(Stack S){
    if(S==NULL){
    printf("Out of space!");
    return;
    }
    else{
    while(!IsEmpty(S))
    Pop(S);
    }
}
void performTask(task *head, int Id, Stack S){
    if(isEmpty(head)){
        printf("The list is empty!\n");
        return;
    }
    task ptr = *head;
    while(ptr->id!=Id){
        ptr = ptr->next;
    }
    Push(ptr, S);
    removetask(head, Id);
}
void printStack(Stack S){
    Stack temp = CreateStack();
    while(!IsEmpty(S)) {
        task element = Top(S);
        printf("ID: %d, Name: %s, Date: %s, Duration: %.1f hours\n", element->id, element->name, element->date, element->duration);
        Pop(S);
        Push(element, temp);
    }
    while(!IsEmpty(temp)) {
        task element = Top(temp);
        Pop(temp);
        Push(element, S);
    }
}
void undoLastTask(Stack S, task *head, task *undoneTasks) {
    if (IsEmpty(S)) {
        printf("There are no tasks to undo!\n");
        return;
    }
    task undone = Top(S);
    Pop(S);
    undone->next = *head;
    *head = undone;
    addTask(undoneTasks, undone->id, undone->name, undone->date, undone->duration);
    printf("Last task undone and re-added to task list");
    printTask(undone);
}
void viewPerformedTasks(Stack S){
    if(IsEmpty(S)){
        printf("There are no performed tasks!\n");
        return;
    }
    Stack temp = CreateStack();
    while(!IsEmpty(S)){
        task element = Top(S);
        Pop(S);
        Push(element, temp);
    }
    printStack(temp);
    while(!IsEmpty(temp)){
        task element = Top(temp);
        Pop(temp);
        Push(element, S);
    }
}
void generate_Report(task head, Stack S, task undoneTasks){
    FILE *ptr_out = fopen("Report.txt", "w");
    if (ptr_out==NULL)s{
        printf("Error opening report file!\n");
        return;
    }
    fprintf(ptr_out, "======= TASKS REPORT =======\n\n");
    fprintf(ptr_out, "UNPERFORMED TASKS:\n");
    task current = head;
    if (isEmpty(current))
        fprintf(ptr_out, "No unperformed tasks!\n");
    while (current != NULL){
        fprintf(ptr_out, "ID: %d, Name: %s, Date: %s, Duration: %.1f hrs\n", current->id, current->name, current->date, current->duration);
        current = current->next;
    }
    fprintf(ptr_out, "\n");
    fprintf(ptr_out, "PERFORMED TASKS:\n");
    Stack temp = CreateStack();
    while (!IsEmpty(S)){
        task t = Top(S);
        Pop(S);
        fprintf(ptr_out, "ID: %d, Name: %s, Date: %s, Duration: %.1f hrs\n",t->id, t->name, t->date, t->duration);
        Push(t, temp);
    }
    while (!IsEmpty(temp)){
        task t = Top(temp);
        Pop(temp);
        Push(t, S);
    }
    fprintf(ptr_out, "\n");
    fprintf(ptr_out, "UNDONE TASKS:\n");
    current = undoneTasks;
    if (isEmpty(current))
        fprintf(ptr_out, "There are no undone tasks!\n");
    while (current != NULL){
        if(current->id!=0)
            fprintf(ptr_out, "ID: %d, Name: %s, Date: %s, Duration: %.1f hrs\n",current->id, current->name, current->date, current->duration);
        current = current->next;
    }

    fclose(ptr_out);
}

