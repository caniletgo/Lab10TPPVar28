#pragma once
#include <memory>
#include <string>

class CallStateContext;

class ICallState
{
public:
    virtual ~ICallState() = default;
    virtual std::string name() const = 0;
    virtual void accept(CallStateContext& context) = 0;
    virtual void complete(CallStateContext& context) = 0;
    virtual void cancel(CallStateContext& context) = 0;
};

class CallStateContext
{
public:
    explicit CallStateContext(std::unique_ptr<ICallState> initialState);

    static CallStateContext fromStatusName(const std::string& statusName);

    void setState(std::unique_ptr<ICallState> newState);
    std::string currentStatusName() const;

    void accept();
    void complete();
    void cancel();

private:
    std::unique_ptr<ICallState> state_;
};

class RegisteredState : public ICallState
{
public:
    std::string name() const override { return "Registered"; }
    void accept(CallStateContext& context) override;
    void complete(CallStateContext& context) override;
    void cancel(CallStateContext& context) override;
};

class AcceptedState : public ICallState
{
public:
    std::string name() const override { return "Accepted"; }
    void accept(CallStateContext& context) override;
    void complete(CallStateContext& context) override;
    void cancel(CallStateContext& context) override;
};

class CompletedState : public ICallState
{
public:
    std::string name() const override { return "Completed"; }
    void accept(CallStateContext& context) override;
    void complete(CallStateContext& context) override;
    void cancel(CallStateContext& context) override;
};

class CancelledState : public ICallState
{
public:
    std::string name() const override { return "Cancelled"; }
    void accept(CallStateContext& context) override;
    void complete(CallStateContext& context) override;
    void cancel(CallStateContext& context) override;
};
