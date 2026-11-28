#pragma once
#include <string>

struct CallStatusHistory
{
    int id = 0;
    int callId = 0;
    std::string fromStatus;
    std::string toStatus;
    std::string changedAt;
    std::string comment;
};
