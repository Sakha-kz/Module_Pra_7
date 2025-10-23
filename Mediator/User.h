#ifndef USER_H
#define USER_H

#include "IUser.h"
#include "IMediator.h"
#include <iostream>
#include <string>

class User : public IUser {
    std::string name;
    IMediator* mediator = nullptr;
public:
    User(const std::string& n): name(n) {}
    void JoinChannel(IMediator* m, const std::string& channel) {
        mediator = m;
        mediator->RegisterUser(channel, this);
    }
    void LeaveChannel(const std::string& channel) {
        if(mediator) mediator->UnregisterUser(channel, this);
    }
    void Send(const std::string& channel, const std::string& message) {
        if(mediator) mediator->SendMessage(channel, message, this);
    }
    void SendPrivate(const std::string& channel, const std::string& message, IUser* receiver) {
        if(mediator) mediator->SendPrivate(channel, message, this, receiver);
    }

    void Receive(const std::string& channel, const std::string& message) override {
        std::cout << "[" << channel << "] " << name << " получил: " << message << "\n";
    }

    const std::string& GetName() const override { return name; }
};

#endif