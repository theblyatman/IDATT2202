#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
//Oppgave1
int main1(int argc, char *argv[]){

    if (argc != 3){
        fprintf(stdout, "Error: feil antal args\n");
        return 2;
    }

    int times = atoi(argv[1]);

    for (int i = 0; i < times; i++){
        printf("%s", argv[2]);
    }

    return 0;
}

//Oppgave 2
int main2(int argc, char *argv[]){
    
    printf("argc: %d\n", argc);

    for (int i = 0; i < argc; i++){
        printf("argv[%d]: [%s], length=%zu\n", i, argv[i], strlen(argv[i]));
    }
    
    printf("End marker: NULL\n");
    return 0;
}
//Forskjellen mellom argv[i] og argv[i][0] = argv[i] peker på i-antall component i selve command-line teksten, mens argv[i][0] peker på den først char i component nummer i
//Forskjellen mellom NULL og '\0' = NULL er manglende verdi, mens null terminator brukes i strenger for å vise at at en char[] sekvens med '\0' på slutten danner en streng
//Hvorfor sizeof(argv) ikke kan brukes til å finne antall argumenter. Argv er en pointer til først elementet i arrayet, den vil gi size = 8 bytes, fordi det er størrelsen på en vanlig pointer.


//Oppgave 3
int main3(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Error: feil argumenter");
        return 2;
    }

    int times = atoi(argv[1]);

    char buffer[100];

    printf("Enter a string: ");
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        fprintf(stderr, "Error: lesing mislykkes");
        return 2;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    for (int i = 0; i < times; i++){
        printf("%s\n", buffer);
    }
    return 0;
}

//Oppgave 4
int main4(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Usage: ./program <text>");
        return 1;
    }


    char *word = argv[1];
    int countspaces = 0;
    int length = strlen(word);

    for (int i = 0; i < length; i++){
        if (isspace(word[i])){
            countspaces++;
        }
    }
    fprintf(stdout, "Text: %s\nLength: %d\nSpaces: %d\n", word, length, countspaces);
    return 0;
}

//Oppgave 1
int main6(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Error: wrong number of parameters");
        return 2;
    }

    int times = atoi(argv[1]);
    char buffer[200];

    printf("Enter text: ");
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        fprintf(stderr, "Error: wrong number of parameters");
        return 2;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    for (int i = 0; i < times; i++){
        printf("%zu: %s\n", strlen(buffer), buffer);
    }
    return 0;
}


//Oppgave 2
int main7(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Feil antall args");
        return 2;
    }

    bool is_upper;

    if (strcmp(argv[1], "upper") == 0){
        is_upper = true;
    } else if (strcmp(argv[1], "lower") == 0){
        is_upper = false;
    }else {
        fprintf(stderr, "Not a valid cmd-line option");
        return 2;
    }

    int ch;

    while ((ch = fgetc(stdin)) != EOF){
        if (is_upper){
            fprintf(stdout, "%c", toupper(ch));
        } else{
            fprintf(stdout, "%c", tolower(ch));
        }
    }

    return 0;
}

//Oppgave 3
int main8(int argc, char *argv[]){

    if (argc != 2){
        fprintf(stderr, "Error: wrong number of args");
        return 2;
    }

    char buffer[64];
    char *name = argv[1];
    int age;
    float heigth;

    printf("Enter age and height: ");
    fflush(stdout);

    if (scanf("%d %f", &age, &heigth) != 2){
        fprintf(stderr, "Error: wrong format of input");
        return 2;   
    };

    int result = snprintf(buffer, sizeof(buffer), "User: %s, Age: %d, Height: %.2f\n", name, age, heigth);

    if (result < 0){
        fprintf(stderr, "Error: something went wrong");
        return 2;    
    }

    printf("%s", buffer);
    
    if (result >= sizeof(buffer)){
        fprintf(stderr, "Info Truncated");
    }

    return 0;
}

//Oppgave 4
int main9(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong number of args");
        return 2;
    }

    printf("Enter text: ");
    fflush(stdout);

    char buffer[200];
    char delimiter[] = " \t\n";
    char *searchword = argv[1];
    int occurrences = 0;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        fprintf(stderr, "Could't read input");
        return 2;  
    }

    char *token = strtok(buffer, delimiter);

    while (token != NULL){
        if (strcmp(token, searchword) == 0){
            occurrences++;
        }
        token = strtok(NULL, delimiter);
    }

    printf("Occurrences: %d\n", occurrences);
    return 0;
}

