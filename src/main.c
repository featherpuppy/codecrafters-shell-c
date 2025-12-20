#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_LEN 4096

extern char **environ;

// Function prototypes
void parse_arguments(char *input, char **argv, int *argc);
void run_echo_cmd(char **argv);
void run_type_cmd(char **argv);
void run_pwd_cmd(void);
void run_cd_cmd(char **argv);
int is_builtin(char *command);
int search_path(char *name, char *result);
int run_external_cmd(char *command, char **argv);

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

        // // Get rest of input as arguments
        char *argv[MAX_LEN];
        int argc;
        parse_arguments(input, argv, &argc);

        if (strcmp(command, "exit") == 0) {
            return 0;
        } else if (strcmp(command, "echo") == 0) {
            run_echo_cmd(argv);
        } else if (strcmp(command, "type") == 0) {
            run_type_cmd(argv);
        } else if (strcmp(command, "pwd") == 0) {
            run_pwd_cmd();
        } else if (strcmp(command, "cd") == 0) {
            run_cd_cmd(argv);
        } else {
            run_external_cmd(command, argv);
        }
        printf("$ ");
    }

    return 0;
}

// Functions

// parse_arguments - Parses input string handling quotes
// @input: The input string to parse
// @argv: Array to store parsed arguments (must be pre-allocated)
// @argv: Pointer to store the number of arguments found
//
// Handles quotes by treating quoted content as single arguments.
// Preserves space within quotes and concatenates quoted strings.
void parse_arguments(char *input, char **argv, int *argc) {
    int in_quotes = 0;
    int arg_pos = 0;
    int current_arg_pos;
    char current_arg[MAX_LEN];

    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == '\'') {
            // Toggle quote state
            if (in_quotes == 0) {
                in_quotes = 1;
            } else {
                in_quotes = 0;
            }
        } else if (input[i] == ' ' && in_quotes == 0) {
            // Space outside quotes; finish current argument
            if (current_arg_pos > 0) {
                current_arg[current_arg_pos] = '\0';
                argv[arg_pos] = strdup(current_arg); // Allocate and copy
                arg_pos++;
                current_arg_pos = 0;
            }
        } else {
            // Regular character; add to current argument
            current_arg[current_arg_pos] = input[i];
            current_arg_pos++;
        }
    }

    // Save last argument, if there is one
    if (current_arg_pos > 0) {
        current_arg[current_arg_pos] = '\0';
        argv[arg_pos] = strdup(current_arg);
        arg_pos++;
    }

    argv[arg_pos] = NULL;   // NULL-terminate the argv array
    *argc = arg_pos;    // Store the count
}

// run_echo_cmd - prints the arguments to stdout
// @args: String containing the text to echo, or NULL for empty line
//
// Implements the 'echo' command by printing the provided arguments to standard
// output followed by a newline. If no arguments are provided, it prints an
// empty line.
void run_echo_cmd (char **argv) {
    if (argv != NULL) {
        printf("%s\n", argv);
    } else {
        printf("\n");
    }
}

// run_type_cmd - Identifies whether a command is a shell builtin
// @args: String containing the command to check
// 
// First, checks if the command is a shell builtin.
// If not, searches through PATH directories for an executable file.
// Prints the command type and location if found, otherwise prints "not found".
void run_type_cmd (char **argv) {
    // Check if command is a builtin
    if (is_builtin(argv)) {
        printf("%s is a shell builtin\n", argv);
        return;
    }

    // Search for command in PATH
    char path[MAX_LEN];
    if(search_path(argv, path)) {
        printf("%s is %s\n", argv, path);
    } else {
        printf("%s: not found\n", argv);
    }
}

// run_pwd_cmd - Prints the current working directory to stdout
//
// Retrieves the current working directory using getcwd and prints it.
// If retrieval fails, prints an error message.
void run_pwd_cmd(void) {
    char cwd[MAX_LEN];

    // Get current working directory
    // getcwd returns pointer to cwd on success, NULL on failure
    if (getcwd(cwd, MAX_LEN) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("pwd failed");
    }
}

