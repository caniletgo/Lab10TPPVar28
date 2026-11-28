#pragma once
#include <memory>
#include <string>
#include <vector>
#include "db/Database.h"
#include "db/ElevatorRepositories.h"
#include "patterns/CallObserver.h"
#include "patterns/CallState.h"
#include "patterns/PriorityStrategy.h"

class ElevatorDispatchFacade
{
public:
    explicit ElevatorDispatchFacade(
        Storage& storage,
        std::unique_ptr<IPriorityStrategy> initialStrategy = std::make_unique<NormalizedWeightedSumPriorityStrategy>());

    int registerElevator(const Elevator& elevator);
    int registerCall(ElevatorCall call);

    void acceptCall(int callId, const std::string& timestamp);
    void completeCall(int callId, const std::string& timestamp);
    void cancelCall(int callId, const std::string& timestamp, const std::string& reason);

    void setPriorityStrategy(std::unique_ptr<IPriorityStrategy> strategy);
    std::string currentPriorityStrategyName() const;
    double evaluateCallPriority(int callId) const;

    void subscribeObserver(const std::shared_ptr<ICallObserver>& observer);
    void unsubscribeObserver(const std::shared_ptr<ICallObserver>& observer);

    std::optional<ElevatorCall> findCall(int callId) const;
    std::vector<CallStatusHistory> getCallHistory(int callId) const;

private:
    SQLiteElevatorRepository elevatorRepo_;
    ElevatorCallRepository callRepo_;
    CallPriorityEvaluator priorityEvaluator_;
    CallEventPublisher eventPublisher_;
};
