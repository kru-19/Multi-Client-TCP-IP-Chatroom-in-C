#include<stdio.h>
#include <sys/select.h>
#include<string.h>
#include<stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include<pthread.h>
pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;
void *receive_messages(void *arg)
{
    int socket_fd = *(int *)arg;
    char recv_buffer[100];
    char line[300];

    int n;
    int i = 0;

    while (1)
    {
        n = recv(socket_fd, recv_buffer,
                 sizeof(recv_buffer), 0);

        if (n <= 0)
            break;

        for (int j = 0; j < n; j++)
        {
            if (recv_buffer[j] == '\n')
            {
                line[i] = '\0';
		
		pthread_mutex_lock(&print_lock);

                printf("\r\n%s", line);
	//	printf("Enter message: ");
          //      fflush(stdout);

		pthread_mutex_unlock(&print_lock);

                i = 0;
            }
            else if (i < sizeof(line) - 1)
            {
                line[i++] = recv_buffer[j];
            }
        }
    }

    printf("\r\nServer disconnected\n");
    return NULL;
}

int main()
{
	pthread_t tid;
        char send_buffer[100];
        char recv_buffer[100];
	char username[30];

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
         server_info.sin_addr.s_addr = inet_addr("127.0.0.1");

         if(connect(soc_id, (struct sockaddr *)&server_info , sizeof(server_info)))
         {
                 perror("connect");
                 return -1;
         }

         printf("Connected to server\n");

	 printf("Enter username: ");
	fgets(username, sizeof(username), stdin);

	username[strcspn(username, "\n")] = '\0';

	strcat(username, "\n");

	 send(soc_id, username, strlen(username), 0);

	  if (pthread_create(&tid, NULL, receive_messages, &soc_id) != 0)
    	    {
       		 perror("pthread_create");
       		 close(soc_id);
        	return 1;
	    }


         while(1)
         {
            //     printf("You > ");
		 printf("Enter message: ");
		 fflush(stdout);

                 if (fgets(send_buffer, sizeof(send_buffer), stdin) == NULL)
                 break;

		 send_buffer[strcspn(send_buffer, "\n")] = '\0';

		
		if (strcmp(send_buffer, "/quit") == 0)
		 {
   			shutdown(soc_id, SHUT_RDWR);
   			 break;
		}
                if( send(soc_id , send_buffer , strlen(send_buffer) , 0) == -1)
                {
                        perror("send");
        		break;
                }

                
         }
	

	 shutdown(soc_id, SHUT_RDWR);
         
	 pthread_join(tid, NULL);

	 close(soc_id);

	 return 0;
}

