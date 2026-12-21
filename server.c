#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<pthread.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<netinet/ip.h>
#define MAX_CLIENTS 10

struct client
{
    int fd;
    char username[30];
};
struct client clients[MAX_CLIENTS];
int client_count = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

int receive_username(int client_fd, char *username, int size)
{
    int i = 0;
    char ch;

    while (1)
    {
        int n = recv(client_fd, &ch, 1, 0);

        if (n <= 0)
            return -1;

        if (ch == '\n')
            break;

        if (i < size - 1)
            username[i++] = ch;
    }

    username[i] = '\0';

    return i;
}

void *broadcast_message(int client_fd,char * buffer, int len)
{
	pthread_mutex_lock(&lock);

	for(int i=0 ;i<MAX_CLIENTS; i++)
	{
		if(clients[i].fd != -1)
		{
			send(clients[i].fd, buffer , len, 0);
	        }
    	}

    pthread_mutex_unlock(&lock);
}

void broadcast_except(int skip_fd, char *buffer, int len)
{
    pthread_mutex_lock(&lock);

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i].fd != -1 && clients[i].fd != skip_fd)
            send(clients[i].fd, buffer, len, 0);
    }

    pthread_mutex_unlock(&lock);
}

void send_user_list(int client_fd)
{
//    char message[300] = "Connected users:\n";
	char message[300] = "---------- Online Users ----------\n";

    pthread_mutex_lock(&lock);

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i].fd != -1)
        {
            strcat(message, clients[i].username);
            strcat(message, "\n");
        }
    }
	strcat(message, "----------------------------------\n");

    pthread_mutex_unlock(&lock);

    send(client_fd, message, strlen(message), 0);
}

void *client_handler(void *data)
{
    int client_fd = *(int *)data;
    free(data);

    char buffer[100];
    int n;

    while (1)
    {
        n = recv(client_fd, buffer, sizeof(buffer)-1 , 0);

        if (n > 0)
        {
            buffer[n] = '\0';

	    buffer[strcspn(buffer, "\n")] = '\0';

	    if (strcmp(buffer, "/users") == 0)
	    {
    			send_user_list(client_fd);
    			continue;
	    }

	if (strcmp(buffer, "/help") == 0)
	{
	    char help_msg[] =
    "---------- Available Commands ----------\n"
    "/users  - Show online users\n"
    "/help   - Show available commands\n"
    "/quit   - Leave the chat\n"
    "----------------------------------------\n";

    	   send(client_fd, help_msg, strlen(help_msg), 0);
           continue;
	}	
         printf("Client says: %s\n", buffer);

	 char message[150];

	pthread_mutex_lock(&lock);

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
    		if (clients[i].fd == client_fd)
    		{
       			 snprintf(message, sizeof(message), "%s: %s\n",clients[i].username, buffer);
        		 break;
    		}
	}

	pthread_mutex_unlock(&lock);

	broadcast_message(client_fd, message, strlen(message));

                    }
        else if (n == 0)
        {
            printf("Client disconnected\n");
            break;
        }
        else
        {
            perror("recv");
            break;
        }
    }

    // Common cleanup
    //
    char left_msg[100] = "";
    pthread_mutex_lock(&lock);

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i].fd == client_fd)
        {

	    snprintf(left_msg, sizeof(left_msg),"%s left the chat\n", clients[i].username);		
            clients[i].fd = -1;
            client_count--;
            break;
        }
    }

    printf("Total clients connected: %d\n", client_count);

    pthread_mutex_unlock(&lock);
	
    if (strlen(left_msg) > 0)
    {
    	broadcast_message(client_fd, left_msg, strlen(left_msg));
    }
    close(client_fd);

    return NULL;
}


int main()
{
	pthread_t td;

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
    		clients[i].fd = -1;
	}

        int soc_id = socket(AF_INET , SOCK_STREAM , 0);
        if(soc_id == -1)
        {
                printf("socket");
                return -1;
        }

	 printf("Socket created\n");

         struct sockaddr_in server_info;
         server_info.sin_family = AF_INET ;
         server_info.sin_port = htons(6333);
         server_info.sin_addr.s_addr = INADDR_ANY;

         if(bind(soc_id , (struct sockaddr *)&server_info , sizeof(server_info)) == -1)
	 {
        	perror("bind");
        	close(soc_id);
        	return 1;
    	 }
	 printf("Bind successful\n");

         if(listen(soc_id , 5) == -1)
	 {
	
        	perror("listen");
        	close(soc_id);
        	return 1;
    	 }

    	 printf("Waiting for client...\n");
	
 	 while(1)
	 {

        	int client_fd = accept(soc_id , NULL, NULL);
         	if(client_fd == -1)
		{
                 	perror("accept");
       			return 1;
		}

		printf("Client Connected\n");

		char username[30];

		if (receive_username(client_fd, username, sizeof(username)) == -1)
		{
    			close(client_fd);
    			continue;
		}

		pthread_mutex_lock(&lock);

		int i;

		for (i = 0; i < MAX_CLIENTS; i++)
		{
    			if (clients[i].fd == -1)
    			{
        			clients[i].fd = client_fd;

       				 strcpy(clients[i].username, username);

        			client_count++;
        			break;
    			}
		}

		if (i == MAX_CLIENTS)
		{
    			printf("Maximum clients reached\n");
    			pthread_mutex_unlock(&lock);
   			 close(client_fd);
  			  continue;
		}

		printf("Total clients connected: %d\n", client_count);

		pthread_mutex_unlock(&lock);

		if (i != MAX_CLIENTS)
		{
    			char join_msg[100];

    			snprintf(join_msg, sizeof(join_msg), "%s joined the chat\n", clients[i].username);

   			broadcast_except(client_fd, join_msg, strlen(join_msg));
		}	

		int *new_fd = malloc(sizeof(int));

		if (new_fd == NULL)
        	{
            		perror("malloc");
            		close(client_fd);
            		continue;
        	}
		*new_fd = client_fd;

		if(pthread_create(&td, NULL , client_handler , new_fd)!= 0)
		{
            		perror("pthread_create");
            		free(new_fd);
            		close(client_fd);
            		continue;
        	}
		 
    	   pthread_detach(td);
       }

    close(soc_id);

    return 0;
}

