#ifndef COMMANDS_H
#define COMMANDS_H

#include "ICommand.h"
#include "Devices.h"
#include <vector>
#include <memory>


class LightOnCommand : public ICommand {
    Light* light;
public:
    LightOnCommand(Light* l): light(l) {}
    void Execute() override { if(light) light->On(); }
    void Undo() override { if(light) light->Off(); }
};

class LightOffCommand : public ICommand {
    Light* light;
public:
    LightOffCommand(Light* l): light(l) {}
    void Execute() override { if(light) light->Off(); }
    void Undo() override { if(light) light->On(); }
};


class TvOnCommand : public ICommand {
    Television* tv;
public:
    TvOnCommand(Television* t): tv(t) {}
    void Execute() override { if(tv) tv->On(); }
    void Undo() override { if(tv) tv->Off(); }
};

class TvOffCommand : public ICommand {
    Television* tv;
public:
    TvOffCommand(Television* t): tv(t) {}
    void Execute() override { if(tv) tv->Off(); }
    void Undo() override { if(tv) tv->On(); }
};


class AcOnCommand : public ICommand {
    AirConditioner* ac;
public:
    AcOnCommand(AirConditioner* a): ac(a) {}
    void Execute() override { if(ac) ac->On(); }
    void Undo() override { if(ac) ac->Off(); }
};

class AcOffCommand : public ICommand {
    AirConditioner* ac;
public:
    AcOffCommand(AirConditioner* a): ac(a) {}
    void Execute() override { if(ac) ac->Off(); }
    void Undo() override { if(ac) ac->On(); }
};

class AcSetTempCommand : public ICommand {
    AirConditioner* ac;
    int prev;
    int temp;
public:
    AcSetTempCommand(AirConditioner* a, int t): ac(a), prev(0), temp(t) {}
    void Execute() override {
        if(!ac) return;
        prev = ac->temperature;
        ac->SetTemperature(temp);
    }
    void Undo() override {
        if(!ac) return;
        ac->SetTemperature(prev);
    }
};


class MacroCommand : public ICommand {
    std::vector<std::shared_ptr<ICommand>> commands;
public:
    MacroCommand() = default;
    void Add(const std::shared_ptr<ICommand>& cmd) { commands.push_back(cmd); }
    void Execute() override {
        for(auto& c : commands) c->Execute();
    }
    void Undo() override {
        for(auto it = commands.rbegin(); it != commands.rend(); ++it) (*it)->Undo();
    }
};

#endif