#include "trap_parser.h"
#include "logger.h"

#include <sstream>
#include <string>
#include <ctime>
#include <vector>

#include <net-snmp/net-snmp-config.h>
#include <net-snmp/net-snmp-includes.h>
/*
std::string get_timestamp()
{
    time_t now = time(NULL);

    char buf[64];

    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));

    return std::string(buf);
}
*/
/* remove MIB prefix (UPS-MIB::upsEstimatedMinutesRemaining → upsEstimatedMinutesRemaining) */
std::string clean_name(const std::string &oid)
{
    size_t pos = oid.find("::");

    if(pos != std::string::npos)
        return oid.substr(pos + 2);

    return oid;
}

std::string parse_trap(netsnmp_pdu *pdu, const std::string &ip)
{
    netsnmp_variable_list *vars;

    std::string trap_name;
    std::vector<std::string> values;

    for(vars = pdu->variables; vars; vars = vars->next_variable)
    {
        char oid_buf[1024];
        char val_buf[1024];

        snprint_objid(oid_buf, sizeof(oid_buf), vars->name, vars->name_length);
        snprint_value(val_buf, sizeof(val_buf), vars->name, vars->name_length, vars);

        std::string oid = oid_buf;
        std::string raw = val_buf;

        std::string type;
        std::string val;

        /* Extract type and value from "INTEGER: 1000 minutes" */
        size_t pos = raw.find(":");
        if(pos != std::string::npos)
        {
            type = raw.substr(0,pos);
            val  = raw.substr(pos+1);
        }
        else
        {
            type = "UNKNOWN";
            val  = raw;
        }

        /* Trim leading space */
        while(!val.empty() && val[0]==' ')
            val.erase(0,1);

        /* Remove units like minutes/seconds */
        size_t space = val.find(" ");
        if(space != std::string::npos)
            val = val.substr(0,space);

        /* Trap name comes from snmpTrapOID */
        if(oid.find("snmpTrapOID") != std::string::npos)
        {
            trap_name = clean_name(val);
            continue;
        }

        /* Skip sysUpTime */
        if(oid.find("sysUpTime") != std::string::npos)
            continue;

        std::string name = clean_name(oid);

        std::stringstream metric;
        metric << name << ":" << type << ":" << val;

        values.push_back(metric.str());
    }

    /* Join values with comma */
    std::stringstream value_stream;

    for(size_t i=0;i<values.size();i++)
    {
        value_stream<<values[i];

        if(i!=values.size()-1)
            value_stream<<",";
    }

    /* If snmpTrapOID not found (SNMPv1 trap), use enterprise OID */
if(trap_name.empty())
{
    char oid_buf[1024];

    snprint_objid(oid_buf, sizeof(oid_buf),
                  pdu->enterprise,
                  pdu->enterprise_length);

    trap_name = clean_name(oid_buf);
}
    std::stringstream msg;

    msg << "event=" << trap_name << "|"
        << "subsystem=" << ip << "|"
        << "timestamp=" << get_timestamp() << "|"
        << "messagetype=trap|"
        << "values=" << value_stream.str();

    APP_LOG_INFO(msg.str());

    return msg.str();
}
