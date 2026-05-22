
//concurrent server.c program
#include"header.h"
struct sockaddr_in c_addr;
void sort_data(char *s)
{
	char t;
	int i,j;

	for(i=0;i<strlen(s)-1;i++)
	{
		for(j=0;j<strlen(s)-1-i;j++)
		{
			if(s[j]>s[j+1])
			{
				t=s[j];
				s[j]=s[j+1];
				s[j+1]=t;
			}
		}
	}
}
void client_info()
{
	printf("*******************************\n");
	printf("client port no:%d\n",ntohs(c_addr.sin_port));
	printf("client ip_address:%s\n",inet_ntoa(c_addr.sin_addr));
	printf("*****************************\n");
}
int main(int argc,char **argv)
{
	if(argc!=3)
https://github.com/vijay1923	{
		printf("usage: ./server port_num ip_address\n");
		return 0;
	}
	int sfd,nsfd,len,b,l,i;
	char s[20];
	struct sockaddr_in  s_addr;
	/**********    socket()  ***************/
	sfd=socket(AF_INET,SOCK_STREAM,0);
	if(sfd<0)
	{
		perror("Socket:");
		return 0;
	}

	/***********   bind() ****************/
	s_addr.sin_family=AF_INET;
	s_addr.sin_port= htons(atoi(argv[1]));
	s_addr.sin_addr.s_addr=inet_addr(argv[2]);
	len=sizeof(s_addr);

	b= bind(sfd,(struct sockaddr*) &s_addr,len);
	if(b<0)
	{
		perror("Bind:");
		return 0;
	}

	/************** listen() *******************/
	l= listen(sfd,5);
	if(l<0)
	{ 
		perror("Listen:");
		return 0;
	}

	/****************** accept() ****************/
	while(1)
	{
		printf("waiting for the client incoming request\n" );
		nsfd=accept(sfd,(struct sockaddr*)&c_addr,&len);
		if(nsfd<0)
		{
			perror("Accept:");
			return 0;
		}
		printf("client request Accepted\n");
		if(fork()==0)
		{
			client_info();
			while(1)
			{
				read(nsfd,s,sizeof(s));
				if(strcmp(s,"bye")==0)
					break;
				sort_data(s);
				write(nsfd,s,strlen(s)+1);
			}
		}
	}
	close(sfd);
	close(nsfd);
}



