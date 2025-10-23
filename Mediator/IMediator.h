#ifndef IMEDIATOR_H
#define IMEDIATOR_H

#include <string>

class IUser;

struct IMediator {
    virtual ~IMediator() = default;
    virtual void RegisterUser(const std::string& channel, IUser* user) = 0;
    virtual void UnregisterUser(const std::string& channel, IUser* user) = 0;
    virtual void SendMessage(const std::string& channel, const std::string& message, IUser* sender) = 0;
    virtual void SendPrivate(const std::string& channel, const std::string& message, IUser* sender, IUser* receiver) = 0;
};

#endif