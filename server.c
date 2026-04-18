#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdint.h>
#include <errno.h>

#include "networks.h"
#include "safeUtil.h"
#include "PDUops.h"
#include "pollLib.h"

#define MAXBUF 1024
#define DEBUG_FLAG 1

void recvFromClient(int clientSocket);
int checkArgs(int argc, char *argv[]);


void addNewSocket( int main_socket){
    int clientSocket = tcpAccept(main_socket, DEBUG_FLAG);
    addToPollSet(clientSocket);
    printf("New client added to poll set, socket: %d\n", clientSocket);
}


void handleClient(int client_socket){
    uint8_t buffer[MAXBUF];
    int recvResult = recvPDU(client_socket, buffer, MAXBUF);
    if(recvResult == 0 || ((recvResult < 0) && (errno == ECONNRESET))){
        printf("Client on socket %d disconnected\n", client_socket);
        removeFromPollSet(client_socket);
        close(client_socket);
    }
    else{
        printf("Message received on socket %d, length: %ld Data: %s\n", client_socket, strlen((char *)buffer), buffer);
    }
}

int checkArgs(int argc, char *argv[])
{
	// Checks args and returns port number
	int portNumber = 0;

	if (argc > 2)
	{
		fprintf(stderr, "Usage %s [optional port number]\n", argv[0]);
		exit(-1);
	}
	
	if (argc == 2)
	{
		portNumber = atoi(argv[1]);
	}
	
	return portNumber;
}


int main(int argc, char *argv[])
{
	int mainServerSocket = 0;   //socket descriptor for the server socket
	int clientSocket = 0;   //socket descriptor for the client socket
	int portNumber = 0;
	portNumber = checkArgs(argc, argv);
	
	//create the server socket
	mainServerSocket = tcpServerSetup(portNumber);
    setupPollSet();
    addToPollSet(mainServerSocket);
    while(1){
        int socket = pollCall(POLL_WAIT_FOREVER);
        if(socket == mainServerSocket){
            addNewSocket(mainServerSocket);
        }
        else{
            handleClient(socket);
        }
    }
	/* close the sockets */
	close(clientSocket);
	close(mainServerSocket);
	
	return 0;
}

