#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char command[MAX_LEN];

  printf("$ ");

  while(fgets(command, MAX_LEN, stdin) != NULL) {
    // Remove trailing newline character
    command[strlen(command) - 1] = '\0';
    
    if (strcmp(command, "exit") == 0) {
      return 0;
    } else if (strcmp(command, "echo") == 0) {
      printf("%s\n", command);
    } else {
      printf("%s: command not found\n", command);
    }

    printf("$ ");
  }

  return 0;
}