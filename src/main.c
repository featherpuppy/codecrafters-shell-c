#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // Flush after every printf
  setbuf(stdout, NULL);

  printf("$ ");

  // Capture user input in 'command' variable
  char command[100];
  fgets(command, sizeof(command), stdin);

  // Remove trailing newline character
 command[strlen(command) - 1] = '\0';

  // Prints "<command>: command not found" message
  printf("%s: command not found\n", command);

  return 0;
}
