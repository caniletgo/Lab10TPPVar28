#pragma once
#include <memory>
#include <string>

struct PriorityInput
{
    int targetFloor = 1;
    double waitTimeSec = 0.0;
    int passengerCount = 1;

    int maxFloors = 20;
    double maxWaitSec = 60.0;
    int maxPassengers = 10;
};

class IPriorityStrategy
{
public:
    virtual ~IPriorityStrategy() = default;
    virtual std::string name() const = 0;
    virtual double calculate(const PriorityInput& input) const = 0;
};

class MaxNormalizedPriorityStrategy : public IPriorityStrategy
{
public:
    std::string name() const override { return "MaxNormalizedParameters"; }
    double calculate(const PriorityInput& input) const override;
};

class WeightedSumPriorityStrategy : public IPriorityStrategy
{
public:
    WeightedSumPriorityStrategy(double floorWeight = 0.2, double waitWeight = 0.5, double passengerWeight = 0.3);

    std::string name() const override { return "WeightedSum"; }
    double calculate(const PriorityInput& input) const override;

private:
    double floorWeight_;
    double waitWeight_;
    double passengerWeight_;
};

class NormalizedWeightedSumPriorityStrategy : public IPriorityStrategy
{
public:
    NormalizedWeightedSumPriorityStrategy(double floorWeight = 0.2, double waitWeight = 0.5, double passengerWeight = 0.3);

    std::string name() const override { return "NormalizedWeightedSum"; }
    double calculate(const PriorityInput& input) const override;

private:
    double floorWeight_;
    double waitWeight_;
    double passengerWeight_;
};

class CallPriorityEvaluator
{
public:
    explicit CallPriorityEvaluator(std::unique_ptr<IPriorityStrategy> strategy);

    void setStrategy(std::unique_ptr<IPriorityStrategy> newStrategy);
    std::string currentStrategyName() const;
    double evaluate(const PriorityInput& input) const;

private:
    std::unique_ptr<IPriorityStrategy> strategy_;
};
