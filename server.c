#include<stdio.h>
#include<stdlib.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netinet/in.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#define PORT 5000
#define MAXCLIENT 100

int clientLibrary[MAXCLIENT];
int clientCount = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;


void broadCast(char *message, int clientFD){

    pthread_mutex_lock(&lock);

    for(int i = 0; i < clientCount; i++){
        if(clientLibrary[i] != clientFD){
            send(clientLibrary[i], message, strlen(message), 0);
        }
    }
    pthread_mutex_unlock(&lock);
}

void* handleClient(void* args){

    int clientFD = *((int*) args);

    while(1){
        char message[1024];
        int recvCount = recv(clientFD, message, 1024, 0);
        if(recvCount > 0){
            message[recvCount] = '\0';
            broadCast(message, clientFD);
        }
        else{
            
            pthread_mutex_lock(&lock);
            for(int i = 0; i < clientCount; i++){
                if(clientLibrary[i] == clientFD){
                    clientLibrary[i] = clientLibrary[clientCount - 1];
                    clientCount--;
                    break;
                }
            }
            pthread_mutex_unlock(&lock);
            close(clientFD);
            free(args);
            break;
        }
    }
    return NULL;
}

int main(){

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in serverAddress, clientAddr;
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_family = AF_INET;

    bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress));

    listen(serverSocket, 10);

    while(1){

        int length = sizeof(clientAddr);
        int clientSocket = accept(serverSocket, (struct sockaddr*) &clientAddr, &length);

        int *pclient = malloc(sizeof(int));
        *pclient = clientSocket;

        pthread_mutex_lock(&lock);
        clientLibrary[clientCount++] = clientSocket;
        pthread_mutex_unlock(&lock);

        pthread_t id;
        pthread_create(&id, NULL, handleClient, pclient);
        pthread_detach(id);

        printf("new client has connected..\n");
    }
}