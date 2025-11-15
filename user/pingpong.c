#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int p1[2]; // parent -> child
    int p2[2]; // child -> parent

    pipe(p1);
    pipe(p2);

    int pid = fork();

    if(pid == 0){
        // child
        close(p1[1]);
        close(p2[0]);
        char buf[1];
        read(p1[0], buf, 1);
        close(p1[0]);
        printf("%d: received ping\n", getpid());
        write(p2[1], buf, 1);
        close(p2[1]);
        exit(0);
    } else {
        // parent
        close(p1[0]);
        close(p2[1]);
        char c = 'p';
        write(p1[1], &c, 1);
        close(p1[1]);
        char buf[1];
        read(p2[0], buf, 1);
        close(p2[0]);
        printf("%d: received pong\n", getpid());
        exit(0);
    }
}
