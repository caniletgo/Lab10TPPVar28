#pragma once
#include <optional>
#include <string>
#include <vector>
#include "db/Database.h"

class IElevatorRepository
{
public:
    virtual ~IElevatorRepository() = default;
    virtual int add(const Elevator& elevator) = 0;
    virtual std::optional<Elevator> findById(int id) const = 0;
    virtual std::vector<Elevator> findAll() const = 0;
    virtual bool update(const Elevator& elevator) = 0;
    virtual bool remove(int id) = 0;
};

class SQLiteElevatorRepository : public IElevatorRepository
{
public:
    explicit SQLiteElevatorRepository(Storage& storage);

    int add(const Elevator& elevator) override;
    std::optional<Elevator> findById(int id) const override;
    std::vector<Elevator> findAll() const override;
    bool update(const Elevator& elevator) override;
    bool remove(int id) override;

private:
    Storage& storage_;
};

class ElevatorCallRepository
{
public:
    explicit ElevatorCallRepository(Storage& storage);

    int add(const ElevatorCall& call);
    std::optional<ElevatorCall> findById(int id) const;
    std::vector<ElevatorCall> findAll() const;
    bool update(const ElevatorCall& call);
    bool transitionStatusTransactional(
        ElevatorCall& call,
        const std::string& newStatus,
        const std::string& changedAt,
        const std::string& comment);
    std::vector<CallStatusHistory> getHistoryByCallId(int callId) const;

private:
    Storage& storage_;
};
