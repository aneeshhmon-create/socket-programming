#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<pthread.h>
#include<string.h>
#define PORT 5000

void* sendMessage(void* args){

    int clientFD = *(int *) args;

    while(1){
        printf("enter a message:\n");
        char message[1024];
        fgets(message, 1024, stdin);
        if(strlen(message) != 0)
            send(clientFD, message, strlen(message), 0);
        else
            return NULL;
    }  
}

void* recvMessage(void* args){

    int clientFD = *(int *) args;
    while(1){
        char messageRcv[1024];
        int recvCount = recv(clientFD, messageRcv, 1024, 0);
        if(recvCount <= 0) {
            printf("server disconnected...\n");
            break;
        }
        else{
            messageRcv[recvCount] = '\0';
            printf("message recieved : %s\n", messageRcv);
            printf("enter a message:\n");
        }
    }
}


void main(){

    int clientFD = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serverAddr;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_family = AF_INET;

    connect(clientFD, (struct sockaddr*) &serverAddr, sizeof(serverAddr));

    pthread_t id1;
    pthread_create(&id1, NULL, sendMessage, &clientFD);
    pthread_t id2;
    pthread_create(&id2, NULL, recvMessage, &clientFD);

    pthread_join(id1,NULL);
    pthread_join(id2,NULL);
    
    close(clientFD);
    
}