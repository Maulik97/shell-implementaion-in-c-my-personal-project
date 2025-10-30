#include<stdio.h>
#include<string.h>
#include<stdint.h>
#include<math.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/wait.h>
#include<readline/readline.h>
#include<readline/history.h>

//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
#define MAXCOM 1000 
#define MAXLIST 100 
// Clearing the shell using escape sequences
#define clear() printf("\033[H\033[J")
// defining colors
#define R   "\033[1;31m"
#define G   "\033[1;32m"
#define Y   "\033[1;33m"
#define B   "\033[1;34m"
#define MG  "\033[1;35m"
#define CYAN "\033[1;36m"
#define RESET "\033[0m"
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

void init_shell() {
    clear();

    char *title = "****  SHELL  IMPLEMENTATION  ****";
    char *subtitle = "~~~~~~CREATED BY MAULIK~~~~~";
    char *line = "***************************************";
    char *user = getenv("USER");

    printf(CYAN "\n\n");
    for (int i = 0; line[i] != '\0'; i++) {
        printf("%c", line[i]);
        fflush(stdout);
        usleep(40000);
    }

    printf(G "\n\n\t");
    for (int i = 0; title[i] != '\0'; i++) {
        printf("%c", title[i]);
        fflush(stdout);
        usleep(50000);
    }

    printf(Y "\n\n\t");
    for (int i = 0; subtitle[i] != '\0'; i++) {
        printf("%c", subtitle[i]);
        fflush(stdout);
        usleep(30000);
    }

    printf(CYAN "\n\n");
    for (int i = 0; line[i] != '\0'; i++) {
        printf("%c", line[i]);
        fflush(stdout);
        usleep(40000);
    }

    printf(MG "\n\n\nWelcome, @%s\n" RESET, user);
    sleep(2);
    clear();
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

void printDir() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf(B "\nDir: %s" RESET, cwd);
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

int takeInput(char* str) {
    char* buf = readline(G "\n~$: " RESET);
    if (strlen(buf) != 0) {
        add_history(buf);
        strcpy(str, buf);
        free(buf);
        return 0;
    } else {
        free(buf);
        return 1;
    }
}
/////////////////////////////////////////////////////////////////////////////

void execArgs(char** parsed) {
    pid_t pid = fork();

    if (pid == -1) {
        printf("\nFailed to fork process");
        return;
    } else if (pid == 0) {
        if (execvp(parsed[0], parsed) < 0) {
            printf("\nCould not execute command..");
        }
        exit(0);
    } else {
        wait(NULL);
        return;
    }
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ 

void openHelp() {
    puts("\n***WELCOME to HELP***"
        "\nList of builtin commands:"
        "\n>cd"
        "\n>ls"
        "\n>exit"
        "\n>hello"
        "\n>and all other general commands available in shell");
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

int ownCmdHandler(char** parsed) {
    int Nbuc = 4, i, SArg = 0;  //Sarg= switch argumet
    char* Buc[Nbuc];
    char* username;
// Nbuc= no. of built-in commands, Buc=built-in commands(self-made commands :D) 
    Buc[0] = "exit";
    Buc[1] = "cd";
    Buc[2] = "help";
    Buc[3] = "hello";

    for (i = 0; i < Nbuc; i++) {
        if (strcmp(parsed[0], Buc[i]) == 0) {
            SArg = i + 1;
            break;
        }
    }

    switch (SArg) {
    case 1:
        printf("\nGoodbye\n");
        exit(0);
    case 2:
        if (parsed[1] == NULL)
            chdir(getenv("HOME"));
        else
            chdir(parsed[1]);
        return 1;
    case 3:
        openHelp();
        return 1;
    case 4:
        username = getenv("USER");
        printf("\nHello %s.\n", username);
        return 1;
    default:
        break;
    }

    return 0;
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

void parseSpace(char* str, char** parsed) {
    int i;
    for (i = 0; i < MAXLIST; i++) {
        parsed[i] = strsep(&str, " ");
        if (parsed[i] == NULL)
            break;
        if (strlen(parsed[i]) == 0)
            i--;
    }
}
//$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

int containsPipe(char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '|')
            return 1;
    } //pipe detector
    return 0;
}
// $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$

int processString(char* str, char** parsed) {
    if (containsPipe(str))
        return 2; // pipe not supported 

    parseSpace(str, parsed);

    if (ownCmdHandler(parsed))
        return 0;
    else
        return 1;
}

int main() {
    char inputString[MAXCOM], *parsedArgs[MAXLIST];
    int execFlag = 0;

    init_shell();

    while (1) {
        printDir();

        if (takeInput(inputString))
            continue;

        execFlag = processString(inputString, parsedArgs);

        if (execFlag == 1)
            execArgs(parsedArgs);
        else if (execFlag == 2)
            printf(R "\nPipes detected: not supported" RESET);
    }

    return 0;
}
