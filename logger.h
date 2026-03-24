#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <ctime>

inline std::string get_timestamp()
{
    time_t now = time(NULL);
    char buf[64];
    strftime(buf,sizeof(buf),"%d-%m-%Y %H:%M:%S",localtime(&now));
    return std::string(buf);
}

#define APP_LOG_INFO(msg) \
std::cout<<"["<<get_timestamp()<<"] [INFO] "<<msg<<std::endl;

#define APP_LOG_ERROR(msg) \
std::cout<<"["<<get_timestamp()<<"] [ERROR] "<<msg<<std::endl;

#endif
