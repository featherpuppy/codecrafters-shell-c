#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function prototypes
void run_echo_cmd (char *args);
void run_type_cmd (char *args);

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    char input[MAX_LEN];

    printf("$ ");

    while(fgets(input, MAX_LEN, stdin) != NULL) {
        // Remove trailing newline character
        input[strlen(input) - 1] = '\0';
        
        // Parse command and arguments
        char *command = strtok(input, " ");

        // Get rest of input as arguments
        char *args = strtok(NULL, "");

        if (command == NULL) {
        printf("$ ");
        continue;
        }

        if (strcmp(command, "exit") == 0) {
        return 0;
        } else if (strcmp(command, "echo") == 0) {
        run_echo_cmd(args);
        } else if (strcmp(command, "type") == 0) {
        run_type_cmd(args);
        } else {
        printf("%s: command not found\n", command);
        }
        printf("$ ");
    }

    return 0;
}

// Functions

// run_echo_cmd - prints the arguments to stdout
// @args: String containing the text to echo, or NULL for empty line
//
// Implements the 'echo' command by printing the provided arguments to standard
// output followed by a newline. If no arguments are provided, it prints an
// empty line.
void run_echo_cmd (char *args) {
    if (args != NULL) {
        printf("%s\n", args);
    } else {
        printf("\n");
    }
}

// run_type_cmd - Identifies whether a command is a shell builtin
// @args: String containing the command to check
// 
// Implements the 'type' command by checking if the provided command name
// matches a known builtin. Prints whether the command is a builtin or not.
void run_type_cmd (char *args) {
    if (strcmp(args, "exit") == 0 || strcmp(args, "echo") == 0 || strcmp(args, "type") == 0) {
        printf("%s is a shell builtin\n", args);
    } else {
        printf("%s: not found\n", args);
    }
}