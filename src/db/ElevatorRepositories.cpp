#include "db/ElevatorRepositories.h"

SQLiteElevatorRepository::SQLiteElevatorRepository(Storage& storage)
    : storage_(storage)
{
}

int SQLiteElevatorRepository::add(const Elevator& elevator)
{
    return storage_.insert(elevator);
}

std::optional<Elevator> SQLiteElevatorRepository::findById(int id) const
{
    return storage_.get_optional<Elevator>(id);
}

std::vector<Elevator> SQLiteElevatorRepository::findAll() const
{
    return storage_.get_all<Elevator>();
}

bool SQLiteElevatorRepository::update(const Elevator& elevator)
{
    if (!storage_.get_optional<Elevator>(elevator.id).has_value())
    {
        return false;
    }
    storage_.update(elevator);
    return true;
}

bool SQLiteElevatorRepository::remove(int id)
{
    if (!storage_.get_optional<Elevator>(id).has_value())
    {
        return false;
    }
    storage_.remove<Elevator>(id);
    return true;
}

ElevatorCallRepository::ElevatorCallRepository(Storage& storage)
    : storage_(storage)
{
}

int ElevatorCallRepository::add(const ElevatorCall& call)
{
    return storage_.insert(call);
}

std::optional<ElevatorCall> ElevatorCallRepository::findById(int id) const
{
    return storage_.get_optional<ElevatorCall>(id);
}

std::vector<ElevatorCall> ElevatorCallRepository::findAll() const
{
    return storage_.get_all<ElevatorCall>();
}

bool ElevatorCallRepository::update(const ElevatorCall& call)
{
    if (!storage_.get_optional<ElevatorCall>(call.id).has_value())
    {
        return false;
    }
    storage_.update(call);
    return true;
}

bool ElevatorCallRepository::transitionStatusTransactional(
    ElevatorCall& call,
    const std::string& newStatus,
    const std::string& changedAt,
    const std::string& comment)
{
    const std::string previousStatus = call.status;
    return storage_.transaction([&]() -> bool {
        call.status = newStatus;
        storage_.update(call);

        CallStatusHistory entry{
            0,
            call.id,
            previousStatus,
            newStatus,
            changedAt,
            comment
        };
        storage_.insert(entry);
        return true;
    });
}

std::vector<CallStatusHistory> ElevatorCallRepository::getHistoryByCallId(int callId) const
{
    using namespace sqlite_orm;
    return storage_.get_all<CallStatusHistory>(
        where(c(&CallStatusHistory::callId) == callId),
        order_by(&CallStatusHistory::id).asc()
    );
}
