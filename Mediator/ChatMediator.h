#ifndef CHATMEDIATOR_H
#define CHATMEDIATOR_H

#include "IMediator.h"
#include "IUser.h"
#include <map>
#include <vector>
#include <algorithm>
#include <iostream>

class ChatMediator : public IMediator {
    std::map<std::string, std::vector<IUser*>> channels;
public:
    void RegisterUser(const std::string& channel, IUser* user) override {
        channels[channel].push_back(user);
        for(auto u : channels[channel]) {
            if(u != user) u->Receive(channel, user->GetName() + " присоединился(ась) к каналу " + channel);
        }
    }

    void UnregisterUser(const std::string& channel, IUser* user) override {
        auto& vec = channels[channel];
        vec.erase(std::remove(vec.begin(), vec.end(), user), vec.end());
        for(auto u : vec) u->Receive(channel, user->GetName() + " покинул(а) канал " + channel);
    }

    void SendMessage(const std::string& channel, const std::string& message, IUser* sender) override {
        auto it = channels.find(channel);
        if(it == channels.end()) { std::cout << "Канал не найден: " << channel << "\n"; return;}
        for(auto u : it->second) if(u != sender) u->Receive(channel, sender->GetName() + ": " + message);
    }

    void SendPrivate(const std::string& channel, const std::string& message, IUser* sender, IUser* receiver) override {
        auto it = channels.find(channel);
        if(it == channels.end()) { std::cout << "Канал не найден\n"; return; }
        auto& vec = it->second;
        if(std::find(vec.begin(), vec.end(), receiver) == vec.end()) {
            sender->Receive(channel, "Ошибка: получатель не в канале");
            return;
        }
        receiver->Receive(channel, "(приватно) " + sender->GetName() + ": " + message);
    }
};

#endif