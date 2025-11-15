#include "kernel/types.h"
#include "user/user.h"
#include "kernel/param.h"

int
main(int argc, char *argv[]){
    int argStart = 1;
    if(strcmp(argv[1],"-n") == 0)
        argStart = 3;

    int newArgc = 0;
    char *newArgv[MAXARG];

    for(int i = argStart; i < argc; i++){
        newArgv[newArgc] = malloc(strlen(argv[i]) + 1);
        strcpy(newArgv[newArgc++], argv[i]);
    }

    newArgv[newArgc] = malloc(128);
    char buf;
    int i =0;
    while(read(0, &buf, 1)){
        if(buf == '\n'){
            newArgv[newArgc][i] = '\0';
            int pid = fork();

            if(pid == 0)
                exec(newArgv[0], newArgv);
            else{
                i = 0;
                wait(0);
            }
        }else
            newArgv[newArgc][i++] = buf;
    }
    exit(0);
}
