#pragma once
#include <string>

struct ElevatorCall
{
    int id = 0;
    int elevatorId = 0;
    int targetFloor = 0;
    std::string direction;
    std::string callTime;
    double waitTimeSec = 0.0;
    int passengerCount = 1;
    std::string status = "Registered";
};
