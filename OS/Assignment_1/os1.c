#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void sigint_handler(int sig) {
  printf("\n[SIGINT received but ignored by the shell]\n");
}

int main() {
  char line[1024];
  signal(SIGINT, sigint_handler);

  while (1) {
    char *args[100];
    char *env[100];
    char *program = NULL;
    char *input_file = NULL;
    char *output_file = NULL;
    char *error_file = NULL;

    int i = 0, j = 0;

    printf("\nEnter the full path of the program to execute (type 'quit' to "
           "exit): ");
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = 0;

    if (strcmp(line, "quit") == 0)
      break;

    program = strdup(line);
    args[i++] = program;

    printf("Enter command-line arguments (press ENTER on an empty line to "
           "finish):\n");
    while (1) {
      printf("  Argument %d: ", i);
      fgets(line, sizeof(line), stdin);
      line[strcspn(line, "\n")] = 0;

      if (strlen(line) == 0)
        break;

      args[i++] = strdup(line);
    }
    args[i] = NULL;

    printf("Enter environment variables in NAME=VALUE format (empty line to "
           "finish):\n");
    while (1) {
      printf("  Environment variable %d: ", j + 1);
      fgets(line, sizeof(line), stdin);
      line[strcspn(line, "\n")] = 0;

      if (strlen(line) == 0)
        break;

      env[j++] = strdup(line);
    }
    env[j] = NULL;

    printf("Enter input file for stdin redirection (leave empty for none): ");
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = 0;
    if (strlen(line) > 0)
      input_file = strdup(line);

    printf("Enter output file for stdout redirection (leave empty for none): ");
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = 0;
    if (strlen(line) > 0)
      output_file = strdup(line);

    printf("Enter error file for stderr redirection (leave empty for none): ");
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = 0;
    if (strlen(line) > 0)
      error_file = strdup(line);

    pid_t pid = fork();

    if (pid == 0) {
      if (input_file) {
        int fd = open(input_file, O_RDONLY);
        dup2(fd, STDIN_FILENO);
        close(fd);
      }

      if (output_file) {
        int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        dup2(fd, STDOUT_FILENO);
        close(fd);
      }

      if (error_file) {
        int fd = open(error_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        dup2(fd, STDERR_FILENO);
        close(fd);
      }

      execve(program, args, env);
      perror("Execution failed");
      exit(1);
    } else {
      int status;
      waitpid(pid, &status, 0);

      printf("\nChild process ID: %d\n", pid);

      if (WIFEXITED(status))
        printf("Process exited normally with status code: %d\n",
               WEXITSTATUS(status));
      else if (WIFSIGNALED(status))
        printf("Process was terminated by signal number: %d\n",
               WTERMSIG(status));

      char proc_path[256];
      sprintf(proc_path, "/proc/%d/status", pid);
      FILE *fp = fopen(proc_path, "r");

      if (fp) {
        printf("\nProcess status from /proc/%d/status:\n", pid);
        while (fgets(line, sizeof(line), fp))
          printf("%s", line);
        fclose(fp);
      } else {
        perror("Failed to open process status file in /proc");
      }
    }

    for (i = 0; args[i]; i++)
      free(args[i]);
    for (j = 0; env[j]; j++)
      free(env[j]);

    printf("\nDo you want to run another program? (y/n): ");
    fgets(line, sizeof(line), stdin);
    if (line[0] != 'y')
      break;
  }

  printf("\nShell exited normally. Goodbye.\n");
  return 0;
}
