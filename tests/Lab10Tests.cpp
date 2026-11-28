#include <gtest/gtest.h>
#include <cmath>
#include <memory>
#include <stdexcept>

#include "patterns/ElevatorDispatchFacade.h"

namespace
{
Storage makeInMemoryStorage()
{
    auto storage = createStorage(":memory:");
    storage.on_open = [](sqlite3* db) {
        sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    };
    storage.sync_schema();
    return storage;
}
} // namespace

// --- 1. STATE PATTERN & TRANSACTIONAL HISTORY TESTS ---

TEST(CallStatePatternTest, EnforcesValidTransitionsAndPersistsHistoryTransactionally)
{
    auto storage = makeInMemoryStorage();
    ElevatorDispatchFacade facade(storage);

    int elId = facade.registerElevator({0, "EL-01", "Building A", "Passenger", "active"});
    int callId = facade.registerCall({0, elId, 10, "UP", "2026-11-28 10:00", 25.0, 3, "Registered"});

    // Invalid direct jump Registered -> Completed must throw
    EXPECT_THROW(facade.completeCall(callId, "2026-11-28 10:01"), std::logic_error);
    EXPECT_EQ(facade.findCall(callId)->status, "Registered");
    EXPECT_TRUE(facade.getCallHistory(callId).empty());

    // Valid path: Registered -> Accepted -> Completed
    facade.acceptCall(callId, "2026-11-28 10:01");
    EXPECT_EQ(facade.findCall(callId)->status, "Accepted");

    facade.completeCall(callId, "2026-11-28 10:03");
    EXPECT_EQ(facade.findCall(callId)->status, "Completed");

    // Further transitions from terminal state Completed must throw
    EXPECT_THROW(facade.cancelCall(callId, "2026-11-28 10:04", "Late cancel"), std::logic_error);

    const auto history = facade.getCallHistory(callId);
    ASSERT_EQ(history.size(), 2u);
    EXPECT_EQ(history[0].fromStatus, "Registered");
    EXPECT_EQ(history[0].toStatus, "Accepted");
    EXPECT_EQ(history[1].fromStatus, "Accepted");
    EXPECT_EQ(history[1].toStatus, "Completed");
}

TEST(CallStatePatternTest, SupportsCancellationFromRegisteredAndAcceptedStates)
{
    auto storage = makeInMemoryStorage();
    ElevatorDispatchFacade facade(storage);

    int elId = facade.registerElevator({0, "EL-02", "Building B", "Freight", "active"});
    int c1 = facade.registerCall({0, elId, 5, "DOWN", "2026-11-28 11:00", 10.0, 1, "Registered"});
    int c2 = facade.registerCall({0, elId, 8, "UP", "2026-11-28 11:02", 20.0, 2, "Registered"});

    facade.cancelCall(c1, "2026-11-28 11:01", "Cancelled while registered");
    EXPECT_EQ(facade.findCall(c1)->status, "Cancelled");

    facade.acceptCall(c2, "2026-11-28 11:03");
    facade.cancelCall(c2, "2026-11-28 11:04", "Cancelled while accepted");
    EXPECT_EQ(facade.findCall(c2)->status, "Cancelled");
    EXPECT_THROW(facade.completeCall(c2, "2026-11-28 11:05"), std::logic_error);
}

// --- 2. STRATEGY PATTERN TESTS ---

TEST(PriorityStrategyPatternTest, ComputesAndSwitchesStrategiesAtRuntime)
{
    auto storage = makeInMemoryStorage();
    ElevatorDispatchFacade facade(storage);

    int elId = facade.registerElevator({0, "EL-03", "Building C", "Panoramic", "active"});
    // Floor=10 (norm 0.5), Wait=30s (norm 0.5), Passengers=5 (norm 0.5)
    int callId = facade.registerCall({0, elId, 10, "UP", "2026-11-28 12:00", 30.0, 5, "Registered"});

    facade.setPriorityStrategy(std::make_unique<MaxNormalizedPriorityStrategy>());
    EXPECT_NEAR(facade.evaluateCallPriority(callId), 0.5, 1e-6);

    facade.setPriorityStrategy(std::make_unique<WeightedSumPriorityStrategy>(0.2, 0.5, 0.3));
    // 0.2*10 + 0.5*30 + 0.3*5 = 2.0 + 15.0 + 1.5 = 18.5
    EXPECT_NEAR(facade.evaluateCallPriority(callId), 18.5, 1e-6);

    facade.setPriorityStrategy(std::make_unique<NormalizedWeightedSumPriorityStrategy>(0.2, 0.5, 0.3));
    // (0.2*0.5 + 0.5*0.5 + 0.3*0.5) / 1.0 = 0.5
    EXPECT_NEAR(facade.evaluateCallPriority(callId), 0.5, 1e-6);
}

// --- 3. OBSERVER PATTERN TESTS ---

TEST(CallObserverPatternTest, NotifiesActiveSubscribersAndRespectsUnsubscribe)
{
    auto storage = makeInMemoryStorage();
    ElevatorDispatchFacade facade(storage);

    auto monitor = std::make_shared<QueueMonitorObserver>(false);
    auto logger = std::make_shared<ElevatorWorkLogObserver>(false);
    facade.subscribeObserver(monitor);
    facade.subscribeObserver(logger);

    int elId = facade.registerElevator({0, "EL-04", "Building A", "Passenger", "active"});
    int c1 = facade.registerCall({0, elId, 4, "UP", "2026-11-28 13:00", 12.0, 2, "Registered"});
    EXPECT_EQ(monitor->activeQueueSize(), 1);
    EXPECT_EQ(logger->entries().size(), 1u);

    facade.acceptCall(c1, "2026-11-28 13:01");
    facade.completeCall(c1, "2026-11-28 13:02");
    EXPECT_EQ(monitor->activeQueueSize(), 0);
    EXPECT_EQ(logger->entries().size(), 2u);

    // Unsubscribe monitor; only logger should receive subsequent registration
    facade.unsubscribeObserver(monitor);
    facade.registerCall({0, elId, 9, "DOWN", "2026-11-28 13:05", 18.0, 3, "Registered"});
    EXPECT_EQ(monitor->activeQueueSize(), 0);
    EXPECT_EQ(logger->entries().size(), 3u);
}
