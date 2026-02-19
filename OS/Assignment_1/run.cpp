#include <fcntl.h>
#include <iostream>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

void run_bin(int count, char *child_args[]) {
  pid_t pid = fork();

  if (pid < 0) {
    perror("fork");
  } else if (pid == 0) {
    child_args[count] = NULL;
    int x, y, i, enc;
    std::string input_file, out_file, env;
    char *customenv[10];

    // custom env fetched
    std::cout << "Number of env vars\n-> ";
    std::cin >> enc;
    for (i = 1; i <= enc; i++) {
      std::cout << "Env " << i << ": ";
      std::cin >> env;
      customenv[i] = strdup(env.c_str());
    }
    customenv[i] = NULL;

    // std error redirection
    std::cout << "1 : Default error\n2 : Redirect to a log file\n-> ";
    std::cin >> x;
    if (x == 2) {
      std::cout << "Give log file name\n-> ";
      std::string log_file;
      std::cin >> log_file;
      close(STDERR_FILENO);
      open(log_file.c_str(), O_CREAT | O_APPEND | O_WRONLY, S_IRWXU);
    }

    // Setting flags to avoid dead lock
    std::cout << "1 : Default input\n2 : Read from a file\n-> ";
    std::cin >> x;
    std::cout << "1 : Default output\n2 : Redirect to a file\n-> ";
    std::cin >> y;

    // std in paths
    if (x == 2) {
      std::cout << "Give input file name\n-> ";
      std::cin >> input_file;
    }

    // std out paths
    if (y == 2) {
      std::cout << "Give output file name\n-> ";
      std::cin >> out_file;
    }

    // std io redirection
    if (x == 2) {
      close(STDIN_FILENO);
      open(input_file.c_str(), O_RDONLY, S_IRWXU);
    }
    if (y == 2) {
      close(STDOUT_FILENO);
      open(out_file.c_str(), O_CREAT | O_WRONLY | O_TRUNC, S_IRWXU);
    }

    // exec() syscall
    execve(child_args[0], child_args, customenv);

    perror("execve failed");
    exit(1);
  } else {
    int status = 0;
    waitpid(pid, &status, 0);
    std::cout << "\n[Parent] Child " << pid << " finished.\n";
  }
}

int main(int argc, char *argv[]) {
  if (argc > 1) {
    std::cout << "=== Executing: " << argv[0] << " ===\n";
    run_bin(argc - 1, argv + 1);
  } else {
    int count;
    std::cout << "Give number of arguments\n-> ";
    std::cin >> count;
    char *args[count + 1];
    std::cout << "Enter binary path followed by each argument:\n";
    for (int i = 0; i < count; i++) {
      std::string temp;
      std::cout << "arg[" << i << "]: ";
      std::cin >> temp;
      args[i] = strdup(temp.c_str());
    }

    run_bin(count, args);

    for (int i = 0; i < count; i++) {
      free(args[i]);
    }
  }

  return 0;
}
