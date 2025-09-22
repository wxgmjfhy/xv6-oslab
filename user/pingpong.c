#include "kernel/types.h"
#include "user.h"

int main(int argc, char* argv[]) {
    if (argc != 1) {
        printf("Pingpong needs zero argument!\n");
        exit(-1);
    }

    char buf[1024];
    
    int c2f[2], f2c[2];
    pipe(c2f), pipe(f2c);

    if (fork() == 0) {
        close(f2c[1]);
        close(c2f[0]);

        int pid = getpid();

        read(f2c[0], buf, 1024);
        close(f2c[0]);
        
        printf("%d: received ping from pid %s\n", pid, buf);

        itoa(pid, buf);

        write(c2f[1], buf, 1024);
        close(c2f[1]);
    } else {
        close(f2c[0]);
        close(c2f[1]);

        int pid = getpid();

        itoa(pid, buf);

        write(f2c[1], buf, 1024);
        close(f2c[1]);

        read(c2f[0], buf, 1024);
        close(c2f[0]);

        printf("%d: received pong from pid %s\n", pid, buf);
    }

    exit(0);
}