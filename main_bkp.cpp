#include "udp_listener.h"
#include "sender.h"
#include "event_queue.h"
#include "logger.h"

#include <thread>

/* SNMP headers */
#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>

int main()
{
    /* Initialize SNMP library + load MIBs */
    init_snmp("trap_collector");

    APP_LOG_INFO("Trap Collector Starting");

    EventQueue queue;

    std::thread listener(start_udp_listener, std::ref(queue));
    std::thread sender(start_sender, std::ref(queue));

    listener.join();
    sender.join();

    return 0;
}
