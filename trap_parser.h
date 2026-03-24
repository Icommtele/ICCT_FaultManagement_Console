#ifndef TRAP_PARSER_H
#define TRAP_PARSER_H

#include <string>
#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>

std::string parse_trap(netsnmp_pdu *pdu,const std::string &ip);

#endif