//Oppgave 5
int main10(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Error: wrong num of args");
        return 2;
    }

    char delimiter[] = " \t\n";
    char *token = strtok(argv[1], delimiter);

    char name[100];
    snprintf(name, sizeof(name),"%s", token);

    int age = atoi(strtok(NULL, delimiter));

    int increment;

    printf("Enter increment: ");
    fflush(stdout);

    if (scanf("%d", &increment) != 1){
        fprintf(stderr, "Error: wrong format for integer");
        return 2;
    }

    printf("%s: %d\n", name, age+increment);
    return 0;
}

//Oppgave 6
int main11(int argc, char *argv[]){
    if (argc != 3){
        fprintf(stderr, "Feil format på cmd-line variabler");
        return 2;
    }

    char buffer[300];
    char delimiter[] = " \n\t";

    printf("Enter Text: ");
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL){
        fprintf(stderr, "Kunne ikke lese setning fra stdin");
        return 2;
    }

    char *oldword = argv[1];
    char *newword = argv[2];

    char *token = strtok(buffer, delimiter);
    char resultbuffer[sizeof(buffer)] = "";

    while (token != NULL){
        if (strcmp(token, oldword) == 0){
            snprintf(resultbuffer, sizeof(resultbuffer), "%s%s ", resultbuffer, newword);
        } else{
            snprintf(resultbuffer, sizeof(resultbuffer), "%s %s ", resultbuffer, token);
        }
        token = strtok(NULL, delimiter);
    }

    printf("%s\n", resultbuffer);
    return 0;
}



//Oppgave 1
int main12(){
    
    FILE *file = fopen("numbers.txt", "w");

    if (file == NULL){
        fprintf(stderr, "Something went wrong");
        return 2;
    }

    for (int i = 1; i < 31; i++){
        fprintf(file, "%d\n", i);
    }

    fclose(file);
    return 0;
}

//Oppgave 2
int main13(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong number of cmd-line args");
        return 2;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL){
        fprintf(stderr, "Could open file %s", argv[1]);
        return 2;    
    }

    int ch;

    while ((ch = fgetc(file)) != EOF){
        fprintf(stdout, "%c", ch);
    }

    fclose(file);
    return 0;
}

//Oppgave 3
int main14(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong number of cmd-line args");
        return 2;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL){
        fprintf(stderr, "Could read file");
        return 2;    
    }

    int count = 0;
    int sum = 0;

    char buffer[50];

    while (fgets(buffer, sizeof(buffer), file) != NULL){
        count++;
        sum += atoi(buffer);
    }

    printf("Count: %d\nSum: %d\nAverage %.2f", count, sum, (float) sum / count);

    fclose(file);
    return 0;
}

//Oppgave 4
int main15(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Wrong number of cmd-line args");
        return 2;
    }

    FILE *file = fopen(argv[1], "a");

    if (file == NULL){
        fprintf(stderr, "Something went wrong");
        return 2;    
    }

    printf("Enter name: ");
    fflush(stdout);

    char name [40];
    fgets(name, sizeof(name), stdin);

    name[strcspn(name, "\n")] ='\0';

    printf("Enter age: ");
    fflush(stdout);
    
    int age;
    if (scanf("%d", &age) != 1){
        fprintf(stderr, "Age must be an integer");
        return 2;    
    }

    fprintf(file, "%s %d\n", name, age);

    fclose(file);
    return 0;
}

//Oppgave 5
int mai16(int argc, char *argv[]){
    if (argc != 3){
        fprintf(stderr, "Wrong number of cmd-line args");
        return 2;
    }

    FILE *fRead = fopen(argv[1], "r");
    FILE *fWrite = fopen(argv[2], "w");

    if (fRead == NULL){
        fprintf(stderr, "Could find file %s", argv[1]);
        return 2;   
    }

    int ch;

    while ((ch = fgetc(fRead)) != EOF){
        fputc(ch, fWrite);
    }

    fclose(fRead);
    fclose(fWrite);
    return 0;
}

//Oppgave 6
int main(int argc, char *argv[]){
    if (argc != 4){
        fprintf(stderr, "Wrong number of args");
        return 2;
    }

    FILE *fileR = fopen(argv[1], "r");
    FILE *fileW = fopen(argv[2], "w");

    char buffer[200];
    char delimiter[] = " \n\t";
    int matched = 0;

    while (fgets(buffer, sizeof(buffer), fileR) != NULL){
        char *token = strtok(buffer, delimiter);
        char name[200];

        snprintf(name, sizeof(name), "%s", token);

        token = strtok(NULL, delimiter);
        int age = atoi(token);

        if (age < atoi(argv[3])){
            continue;
        }
        
        fprintf(fileW, "%s %d\n", name, age);
        matched++;
    }

    printf("Matched users: %d\n", matched);
    fclose(fileR);
    fclose(fileW);
    return 0;
}