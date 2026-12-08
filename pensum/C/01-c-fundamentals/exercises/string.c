#include <string.h>
#include <stdio.h>
#include <ctype.h>

/*---------------------------*/

void oppgave1(void){
    char word[] = "Hello";
    
    printf("String: %s\n", word);
    printf("First Character: %c\n", word[0]);
    printf("Last Character: %c\n", word[strlen(word)-1]);
    printf("Lenght: %zu\n", strlen(word));

    word[0] = 'Y';

    printf("Modified: %s\n", word);
}

void oppgave2(void){
    char a[] = "Linux";
    char b[20] = "Linux";
    char c[10] = "";

    printf("Buffer A: capacity=%zu, length=%zu, available=%zu\n", sizeof(a), strlen(a), sizeof(a) - strlen(a) -1);
    printf("Buffer B: capacity=%zu, length=%zu, available=%zu\n", sizeof(b), strlen(b), sizeof(b) - strlen(b) -1);
    printf("Buffer C: capacity=%zu, length=%zu, available=%zu\n", sizeof(c) , strlen(c), sizeof(c) - strlen(c) -1);    
}

void oppgave3(void){
    char text[] = "Hello World";

    for (int i = 0; i < strlen(text); i++){
        printf("%d: %c\n", i, text[i]);
    }

}

void oppgave4(void){
    char text[] = "hello world";

    int occur = 0;
    int vowels = 0;
    int spaces = 0;

    for (int i = 0; i < strlen(text); i++){

        char current = text[i];
        if (current == ' '){
            spaces++;
            continue;
        }
        if (current == 'l'){
            occur++;
            continue;
        }
        if (current == 'a' || current == 'e' || current == 'i' || current == 'o' || current == 'u'){
            vowels++;
            continue;
        }
    }

    printf("Occurrences of l: %d\nVowels: %d\nSpaces: %d\n", occur, vowels, spaces);
}

void oppgave5(void){
    char text[] = "hello world from linux";
    printf("%s\n", text);

    for (int i = 0; i < strlen(text); i++){
        if ((char) text[i] == ' '){
            text[i] = '_';
        }
    }
    printf("%s\n", text);
}

void oppgave6(void){
    char text[] = "A";

    size_t lenght = strlen(text);
    
    char oldtext[lenght+1];

    strcpy(oldtext, text);

    for (int i = 0; i < lenght; i++){
        text[lenght-i-1] = oldtext[i];
    }

    printf("Original: %s\nReversed: %s\n", oldtext, text);
}

void oppgave7(void){
    char username[20] = "admin";
    char expected[] = "admin";
    char message[32];

    if ((strcmp(username, expected) != 0)){
        strcpy(message, "Access denied\n");
    }else{
        strcpy(message, "Access granted"); 
    }

    printf("Username: %s\n", username);
    printf("%s\n", message);
}

void oppgave8(void){
    char name[] = "Alex";
    char role[] = "admin";
    char buffer[64];

    int message = snprintf(buffer, sizeof(buffer), "User: %s, Role: %s", name, role);
    
    if (message < 0){
        printf("Error\n");
        return;
    }

    printf("%s\n", buffer);

    if (message >= sizeof(buffer)){
        printf("Warning: String truncated\n");
    }
}

void oppgave9(void){
    char buffer[64];

    printf("Enter text: ");
    //forces any data currently sitting in the standard output (stdout) buffer to be written out immediately to the screen, file, or pipe
    //So that we have a clean read
    fflush(stdout);
    

    char *ptr = fgets(buffer, sizeof(buffer), stdin);

    if (ptr == NULL){
        fprintf(stderr, "No line could be read");
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    printf("Text: [%s]\nLength: %zu\nAvailable capacity: %zu\n", buffer, strlen(buffer), sizeof(buffer) - strlen(buffer) -1);
}

/*---------------------------*/
void oppgave10(void){
    char name[64];
    char university[32];
    char programme[64];
    char profile[200];

    printf("Enter name: ");
    fflush(stdout);
    char *nameptr = fgets(name, sizeof(name), stdin);

    printf("Enter university: ");
    fflush(stdout);
    char *universityptr = fgets(university, sizeof(university), stdin);

    printf("Enter programme: ");
    fflush(stdout);
    char *programmeptr = fgets(programme, sizeof(programme), stdin);


    if (nameptr == NULL || universityptr == NULL || programmeptr == NULL){
        printf("Error\n");
        return;
    }

    name[strcspn(name, "\n")] = '\0';
    university[strcspn(university, "\n")] = '\0';
    programme[strcspn(programme, "\n")] = '\0';

    int result = snprintf(profile, sizeof(profile), "--- User Profile ---\nName: %s\nUniversity: %s\nProgramme: %s\n", name, university, programme);

    if (result < 0){
        printf("Error/n");
        return;
    }
    
    printf("%s", profile);

    if (result >= sizeof(profile)){
        printf("Truncated");
    }
}

void oppgave11(void){
    char username[20];
    int age;
    double height;

    printf("Enter username, age and height: ");
    fflush(stdout);

    if (scanf("%19s %d %lf", username, &age, &height) != 3){
        fprintf(stderr, "Invalid INPUT");
        return;
    }

    printf("Username: %s\nAge: %d\nHeight: %.2f m\n", username, age, height);
}

void oppgave12(void){
    char buffer[64];

    while (1 == 1){
        printf(">");
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            printf("Unsuccessful read");
            break;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, "hello") == 0){
            printf("    Hello, user!\n");
            continue;
        } else if (strcmp(buffer, "help") == 0){
            printf("    Available commands: hello, help, clear, exit\n");
            continue;
        } else if (strcmp(buffer, "clear") == 0){
            printf("    Screen cleared\n");
            continue;
        } else if (strcmp(buffer, "exit") == 0){
            printf("    Goodbye!\n");
            break;
        } else{
            printf("    Error: Unknown command\n");
        }        
    }
}

