#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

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

    if (command == NULL) {
      printf("$ ");
      continue;
    }

    if (strcmp(command, "exit") == 0) {
      return 0;
    } else if (strcmp(command, "echo") == 0) {
      // Get rest of input as arguments
      char *args = strtok(NULL, "");
      if (args != NULL) {
        printf("%s\n", args);
      } else {
        printf("\n");
      }
    } else {
      printf("%s: command not found\n", command);
    }
    printf("$ ");
  }

  return 0;
}