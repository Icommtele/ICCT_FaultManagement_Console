#include "syslog_listener.h"
#include "event_queue.h"
#include "logger.h"

#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <sstream>
#include <iostream>

#define SYSLOG_PORT 1514

void start_syslog_listener(EventQueue &queue)
{
    int sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[2048];

    /* Create socket */
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if(sockfd < 0)
    {
        perror("socket");
        APP_LOG_ERROR("Syslog socket creation failed");
        return;
    }

    /* Allow address reuse */
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SYSLOG_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind socket */
    if(bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind");
        APP_LOG_ERROR("Syslog bind failed");
        close(sockfd);
        return;
    }

    APP_LOG_INFO("Syslog listener started on port 1514");

    while(true)
    {
        socklen_t len = sizeof(client_addr);

        int n = recvfrom(sockfd,
                         buffer,
                         sizeof(buffer)-1,
                         0,
                         (struct sockaddr*)&client_addr,
                         &len);

        if(n <= 0)
            continue;

        buffer[n] = '\0';

        /* Get sender IP */
        std::string ip = inet_ntoa(client_addr.sin_addr);

        APP_LOG_INFO(std::string("SYSLOG RAW: ") + buffer);

        /* Build event */
        std::stringstream msg;

        msg << "event=syslog|"
            << "subsystem=" << ip << "|"
            << "timestamp=" << get_timestamp() << "|"
            << "messagetype=syslog|"
            << "values=message:STRING:" << buffer;

        APP_LOG_INFO(msg.str());

        /* Push to queue */
        queue.push(msg.str());
    }

    close(sockfd);
}