void oppgave13(void){
    int ch;

    int sum = 0;
    int spaces = 0;
    int newlines = 0;
    int digits = 0;

    
    while ((ch = getchar()) != EOF){
        char current = ch;
        sum++;

        if (current == ' '){
            spaces++;
        }
        
        if (current == '\n'){
            newlines++;
        }

        if (isdigit(current)){
            digits++;
        }
    }

    printf("Characters: %d\nSpaces: %d\nNewlines: %d\nDigits: %d\n", sum, spaces, newlines, digits);
}

void oppgave14(void){
    char buffer[8];

    while (1 == 1){
        if (fgets(buffer, sizeof(buffer), stdin) == NULL){
            printf("Error: something went wrong");
            return;
        }

        printf("%s\n", buffer);

        if (buffer[strcspn(buffer, "\n")] == '\n'){
            continue;
        }
        int ch;

        while ((ch = getchar()) != EOF && ch != '\n'){
        }
    }
}


void oppgave15(void){
    char line[] = "Hello World";
    char *token = strtok(line, " ");

    printf("%s\n", token);
}

void oppgave16(void){
    char line[] = "Linux is an operating system";

    char *token = strtok(line, " ");

    while (token != NULL){
        printf("%s\n", token);
        token = strtok(NULL, " ");
    }
}

void oppgave17(){
    char input[300];
    char delimiters[] = " \t\n";

    printf("Enter text: ");
    fflush(stdout);

    if (fgets(input, sizeof(input), stdin) == NULL){
        printf("Error");
        return;
    }

    char *token = strtok(input, delimiters);
    int count = 0;

    while (token != NULL){
        printf("Token %d: %s\n", count, token);
        count++;
        token = strtok(NULL, delimiters);
    }

    printf("Total tokens: %d\n", count);
}

void oppgave18(){
    char line[] = "ls -l /home";
    char *args[10];

    size_t argslen = sizeof(args) / sizeof(args[0]);
    char delimiter[] = " ";
    char *token = strtok(line, delimiter);

    for (int i = 0; i < (argslen - 1) ; i++){
        if (token != NULL){
            args[i] = token;
            printf("args[%d]: %s\n", i, args[i]);
            token = strtok(NULL, delimiter);
            continue;
        }

        args[i] = NULL;
        break;
    }
}

#define MAX_LINE 80
#define TOKEN_DELIM " \t\r\n"

void parse_command(char *line, char **args, int capacity){

    char *token = strtok(line, TOKEN_DELIM);

    int count = 0;

    while (token != NULL && count < capacity - 2){
        *args[count] = token;
        count++;
        token = strtok(NULL, TOKEN_DELIM);
    }

    *args[count] = NULL;
}

void oppgave19(){
    char line[MAX_LINE];
    char *args[MAX_LINE / 2 + 1];

    prinft("simple_shell> ");
    fflush(stdout);

    if (fgets(line, sizeof(line), stdin) == NULL){
        printf("Error");
        return;
    }

    parse_command(line, args, (sizeof(args) / sizeof(args[0])));


    for (int i = 0; i < (sizeof(args) / sizeof(args[0])) ; i++){
        if (args[i] == NULL){
            break;
        }
        if (i == 0){
            prinft("Command: %s", args[i]);
        }
        prinft("Argument %d: %s", i, args[i]);
    }
}





int main(void){
    //oppgave1();
    //oppgave2();
    //oppgave3();
    //oppgave4();
    //oppgave5();
    //oppgave6();
    //oppgave7();
    //oppgave8();
    //oppgave9();
    //oppgave10();
    //oppgave11();
    //oppgave12();
    //oppgave13();
    //oppgave14();
    //oppgave15();
    //oppgave16();
    //oppgave17();
    //oppgave18();
    oppgave19();
    return 0;
}