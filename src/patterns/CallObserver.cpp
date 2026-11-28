#include "patterns/CallObserver.h"
#include <algorithm>
#include <iostream>

void CallEventPublisher::subscribe(const std::shared_ptr<ICallObserver>& observer)
{
    if (!observer) return;
    observers_.push_back(observer);
}

void CallEventPublisher::unsubscribe(const std::shared_ptr<ICallObserver>& observer)
{
    std::erase_if(observers_, [&](const std::weak_ptr<ICallObserver>& weakObs) {
        auto locked = weakObs.lock();
        return !locked || locked == observer;
    });
}

void CallEventPublisher::notify(const ElevatorCallEvent& event)
{
    std::erase_if(observers_, [](const std::weak_ptr<ICallObserver>& weakObs) {
        return weakObs.expired();
    });

    for (const auto& weakObs : observers_)
    {
        if (auto observer = weakObs.lock())
        {
            observer->onCallEvent(event);
        }
    }
}

QueueMonitorObserver::QueueMonitorObserver(bool verbose)
    : verbose_(verbose)
{
}

void QueueMonitorObserver::onCallEvent(const ElevatorCallEvent& event)
{
    if (event.type == CallEventType::CallRegistered)
    {
        ++activeQueueSize_;
        if (verbose_)
        {
            std::cout << "  [QueueMonitor] Call #" << event.callId
                      << " added to queue. Active calls: " << activeQueueSize_ << '\n';
        }
    }
    else if (event.type == CallEventType::CallCompleted)
    {
        if (activeQueueSize_ > 0) --activeQueueSize_;
        if (verbose_)
        {
            std::cout << "  [QueueMonitor] Call #" << event.callId
                      << " finished. Active calls: " << activeQueueSize_ << '\n';
        }
    }
}

int QueueMonitorObserver::activeQueueSize() const noexcept
{
    return activeQueueSize_;
}

ElevatorWorkLogObserver::ElevatorWorkLogObserver(bool verbose)
    : verbose_(verbose)
{
}

void ElevatorWorkLogObserver::onCallEvent(const ElevatorCallEvent& event)
{
    const std::string eventName =
        (event.type == CallEventType::CallRegistered) ? "REGISTERED" : "COMPLETED";
    const std::string record = "[" + event.timestamp + "] " + eventName
        + " | Call #" + std::to_string(event.callId)
        + " | Elevator #" + std::to_string(event.elevatorId)
        + " | Floor " + std::to_string(event.targetFloor);

    entries_.push_back(record);
    if (verbose_)
    {
        std::cout << "  [ElevatorWorkLog] " << record << '\n';
    }
}

const std::vector<std::string>& ElevatorWorkLogObserver::entries() const noexcept
{
    return entries_;
}
