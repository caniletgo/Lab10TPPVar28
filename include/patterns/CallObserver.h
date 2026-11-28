#pragma once
#include <memory>
#include <string>
#include <vector>

enum class CallEventType
{
    CallRegistered,
    CallCompleted
};

struct ElevatorCallEvent
{
    CallEventType type;
    int callId = 0;
    int elevatorId = 0;
    int targetFloor = 0;
    std::string status;
    std::string timestamp;
};

class ICallObserver
{
public:
    virtual ~ICallObserver() = default;
    virtual void onCallEvent(const ElevatorCallEvent& event) = 0;
};

class CallEventPublisher
{
public:
    void subscribe(const std::shared_ptr<ICallObserver>& observer);
    void unsubscribe(const std::shared_ptr<ICallObserver>& observer);
    void notify(const ElevatorCallEvent& event);

private:
    std::vector<std::weak_ptr<ICallObserver>> observers_;
};

class QueueMonitorObserver : public ICallObserver
{
public:
    explicit QueueMonitorObserver(bool verbose = true);

    void onCallEvent(const ElevatorCallEvent& event) override;
    int activeQueueSize() const noexcept;

private:
    int activeQueueSize_ = 0;
    bool verbose_ = true;
};

class ElevatorWorkLogObserver : public ICallObserver
{
public:
    explicit ElevatorWorkLogObserver(bool verbose = true);

    void onCallEvent(const ElevatorCallEvent& event) override;
    const std::vector<std::string>& entries() const noexcept;

private:
    std::vector<std::string> entries_;
    bool verbose_ = true;
};
