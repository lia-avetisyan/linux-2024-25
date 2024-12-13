#ifndef DOCOMMAND_H
#define DOCOMMAND_H
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <string>
#include <cstdlib>

void DoCommand(const std::string& cmd) {
    pid_t child = fork();
    if (child == 0) {
        if (execl("/bin/sh", "sh", "-c", cmd.c_str(), (char*)NULL) < 0) {
            perror("Execution failed");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_SUCCESS);
    }
    else if (child > 0) {
        int status;
        wait(&status);
        if (WIFEXITED(status)) {
            std::cout << "Process " << child << " exited with code " << WEXITSTATUS(status) ;
        }
        else if (WIFSIGNALED(status)) {
            std::cout << "Process " << child << " was terminated by signal " << WTERMSIG(status) ;
        }
    }
    else {
        perror("Fork failed");
    }
}
#endif //DOCOMMAND_H
