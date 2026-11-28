#include "patterns/CallState.h"
#include <stdexcept>
#include <utility>

CallStateContext::CallStateContext(std::unique_ptr<ICallState> initialState)
    : state_(std::move(initialState))
{
    if (!state_)
    {
        throw std::invalid_argument("Initial state must not be null");
    }
}

CallStateContext CallStateContext::fromStatusName(const std::string& statusName)
{
    if (statusName == "Registered")
    {
        return CallStateContext(std::make_unique<RegisteredState>());
    }
    if (statusName == "Accepted")
    {
        return CallStateContext(std::make_unique<AcceptedState>());
    }
    if (statusName == "Completed")
    {
        return CallStateContext(std::make_unique<CompletedState>());
    }
    if (statusName == "Cancelled")
    {
        return CallStateContext(std::make_unique<CancelledState>());
    }
    throw std::invalid_argument("Unknown call status: " + statusName);
}

void CallStateContext::setState(std::unique_ptr<ICallState> newState)
{
    state_ = std::move(newState);
}

std::string CallStateContext::currentStatusName() const
{
    return state_->name();
}

void CallStateContext::accept()
{
    state_->accept(*this);
}

void CallStateContext::complete()
{
    state_->complete(*this);
}

void CallStateContext::cancel()
{
    state_->cancel(*this);
}

// --- RegisteredState ---
void RegisteredState::accept(CallStateContext& context)
{
    context.setState(std::make_unique<AcceptedState>());
}

void RegisteredState::complete(CallStateContext&)
{
    throw std::logic_error("Cannot complete a call that has not been accepted yet");
}

void RegisteredState::cancel(CallStateContext& context)
{
    context.setState(std::make_unique<CancelledState>());
}

// --- AcceptedState ---
void AcceptedState::accept(CallStateContext&)
{
    throw std::logic_error("Call is already accepted");
}

void AcceptedState::complete(CallStateContext& context)
{
    context.setState(std::make_unique<CompletedState>());
}

void AcceptedState::cancel(CallStateContext& context)
{
    context.setState(std::make_unique<CancelledState>());
}

// --- CompletedState ---
void CompletedState::accept(CallStateContext&)
{
    throw std::logic_error("Completed call cannot be accepted again");
}

void CompletedState::complete(CallStateContext&)
{
    throw std::logic_error("Call is already completed");
}

void CompletedState::cancel(CallStateContext&)
{
    throw std::logic_error("Completed call cannot be cancelled");
}

// --- CancelledState ---
void CancelledState::accept(CallStateContext&)
{
    throw std::logic_error("Cancelled call cannot be accepted");
}

void CancelledState::complete(CallStateContext&)
{
    throw std::logic_error("Cancelled call cannot be completed");
}

void CancelledState::cancel(CallStateContext&)
{
    throw std::logic_error("Call is already cancelled");
}
