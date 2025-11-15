#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


void primes(int) __attribute__((noreturn)); 

void primes(int read_fd)
{
    int prime, num;
    int p[2];
    
    // Read first number - this is prime
    if(read(read_fd, &prime, sizeof(prime)) <= 0){
        close(read_fd);
        exit(0);
    }
    
    printf("prime %d\n", prime);
    
    // Create pipe for next stage
    pipe(p);
    
    if(fork() == 0){
        // Child: close write end, recursively process
        close(p[1]);
        close(read_fd);
        primes(p[0]);
        exit(0);
    }
    
    // Parent: filter numbers and pass to child
    close(p[0]);
    
    while(read(read_fd, &num, sizeof(num)) > 0){
        if(num % prime != 0){
            write(p[1], &num, sizeof(num));
        }
    }
    
    close(read_fd);
    close(p[1]);
    wait(0);
    exit(0);
}

int
main(int argc, char *argv[])
{
    int p[2];
    pipe(p);
    
    if(fork() == 0){
        close(p[1]);
        primes(p[0]);
        exit(0);
    }
    

    close(p[0]);
    
    for(int i = 2; i <= 280; i++){
        write(p[1], &i, sizeof(i));
    }
    
    close(p[1]);
    wait(0);
    exit(0);
}
