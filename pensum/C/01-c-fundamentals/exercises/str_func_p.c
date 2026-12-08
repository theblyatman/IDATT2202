#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Oppgave 1
typedef struct Student{
    char name[32];
    int age;
    char grade;
} Student;

void oppgave1(){
    Student stud = {"Nikita", 21, 'A'};
    
    printf("Name: %s\nAge: %d\nGrade %c", stud.name, stud.age, stud.grade);
}

//Oppgave 2
typedef struct {
    int pid;
    int priority;
} Process;

void oppgave2(){
    Process prc = {.pid = 100, .priority = 3};
    Process *ptr = &prc;

    printf("Before: PID=%d, Priority=%d\n", ptr->pid, ptr->priority);

    ptr->priority = 5;

    printf("After: PID=%d, Priority=%d\n", ptr->pid, ptr->priority);

    //b) Forklar forskjellen mellom . og ->.
    // : . brukes til å endre en attribut direkte gjennom en variabel, mens -> brukes til å endre en attribut gjennom en pointer.
}

//Oppgave 3
/*
    typedef struct {
        int value;
    } Counter;

    void change1(Counter c){
        c.value = 50;
    }

    void change2(Counter *c){
        c->value = 100;
    }

    int main(void){
        Counter c = {10};

        change1(c);
        printf("%d\n", c.value); // 10

        change2(&c);
        printf("%d\n", c.value); // 100;

        return 0;
    }

Siden functions i c er pass by value, så betyr det at man får en kopi av variabelen man sender inn med mindre det er en pointer.
Dermed vil change1, kun endre den lokale c variabelen i sin stack frame, ikke variabelen som finnes i main. Mens change2, får en pointer, og kan dermed endre variabelen. 
 */

//Oppgave 4

typedef struct User{
    char name[40];
    int age;
} User;

void read_user(User *u){
    printf("Enter name and age: ");
    fflush(stdout);

    if (fscanf(stdin, "%31s %d", u->name, &u->age) != 2){
        fprintf(stderr, "Error: wrong format");
        return;
    }
}

void print_user(const User *u){
    fprintf(stdout, "Name: %s\nAge: %d\n", u->name, u->age);
}

void oppgave4(){
    User u;

    read_user(&u);
    print_user(&u);
}


//Oppgave 5
Process *create_process(int pid, int priority){
    Process *prc = malloc(sizeof(Process));

    if (prc == NULL){
        return NULL;
    }

    prc->pid = pid;
    prc->priority = priority;

    return prc;
}

void oppgave5(){
    Process *prc = create_process(100, 5);

    if (prc == NULL){
        fprintf(stderr, "Allocation failed");
        return;
    }
    
    printf("PID: %d\nPriority: %d\n", prc->pid, prc->priority);
}


//Oppgave 6

Process processes[] = {
    {100, 3},
    {101, 5},
    {102, 1}
};

void print_processes(Process *arr, int n){
    for (int i = 0; i < n; i++){
        if (3 <=(arr+i)->priority){
            printf("PID: %d, Priority: %d\n", (arr+i)->pid, (arr+i)->priority);
        }
    }
}

void oppgave6(){
    print_processes(processes, sizeof(processes) / sizeof(Process));
}

//Oppgave 7

typedef struct {
    int id;
    int start;
    int end;
} Task;

void print_task(void *arg){
    Task *task = (Task *)arg;

    printf("Task ID: %d\nStart: %d\nEnd: %d\n", task->id, task->start, task->end);
}

void oppgave7(){
    Task t = {1, 10, 100};

    print_task(&t);
}


//Oppgave 8
int add(int a, int b){
    return a + b;
}

int multiply(int a, int b){
    return a * b;
}

void oppgave8(){
    int (*operation)(int, int);

    operation = add;
    printf("Addition: %d\n", operation(10, 5));

    operation = multiply;
    printf("Multiplication: %d\n", operation(10, 5));
}


//Oppgave 9

int sub(int a, int b){
    return a - b;
}

void oppgave9(int argc, char *argv[]){
    if (argc != 4){
        return;
    }

    int (*operation)(int, int);

    if (strcmp(argv[1], "add") == 0){
        operation = add;
    } else if (strcmp(argv[1], "sub") == 0){
        operation = sub;
    } else{
        return;
    }

    int a = atoi(argv[2]);
    int b = atoi(argv[3]);

    printf("Result: %d\n", operation(a, b));
}

//Oppgave 10
typedef struct {
    int start;
    int end;
    int result;
} Task1;


void *worker(void *arg){
    Task1 *task = (Task1 *)arg;
    
    for (int i = task->start; i<= task->end; i++){
        task->result+=i;
    }
    return NULL;
}


void oppgave10(){
    Task1 t = {1, 100, 0};

    worker(&t);

    printf("Result: %d\n", t.result);
}


int main(int argc, char *argv[]){
    //oppgave1();
    //oppgave2();
    //oppgave4();
    //oppgave5();
    //oppgave6();
    //oppgave7();
    //oppgave8();
    //oppgave9(argc, argv);
    oppgave10();
    return 0;

}