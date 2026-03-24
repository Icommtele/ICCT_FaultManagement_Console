#include "sender.h"
#include "config.h"
#include "logger.h"
#include<syslog.h>

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

void start_sender(EventQueue &queue)
{

    openlog("snmptrap", LOG_PID | LOG_CONS, LOG_USER);
    
    APP_LOG_INFO("Sender thread started");

    while(true)
    {
        std::string event=queue.pop();

        int sock=socket(AF_INET,SOCK_STREAM,0);

        struct sockaddr_in server;

        server.sin_family=AF_INET;
        server.sin_port=htons(PHP_SERVER_PORT);
        inet_pton(AF_INET,PHP_SERVER_IP,&server.sin_addr);

        if(connect(sock,(struct sockaddr*)&server,sizeof(server))<0)
        {
            APP_LOG_ERROR("PHP connection failed");
            close(sock);
            continue;
        }

        send(sock,event.c_str(),event.size(),0);

        syslog(LOG_INFO, "%s", event.c_str());

        APP_LOG_INFO("Sent: "+event);

        close(sock);
    }
}
