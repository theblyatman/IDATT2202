#include <stdio.h>
#include <stdlib.h>

void oppgave1(){
    int x = 42;
    int *p = &x;

    printf("%d\n", x);  // Selve verdien 42
    printf("%p\n", &x); // addressen til x
    printf("%p\n", p);  // addressen som er lagret i pointeren (altså addressen til x)
    printf("%d\n", *p); // Selve verdien pointen peker på (derefrencing)
    printf("%p\n", &p); // Addressen til pointeren
    printf("%zu\n", sizeof(x)); //4 bytes, int;
    printf("%zu\n", sizeof(p));  //8 byttes, størrelsen på selve pointeren. 
}

void oppgave2(){
    int a = 10;
    int b = 20;

    int *p = &a;
    int *q = p;

    *p = 30;
    *q += 5;
    // a tilsvarer nå 35

    printf("%d %d\n", a, b); //35 20

    p = &b;
    *p = 50;
    // b tilsvarer 50 nå

    printf("%d %d\n", a, b); // 35 50
    printf("%d %d\n", *p, *q); //50 35
}

void change1(int x){
    x = 50;
}

void change2(int *x){
    *x = 100;
}

void oppgave3(){
    int number = 10;

    change1(number);
    printf("%d\n", number); //10, fordi funksjonen endra den lokale variabelen inni change1, og ikke variabelen number inni oppgave3()

    change2(&number); 
    printf("%d\n", number); //100, siden funksjonen fikk en pointer til number, så kan funksjonen endre variabelen inni oppgave3()
}

void swap(int *a, int *b){
    int buffer = *a;
    
    *a = *b;
    *b = buffer;
}

void oppgave4(){
    int a;
    int b;

    printf("Enter two integers: ");
    fflush(stdout);

    if (scanf("%d %d", &a, &b) != 2){
        fprintf(stderr, "Wrong format, use: <int> <int>");
        return;
    }

    printf("Before: %d %d\n", a, b);
    swap(&a, &b);
    printf("After: %d %d\n", a, b);  
}

void calculate(int a, int b, int *sum, int *product){
    *sum = a+b;
    *product = a*b;
}

void oppgave5(int argc, char *argv[]){
    if (argc != 3){
        fprintf(stderr, "Wrong number of cmd-line arguments");
        return;
    }
    int sum;
    int product;

    calculate(atoi(argv[1]), atoi(argv[2]), &sum, &product);

    printf("Sum: %d\nProduct: %d\n", sum, product);
}


void calculate2(int a, int b, int *min, int*max){
    *min = (a < b) ? a : b;
    *max = (a < b) ? b : a;
}


void oppgave6(int argc, char *argv[]){
    if (argc != 3){
        return;
    }

    int min;
    int max;

    calculate2(atoi(argv[1]), atoi(argv[2]), &min, &max);

    printf("Min: %d\nMax: %d\n", min, max);
}


void oppgave7(){
    int arr[] = {10, 20, 30, 40};
    int *p = arr; // peker på første element i arr: 10

    printf("%d\n", *p);  //verdien som pointeren peker på: 10
    printf("%d\n", *(p + 2)); //verdien inni pointeren + 2 (altså arr[2]): 30

    p++; // 20
    *p = 50; // Endrer arr[1] til 50;

    printf("%d\n", arr[1]); // 50
    printf("%d\n", p[1]); // 30
    printf("%zu\n", sizeof(arr)); // 16 bytes
    printf("%zu\n", sizeof(p)); // 8 bytes

    /*
    Forklar forskjellen mellom p++ og (*p)++.

    p++ - øker pointeren til neste element
    (*p)++ - øker verdien nåværende pointer peker på med 1
    */
}

void increment(void *args){
    int *value = args;

    (*value)++;
}

void oppgave8(){
    int x = 42;

    increment(&x);
    printf("%d\n", x);
    /*
    Forklar hvorfor en void * ikke kan derefereres direkte.

    Fordi kompilatoren må vite hvilken datatype som ligger bak pointeren for å kunne lese den riktig ved dereferencing.
    */
}


void oppgave9(){
    /*
    a) 
    int num = 0;
    int *p = &num;
    *p = 50;

    Pointeren peker ikke på en addresse enda, når vi dereferenser og setter en ny verdi (50), så vet ikke compiler hvilken addresse vi skal sende dette til

    b)
    int *p = NULL;
    int num = 0;
    p = &num
    printf("%d\n", *p);

    Når pointeren peker på NULL, så betyr det at den mangler en initalisert addresse som den peker på. Vi kan ikke derefrense noe som ikke har en addresse enda.

    c)
    int *get_number(void){
        static int number = 42;
        return &number;
    }

    int number lever på stack framen til get_number, når funksjonen returnerer vil lokale variabelen fjernes fra stack, og pointeren vil ende opp med å ikke peke på en gyldig addresse
    
    d)
    int arr[] = {10, 20, 30};
    int *p = arr + 2;

    printf("%d\n", *p);

    pointer out of bounds, array har bare 3 elementer (0-2), ved å skrive arr + 3 så peker den plutselig på arr[3] som er ikke innenfor arrays bounds
    */
}

void print_arguments(char **args){
    for (int i = 0; args[i] != NULL; i++){
        printf("Argument %d: %s\n", i, args[i]);
    }
}

int main(int argc, char *argv[]){
    //oppgave1();
    //oppgave2();
    //oppgave3();
    //oppgave4();
    //oppgave5(argc, argv);
    //oppgave6(argc, argv);
    //oppgave7();
    //oppgave8();
    char *args[] = {"ls", "-l", "/home", NULL};
    print_arguments(args);
    return 0;
}