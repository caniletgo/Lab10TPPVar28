#pragma once
#include <string>
#include <sqlite_orm/sqlite_orm.h>
#include "domain/Elevator.h"
#include "domain/ElevatorCall.h"
#include "domain/CallStatusHistory.h"

inline auto createStorage(const std::string& filename)
{
    using namespace sqlite_orm;
    return make_storage(
        filename,
        make_table(
            "Elevator",
            make_column("id", &Elevator::id, primary_key().autoincrement()),
            make_column("code", &Elevator::code, not_null()),
            make_column("building", &Elevator::building, not_null()),
            make_column("type", &Elevator::type, not_null()),
            make_column("status", &Elevator::status, not_null())
        ),
        make_table(
            "ElevatorCall",
            make_column("id", &ElevatorCall::id, primary_key().autoincrement()),
            make_column("elevatorId", &ElevatorCall::elevatorId),
            make_column("targetFloor", &ElevatorCall::targetFloor),
            make_column("direction", &ElevatorCall::direction, not_null()),
            make_column("callTime", &ElevatorCall::callTime, not_null()),
            make_column("waitTimeSec", &ElevatorCall::waitTimeSec),
            make_column("passengerCount", &ElevatorCall::passengerCount),
            make_column("status", &ElevatorCall::status, not_null()),
            foreign_key(&ElevatorCall::elevatorId).references(&Elevator::id)
        ),
        make_table(
            "CallStatusHistory",
            make_column("id", &CallStatusHistory::id, primary_key().autoincrement()),
            make_column("callId", &CallStatusHistory::callId),
            make_column("fromStatus", &CallStatusHistory::fromStatus, not_null()),
            make_column("toStatus", &CallStatusHistory::toStatus, not_null()),
            make_column("changedAt", &CallStatusHistory::changedAt, not_null()),
            make_column("comment", &CallStatusHistory::comment, not_null()),
            foreign_key(&CallStatusHistory::callId).references(&ElevatorCall::id)
        )
    );
}

using Storage = decltype(createStorage(""));
