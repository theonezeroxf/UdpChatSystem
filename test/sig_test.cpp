#include <stdio.h>
#include <signal.h>
#include <unistd.h>
bool running=true;
int main(){
    signal(SIGINT,[](int sig){
        printf("recv SIGINT");
        running=false;
    });
    // while(running){
        printf("waiting for SIGINT:%d\n",running);
        // sleep(1);
    // }
    printf("HELLO");
    while(running);
}