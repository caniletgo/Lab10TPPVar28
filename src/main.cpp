#include <cstdio>
#include <iomanip>
#include <iostream>
#include <memory>

#include "patterns/ElevatorDispatchFacade.h"

int main()
{
    const std::string dbFile = "elevator_patterns.db";
    std::remove(dbFile.c_str());

    auto storage = createStorage(dbFile);
    storage.on_open = [](sqlite3* db) {
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    };
    storage.sync_schema();

    ElevatorDispatchFacade facade(storage);

    auto queueMonitor = std::make_shared<QueueMonitorObserver>(true);
    auto workLogger = std::make_shared<ElevatorWorkLogObserver>(true);
    facade.subscribeObserver(queueMonitor);
    facade.subscribeObserver(workLogger);

    std::cout << "====================================================================\n";
    std::cout << "1. FACADE & OBSERVER DEMO (CALL REGISTRATION & COMPLETION EVENTS)\n";
    std::cout << "====================================================================\n";

    int el1 = facade.registerElevator({0, "EL-01", "Building A", "Passenger", "active"});
    int call1 = facade.registerCall({0, el1, 14, "UP", "2026-11-28 09:10", 42.0, 4, "Registered"});
    int call2 = facade.registerCall({0, el1, 6, "DOWN", "2026-11-28 09:12", 15.0, 2, "Registered"});

    std::cout << "\n====================================================================\n";
    std::cout << "2. STRATEGY PATTERN DEMO (3 CALL PRIORITY ALGORITHMS)\n";
    std::cout << "====================================================================\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Call #1 params: Floor=14, WaitTime=42.0s, Passengers=4\n";

    facade.setPriorityStrategy(std::make_unique<MaxNormalizedPriorityStrategy>());
    std::cout << "  Strategy [" << facade.currentPriorityStrategyName() << "] -> "
              << facade.evaluateCallPriority(call1) << '\n';

    facade.setPriorityStrategy(std::make_unique<WeightedSumPriorityStrategy>());
    std::cout << "  Strategy [" << facade.currentPriorityStrategyName() << "] -> "
              << facade.evaluateCallPriority(call1) << '\n';

    facade.setPriorityStrategy(std::make_unique<NormalizedWeightedSumPriorityStrategy>());
    std::cout << "  Strategy [" << facade.currentPriorityStrategyName() << "] -> "
              << facade.evaluateCallPriority(call1) << '\n';

    std::cout << "\n====================================================================\n";
    std::cout << "3. STATE PATTERN & TRANSACTIONAL HISTORY DEMO\n";
    std::cout << "====================================================================\n";

    try
    {
        std::cout << "[Invalid Transition Test] Trying to complete Registered call #1 directly...\n";
        facade.completeCall(call1, "2026-11-28 09:13");
    }
    catch (const std::exception& ex)
    {
        std::cout << "  [Blocked by State] " << ex.what() << '\n';
    }

    facade.acceptCall(call1, "2026-11-28 09:13");
    std::cout << "Call #1 status after accept: " << facade.findCall(call1)->status << '\n';

    facade.completeCall(call1, "2026-11-28 09:15");
    std::cout << "Call #1 status after complete: " << facade.findCall(call1)->status << '\n';

    std::cout << "\n--- Unsubscribing QueueMonitorObserver before cancelling Call #2 ---\n";
    facade.unsubscribeObserver(queueMonitor);
    facade.cancelCall(call2, "2026-11-28 09:16", "Passenger left the floor");
    std::cout << "Call #2 status after cancel: " << facade.findCall(call2)->status << '\n';

    std::cout << "\n--- SQLite CallStatusHistory for Call #1 ---\n";
    for (const auto& h : facade.getCallHistory(call1))
    {
        std::cout << "  History #" << h.id << ": " << h.fromStatus << " -> " << h.toStatus
                  << " at " << h.changedAt << " (" << h.comment << ")\n";
    }

    std::cout << "\nTotal ElevatorWorkLog records: " << workLogger->entries().size() << '\n';
    return 0;
}
