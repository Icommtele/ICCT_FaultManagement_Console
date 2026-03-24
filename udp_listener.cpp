#include "udp_listener.h"
#include "trap_parser.h"
#include "logger.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>

#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>

void start_udp_listener(EventQueue &queue)
{
    int sockfd;
    char buffer[65535];

    struct sockaddr_in server{}, client{};
    socklen_t len = sizeof(client);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(162);

    if(bind(sockfd,(struct sockaddr*)&server,sizeof(server)) < 0)
    {
        perror("bind");
        return;
    }

    APP_LOG_INFO("UDP Trap listener started");

    while(true)
    {
        int n = recvfrom(sockfd,buffer,sizeof(buffer),0,
                         (struct sockaddr*)&client,&len);

        if(n <= 0)
            continue;

        std::string ip = inet_ntoa(client.sin_addr);

        /* Create SNMP session + PDU */
        netsnmp_session session{};
        snmp_sess_init(&session);

        netsnmp_pdu *pdu = snmp_pdu_create(SNMP_MSG_TRAP2);

        if(!pdu)
        {
            APP_LOG_ERROR("Failed to create PDU");
            continue;
        }

        /* Decode packet */
        int ret = snmp_parse(NULL,&session,pdu,(u_char*)buffer,n);

        if(ret != SNMP_ERR_NOERROR)
        {
            APP_LOG_ERROR("SNMP parse failed");
            snmp_free_pdu(pdu);
            continue;
        }

        std::string event = parse_trap(pdu, ip);

        queue.push(event);

        snmp_free_pdu(pdu);
    }
}
