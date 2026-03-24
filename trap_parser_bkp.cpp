#include "trap_parser.h"
#include "logger.h"

#include <sstream>
#include <ctime>

std::string timestamp()
{
    time_t now=time(NULL);
    char buf[64];
    strftime(buf,sizeof(buf),"%Y-%m-%d %H:%M:%S",localtime(&now));
    return std::string(buf);
}

std::string parse_trap(netsnmp_pdu *pdu,const std::string &ip)
{
    netsnmp_variable_list *vars;

    std::stringstream values;
    std::string trap_name;

    for(vars=pdu->variables;vars;vars=vars->next_variable)
    {
        char oid_buf[1024];
        char val_buf[1024];

        snprint_objid(oid_buf,sizeof(oid_buf),vars->name,vars->name_length);
        snprint_value(val_buf,sizeof(val_buf),vars->name,vars->name_length,vars);

        if(trap_name.empty())
            trap_name = oid_buf;

        values << oid_buf << "=" << val_buf << " ";
    }

    std::stringstream msg;

    msg << trap_name
        << "|"
        << values.str()
        << "|"
        << ip
        << "|"
        << timestamp()
        << "|trap";

    std::string event = msg.str();

    APP_LOG_INFO(event);

    return event;
}
