#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Function prototypes
void cmd_type (char *args);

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
      if (args != NULL) {
        printf("%s\n", args);
      } else {
        printf("\n");
      }
    } else if (strcmp(command, "type") == 0) {
      if (strcmp(args, "exit") == 0 || strcmp(args, "echo") == 0 || strcmp(args, "type") == 0) {
        printf("%s is a shell builtin\n", args);
      } else {
        printf("%s: not found\n", args);
      }
    } else {
      printf("%s: command not found\n", command);
    }
    printf("$ ");
  }

  return 0;
}