// run_cd_cmd - Changes the current working directory
// @args: Path to change to
//
// First, checks if args is "~" to change to home directory.
// Changes the current working directory to the specified path using chdir.
// If the directory change fails, prints an error message.
void run_cd_cmd(char **argv) {
    if (strcmp(argv, "~") == 0) {
        // Change to home directory
        argv = getenv("HOME");
    }

    if (chdir(argv) != 0) {
        // chdir failed - directory doesn't exist or no permission
        printf("cd: %s: No such file or directory\n", argv);
    }
    // If chdir succeeds, it returns 0 and we do nothing further
}

// is_builtin - Checks if a command is a shell builtin
// @command: Name of the command to check
//
// Checks if the provided command matches any of the defined shell builtins.
//
// Returns: 1 if command is a builtin, 0 otherwise
int is_builtin(char *command) {
    return (strcmp(command, "exit") == 0 ||
            strcmp(command, "echo") == 0 ||
            strcmp(command, "type") == 0 ||
            strcmp(command, "pwd") == 0 ||
            strcmp(command, "cd") == 0);
}

// search_path - Searches for an executable in PATH directories
// @name: Name of the executable to search for
// @result: Buffer to store the full path if found
//
// Searches through all directories listed in the PATH environment variable for
// an executable file matching the provided name. Checks both existence and 
// executability.
//
// Returns: 1 if found (path stored in result), 0 if not found.
int search_path (char *name, char *result) {
    // Get PATH environment variable
    char *path = getenv("PATH");

    // Create copy of PATH since strtok modifies the string
    char path_copy[MAX_LEN];
    strncpy(path_copy, path, MAX_LEN - 1);
    path_copy[MAX_LEN - 1] = '\0';

    // Find the first directory in PATH
    char *dir = strtok(path_copy, ":");

    // Loop through directories
    while (dir != NULL) {
        // Build the full path to the command: directory + "/" + command
        char full_path[MAX_LEN];
        snprintf(full_path, MAX_LEN, "%s/%s", dir, name);

        // Check if the file exists and is executable
        if (access(full_path, X_OK) == 0) {
            strncpy(result, full_path, MAX_LEN - 1);
            result[MAX_LEN - 1] = '\0';
            // Found
            return 1;
        }
        // Get the next directory in PATH
        dir = strtok(NULL, ":");
    }
    // Not found in any PATH directory
    return 0; 
}

// run_external_cmd - Executes an external program found in PATH
// @command: Name of the program to execute
// @args: Full command line arguments as a single string, or NULL if none
//
// Searches for executable in PATH, then forks a child process to execute it
// with the provided arguments. The parent process waits for the child to
// complete before returning.
//
// Returns: 0 on success, -1 if command not found or execution fails.
int run_external_cmd(char *command, char **argv) {
    // Search for the executable in PATH
    char full_path[MAX_LEN];
    if (!search_path(command, full_path)) {
        printf("%s: command not found\n", command);
        return -1;
    }

    // Build argument array for execve
    // argv[0] = program name, argv[1..n] = arguments, argv[n+1] = NULL
    char *argv[MAX_LEN];
    int argc = 0;
    argv[argc++] = command;

    // Parse additional arguments if they exist
    if (argv != NULL) {
        // Make a copy of args to avoid modifying the original
        char argv_copy[MAX_LEN];
        strncpy(argv_copy, argv, MAX_LEN - 1);
        argv_copy[MAX_LEN - 1] = '\0';

        // Split arguments by spaces into tokens
        char *token = strtok(argv_copy, " ");
        while (token != NULL && argc < MAX_LEN - 1) {
            argv[argc++] = token;
            token = strtok(NULL, " ");
        }
    }
    // Null-terminate the argument array (required by execve)
    argv[argc] = NULL;

    // Fork a child process
    // Fork duplicates entire process. Parent = your shell; child = copy of your shell.
    // After this line, both parent and child processes are running same code.
    // Fork returns: 
    //      In parent: child's process ID (pos number)
    //      In child: 0
    //      On error: -1
    pid_t pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("fork failed");
        return -1;
    } else if (pid == 0) {
        // We are in child process - execute program
        // Replaces current process (child) with new program
        // If execve is successful, it does not return
        execve(full_path, argv, environ);

        // Everything from here only runs if execve fails
        perror("execve failed");
        exit(1); // Exit child process with error
    } else {
        // We are in parent process - child is running external program
        int status;
        waitpid(pid, &status, 0);
    }
    return 0;
}