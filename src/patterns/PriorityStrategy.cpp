#include "patterns/PriorityStrategy.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace
{
double clampUnit(double value)
{
    return std::clamp(value, 0.0, 1.0);
}

double normFloor(const PriorityInput& input)
{
    if (input.maxFloors <= 0) return 0.0;
    return clampUnit(static_cast<double>(input.targetFloor) / static_cast<double>(input.maxFloors));
}

double normWait(const PriorityInput& input)
{
    if (input.maxWaitSec <= 0.0) return 0.0;
    return clampUnit(input.waitTimeSec / input.maxWaitSec);
}

double normPassengers(const PriorityInput& input)
{
    if (input.maxPassengers <= 0) return 0.0;
    return clampUnit(static_cast<double>(input.passengerCount) / static_cast<double>(input.maxPassengers));
}
} // namespace

double MaxNormalizedPriorityStrategy::calculate(const PriorityInput& input) const
{
    return std::max({normFloor(input), normWait(input), normPassengers(input)});
}

WeightedSumPriorityStrategy::WeightedSumPriorityStrategy(
    double floorWeight, double waitWeight, double passengerWeight)
    : floorWeight_(floorWeight), waitWeight_(waitWeight), passengerWeight_(passengerWeight)
{
}

double WeightedSumPriorityStrategy::calculate(const PriorityInput& input) const
{
    return floorWeight_ * static_cast<double>(input.targetFloor)
         + waitWeight_ * input.waitTimeSec
         + passengerWeight_ * static_cast<double>(input.passengerCount);
}

NormalizedWeightedSumPriorityStrategy::NormalizedWeightedSumPriorityStrategy(
    double floorWeight, double waitWeight, double passengerWeight)
    : floorWeight_(floorWeight), waitWeight_(waitWeight), passengerWeight_(passengerWeight)
{
    if (floorWeight_ + waitWeight_ + passengerWeight_ <= 0.0)
    {
        throw std::invalid_argument("Sum of strategy weights must be positive");
    }
}

double NormalizedWeightedSumPriorityStrategy::calculate(const PriorityInput& input) const
{
    const double weightSum = floorWeight_ + waitWeight_ + passengerWeight_;
    const double weighted = floorWeight_ * normFloor(input)
                          + waitWeight_ * normWait(input)
                          + passengerWeight_ * normPassengers(input);
    return weighted / weightSum;
}

CallPriorityEvaluator::CallPriorityEvaluator(std::unique_ptr<IPriorityStrategy> strategy)
    : strategy_(std::move(strategy))
{
    if (!strategy_)
    {
        throw std::invalid_argument("Strategy must not be null");
    }
}

void CallPriorityEvaluator::setStrategy(std::unique_ptr<IPriorityStrategy> newStrategy)
{
    if (!newStrategy)
    {
        throw std::invalid_argument("New strategy must not be null");
    }
    strategy_ = std::move(newStrategy);
}

std::string CallPriorityEvaluator::currentStrategyName() const
{
    return strategy_->name();
}

double CallPriorityEvaluator::evaluate(const PriorityInput& input) const
{
    return strategy_->calculate(input);
}
