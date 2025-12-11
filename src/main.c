#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  char command[100];

  printf("$ ");

  while(fgets(command, sizeof(command), stdin) != NULL) {
    // Remove trailing newline character
    command[strlen(command) - 1] = '\0';

    printf("%s: command not found\n", command);

    printf("$ ");
  }

  return 0;
}
