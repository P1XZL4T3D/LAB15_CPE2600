/*************************************************
* FileName: server.c
* Author: James F. Connelly
* Assignment: CPE-2600 Lab 15
* Description: TCP terminal chat server
*************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <poll.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 1234
#define MAX 512

#define BLUE "\033[94m"
#define LIGHT_RED "\033[91m"
#define YELLOW "\033[93m"
#define RESET "\033[0m"


void log_message(FILE *log, char sender[], char message[]){
    time_t now = time(NULL);

    fprintf(log, "%s %s\n", sender, message);
    fprintf(log, "Time> %s", ctime(&now));

    fflush(log);
}


int send_message(int sock, char message[]){
    int length = strlen(message);
    int sent = 0;

    while(sent < length){
        int n = send(sock, message + sent, length - sent, 0);

        if(n <= 0){
            return -1;
        }

        sent += n;
    }

    return 0;
}


int main(){
    int server_sock;
    int client_sock;

    struct sockaddr_in server_addr;

    char input[MAX];
    char received[MAX];
    char buffer[256];

    int running = 1;
    int used = 0;

    FILE *log = fopen("server_chat.log", "w");

    if(log == NULL){
        perror("Log file");
        return 1;
    }

    signal(SIGPIPE, SIG_IGN);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    if(server_sock < 0){
        perror("socket");
        fclose(log);
        return 1;
    }

    int option = 1;

    if(setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option)) < 0){
        perror("setsockopt");
        close(server_sock);
        fclose(log);
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0){
        perror("bind");
        close(server_sock);
        fclose(log);
        return 1;
    }

    if(listen(server_sock, 5) < 0){
        perror("listen");
        close(server_sock);
        fclose(log);
        return 1;
    }

    printf(YELLOW "Server listening on port %d...\n" RESET, PORT);

    client_sock = accept(server_sock, NULL, NULL);

    if(client_sock < 0){
        perror("accept");
        close(server_sock);
        fclose(log);
        return 1;
    }

    printf(YELLOW "Client connected!\n" RESET);
    printf("Type /quit to exit.\n");


    printf(BLUE "You> " RESET);
    fflush(stdout);

    while(running){
        
        
        
        struct pollfd fds[2];

        fds[0].fd = STDIN_FILENO;
        fds[0].events = POLLIN;
        fds[0].revents = 0;

        fds[1].fd = client_sock;
        fds[1].events = POLLIN;
        fds[1].revents = 0;

        int ready = poll(fds, 2, -1);

        if(ready < 0){
            perror("poll");
            running = 0;
        }

        if(running && (fds[1].revents & (POLLIN | POLLHUP | POLLERR))){
            int n = recv(client_sock, buffer, sizeof(buffer), 0);

            if(n <= 0) {
                printf(YELLOW "Client disconnected.\n" RESET);
                running = 0;
            } else {
                for(int i = 0; i < n && running; i++) {
                    if(buffer[i] == '\n') {
                        received[used] = '\0';

                        if(strcmp(received, "/quit") == 0) {
                            printf("\r\033[2K");
                            printf(YELLOW "Client left the chat.\n" RESET);
                            running = 0;
                        } else {
                            printf("\r\033[2K");
                            printf(LIGHT_RED "Client> " RESET "%s\n" , received);
                            
                            printf(BLUE "You> " RESET);
                            fflush(stdout);

                            log_message(log, "Client>", received);
                        }

                        used = 0;
                    } else if(used < MAX - 1) {
                        received[used] = buffer[i];
                        used++;
                    } else {
                        printf("Received message too long.\n");
                        running = 0;
                    }
                }
            }
        }

        if(running && (fds[0].revents & POLLIN)){
            if(fgets(input, sizeof(input), stdin) == NULL){
                running = 0;
            } else {
                int length = strlen(input);

                if(length > 0 && input[length - 1] == '\n'){
                    input[length - 1] = '\0';
                    length--;
                } else {
                    int ch;

                    while((ch = getchar()) != '\n' && ch != EOF)
                    {
                    }

                    printf("Message too long.\n");
                    continue;
                }
                
                if(strcmp(input, "/quit") == 0) {
                    send_message(client_sock, "/quit\n");
                    running = 0;
                } else if(length > 0) {
                    input[length] = '\n';
                    input[length + 1] = '\0';

                    if(send_message(client_sock, input) < 0) {
                        printf("Error sending message.\n");
                        running = 0;
                    } else {
                        input[length] = '\0';


                        log_message(log, "Server>", input);
                        printf(BLUE "You> " RESET);
                        fflush(stdout);
                    }
                }
            }
        }
    }

    close(client_sock);
    close(server_sock);
    fclose(log);

    printf(YELLOW "Server shutting down.\n" RESET);

    return 0;
}