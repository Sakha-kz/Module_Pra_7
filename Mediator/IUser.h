#ifndef IUSER_H
#define IUSER_H

#include <string>

class IMediator;

struct IUser {
    virtual ~IUser() = default;
    virtual void Receive(const std::string& channel, const std::string& message) = 0;
    virtual const std::string& GetName() const = 0;
};

#endif