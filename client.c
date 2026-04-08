#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define SERVER_IP "127.0.0.1"
#define PORT 8000
#define BUFFER_SIZE 1024

int main()
{
  int sock;

  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0)
  {
    perror("Socket failed!");
    return -1;
  }


  //buffer to hold messages
  char buffer[BUFFER_SIZE];

  struct sockaddr_in server;

  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);

  //converting string IP address to binary for sin_addr
  if (inet_pton(AF_INET, SERVER_IP, &server.sin_addr) <= 0)
  {
    perror("Invalid address");
    return 1;
  }

  //connection to server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
  {
    perror("connection failed!");
    return 1;
  }


  while(1){
    printf("Enter a message to send:");
    fgets(buffer, sizeof(buffer), stdin);
    if (send(sock, buffer, strlen(buffer), 0) < 0)
    {
      perror("Send failed!");
      break;
    }

    int bytes_received = recv(sock, buffer, sizeof(buffer), 0);
    if(bytes_received <= 0)
    {
      printf("Server disconnected or error\n");
      break;
    }

    buffer[bytes_received] = '\0';
    printf("Server echoed: %s\n", buffer);
  }

  close(sock);
  return 0;
}
