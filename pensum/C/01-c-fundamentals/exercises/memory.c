#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
Oppgave 1

Consider a process address space for the following questions.
1. What is the stack used for? (3 pts)
    - Stack brukes til å håndtere ulike stackframes assosiert med functions, dette innebærer å holde kontrol på function calls, lokale variabler parametre og return point.
2. Write a snippet of C code that allocates an integer variable to the stack. Use not more than 2–3 lines of code. (2 pts)
    - int x = 10;
3. What is the heap used for? (3 pts)
    - Heap brukes til å lagre data som i dynamisk allokerte minne områder i prosessens addresse område. Krever managment.
4. Write a snippet of C code that allocates a region of memory of size 256 bytes to the heap. Use not more than 2–3 lines of code. (2 pts)
exam
    - void *region = malloc(256);
      free(region);
*/


/*
Oppgave 2

int global = 10;
int uninitialized;

int main(void){
    int local = 20;
    static int counter = 0;
    int *p = malloc(sizeof(int));

    *p = 30;

    free(p);
    return 0;
}
a) Identify the memory region associated with each of the following:   
global - Data
uninitialized - BSS
local - Stack
counter - BSS
p - Stack
*p - Heap

b) Forklar forskjellen mellom plasseringen til p og objektet p peker på.

Selve pointeren ligger på stack, men objektet pointeren peker på ligger på Heap
*/

/*
Oppgave 3

a) Predict the output without executing the program.

void counter(void){
    int a = 0;
    static int b = 0;

    a++;
    b++;

    printf("%d %d\n", a, b);
}

int main(void){  
    counter(); //1 1
    counter(); //1 2 
    counter(); //1 3

    return 0;
}

b) Explain the difference in scope and lifetime between a and b.

A og B har begge en lokal scope, altså tilgjengelige innen den kodeblokken de kjører i. Men a har lifetime på funksjonen-call, mens b har lifetime på kjøringen av hele programmet

*/


void oppgave4(void){
    int *ptr = malloc(sizeof(int));

    printf("Enter number: ");
    fflush(stdout);

    if (scanf("%d", ptr) != 1){
        fprintf(stderr, "Couldnt read int");
        free(ptr);
        return;
    }

    printf("Value: %d\nAddress: %p\n", *ptr, ptr);
    free(ptr);
}


void oppgave5(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong num of args");
        return;
    }

    int num = atoi(argv[1]);

    int *arr = calloc(num, sizeof(int));

    if (arr == NULL){
        fprintf(stderr, "Allocation failed\n");
        return;
    }


    for (int i = 1; i <= num; i++){
        arr[i-1] = i*i;
        printf("%d ", i*i);
    }

    free(arr);
}

void oppgave6(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong num of args");
        return;
    }

    size_t size = strlen(argv[1])+1;

    char *ptr = calloc(size, sizeof(char));
    snprintf(ptr, size, "%s", argv[1]);

    printf("Copy: %s\nAllocated bytes: %zu", ptr, size);
    free(ptr);
}

int *create_number(int value){
    int *ptr = malloc(sizeof(int));

    if (ptr == NULL){
        printf("Something went wrong");
        return NULL;
    }
    *ptr = value;
    return ptr;
}


void oppgave7(void){
    int *p = create_number(42);

    if (p == NULL){
        fprintf(stderr, "Allocation failed");
        return;
    }
    printf("%d: %p", *p, p);
    free(p);

    // Forklar hvorfor objektet fortsatt eksisterer etter at create_number() har returnert.
    // Fordi objektet befinner seg i heap, og blir ikke påvirket av at stack-frames fjernes etter return. Siden vi returnerer en pointer til dette objektet på heap så kan vi fortsatt bruke den i vår hovedfunksjon
}

/*
Oppgave 8;
int main(void){
    int *p = malloc(3); // Allokerer 3 bytes, int bruker 4 bytes. Hvis vi skal ha 3 * 4 bytes, så bør det være malloc(3*sizeof(int))

    **bør ha en kontrol om allokeringen lykkes før man går videre**

    for (int i = 0; i <= 3; i++){ //out of bounds: bør være i < 3
        p[i] = (i + 1) * 10; 
    }
    
    free(p);// Bør ikke dealokerer her, siden vi bruker det senere, linjen kan fjernes

    printf("%d %d %d\n", p[0], p[1], p[2]);

    free(p); **dobbel freeing gir undefined behavior

    return 0;
}
*/

void oppgave9(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong num of args");
        return;
    }
    
    int times = atoi(argv[1]);

    int *arr = calloc(times, sizeof(int));

    if (arr == NULL){
        fprintf(stderr, "Allocation failed");
        return;
    }
    
    printf("Inital: ");

    for (int i = 0; i < times; i++){
        printf("%d ", *(arr+i));
    }

    printf("\nModified: ");

    for (int i = 0; i < times; i++){
        *(arr+i) = i+1;
        printf("%d ", *(arr+i));
    }

    free(arr);
}

void oppgave10(){
    int *arr = calloc(3, sizeof(int));

    if (arr == NULL){
        fprintf(stderr, "Allocation failed");
        return;
    }

    printf("Before: ");

    for (int i = 0; i < 3; i++){
        arr[i] = 10*(i+1);
        printf("%d ", arr[i]);
    }

    int *newarr = realloc(arr, sizeof(int) * 5);

    if (newarr == NULL){
        fprintf(stderr, "Reallocation failed");
        free(arr);
        return;
    }

    printf("\nAfter: ");

    *(newarr+3) = 40;
    *(newarr+4) = 50;

    for (int i = 0; i < 5; i++){
        printf("%d ", newarr[i]);
    }   

    free(newarr);
}

int main(int argc, char *argv[]){
    //oppgave5(argc, argv);
    //oppgave6(argc, argv);
    //oppgave7();
    //oppgave9(argc, argv);
    oppgave10();
    return 0;
}