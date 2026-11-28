#include "patterns/ElevatorDispatchFacade.h"
#include <stdexcept>
#include <utility>

ElevatorDispatchFacade::ElevatorDispatchFacade(
    Storage& storage,
    std::unique_ptr<IPriorityStrategy> initialStrategy)
    : elevatorRepo_(storage),
      callRepo_(storage),
      priorityEvaluator_(std::move(initialStrategy))
{
}

int ElevatorDispatchFacade::registerElevator(const Elevator& elevator)
{
    return elevatorRepo_.add(elevator);
}

int ElevatorDispatchFacade::registerCall(ElevatorCall call)
{
    call.status = "Registered";
    const int callId = callRepo_.add(call);
    call.id = callId;

    eventPublisher_.notify(ElevatorCallEvent{
        CallEventType::CallRegistered,
        call.id,
        call.elevatorId,
        call.targetFloor,
        call.status,
        call.callTime
    });

    return callId;
}

void ElevatorDispatchFacade::acceptCall(int callId, const std::string& timestamp)
{
    auto callOpt = callRepo_.findById(callId);
    if (!callOpt.has_value())
    {
        throw std::invalid_argument("Call not found: ID = " + std::to_string(callId));
    }

    ElevatorCall call = *callOpt;
    CallStateContext stateCtx = CallStateContext::fromStatusName(call.status);
    stateCtx.accept();

    callRepo_.transitionStatusTransactional(
        call,
        stateCtx.currentStatusName(),
        timestamp,
        "Elevator dispatched and call accepted"
    );
}

void ElevatorDispatchFacade::completeCall(int callId, const std::string& timestamp)
{
    auto callOpt = callRepo_.findById(callId);
    if (!callOpt.has_value())
    {
        throw std::invalid_argument("Call not found: ID = " + std::to_string(callId));
    }

    ElevatorCall call = *callOpt;
    CallStateContext stateCtx = CallStateContext::fromStatusName(call.status);
    stateCtx.complete();

    callRepo_.transitionStatusTransactional(
        call,
        stateCtx.currentStatusName(),
        timestamp,
        "Passengers delivered and call completed"
    );

    eventPublisher_.notify(ElevatorCallEvent{
        CallEventType::CallCompleted,
        call.id,
        call.elevatorId,
        call.targetFloor,
        call.status,
        timestamp
    });
}

void ElevatorDispatchFacade::cancelCall(int callId, const std::string& timestamp, const std::string& reason)
{
    auto callOpt = callRepo_.findById(callId);
    if (!callOpt.has_value())
    {
        throw std::invalid_argument("Call not found: ID = " + std::to_string(callId));
    }

    ElevatorCall call = *callOpt;
    CallStateContext stateCtx = CallStateContext::fromStatusName(call.status);
    stateCtx.cancel();

    callRepo_.transitionStatusTransactional(
        call,
        stateCtx.currentStatusName(),
        timestamp,
        reason
    );
}

void ElevatorDispatchFacade::setPriorityStrategy(std::unique_ptr<IPriorityStrategy> strategy)
{
    priorityEvaluator_.setStrategy(std::move(strategy));
}

std::string ElevatorDispatchFacade::currentPriorityStrategyName() const
{
    return priorityEvaluator_.currentStrategyName();
}

double ElevatorDispatchFacade::evaluateCallPriority(int callId) const
{
    auto callOpt = callRepo_.findById(callId);
    if (!callOpt.has_value())
    {
        throw std::invalid_argument("Call not found: ID = " + std::to_string(callId));
    }

    PriorityInput input{
        callOpt->targetFloor,
        callOpt->waitTimeSec,
        callOpt->passengerCount
    };
    return priorityEvaluator_.evaluate(input);
}

void ElevatorDispatchFacade::subscribeObserver(const std::shared_ptr<ICallObserver>& observer)
{
    eventPublisher_.subscribe(observer);
}

void ElevatorDispatchFacade::unsubscribeObserver(const std::shared_ptr<ICallObserver>& observer)
{
    eventPublisher_.unsubscribe(observer);
}

std::optional<ElevatorCall> ElevatorDispatchFacade::findCall(int callId) const
{
    return callRepo_.findById(callId);
}

std::vector<CallStatusHistory> ElevatorDispatchFacade::getCallHistory(int callId) const
{
    return callRepo_.getHistoryByCallId(callId);
}
