#ifndef REMOTE_CONTROL_H
#define REMOTE_CONTROL_H

#include "ICommand.h"
#include <vector>
#include <stack>
#include <memory>
#include <iostream>

class RemoteControl {
    std::vector<std::pair<std::shared_ptr<ICommand>, std::shared_ptr<ICommand>>> slots;
    std::stack<std::shared_ptr<ICommand>> history;  
    std::stack<std::shared_ptr<ICommand>> redoStack; 
public:
    RemoteControl(int slotCount = 4) {
        slots.resize(slotCount, {nullptr, nullptr});
    }

    void SetCommand(int slot, std::shared_ptr<ICommand> onCmd, std::shared_ptr<ICommand> offCmd) {
        if(slot < 0 || slot >= (int)slots.size()) {
            std::cout << "Неверный слот\n"; return;
        }
        slots[slot] = {onCmd, offCmd};
    }

    void PressOn(int slot) {
        if(slot < 0 || slot >= (int)slots.size()) { std::cout << "Неверный слот\n"; return; }
        auto cmd = slots[slot].first;
        if(!cmd) { std::cout << "ON команда не назначена в слоте " << slot << "\n"; return; }
        cmd->Execute();
        history.push(cmd);
        while(!redoStack.empty()) redoStack.pop();
    }

    void PressOff(int slot) {
        if(slot < 0 || slot >= (int)slots.size()) { std::cout << "Неверный слот\n"; return; }
        auto cmd = slots[slot].second;
        if(!cmd) { std::cout << "OFF команда не назначена в слоте " << slot << "\n"; return; }
        cmd->Execute();
        history.push(cmd);
        while(!redoStack.empty()) redoStack.pop();
    }

    void Undo() {
        if(history.empty()) { std::cout << "Нечего отменять\n"; return; }
        auto cmd = history.top(); history.pop();
        cmd->Undo();
        redoStack.push(cmd);
    }

    void Redo() {
        if(redoStack.empty()) { std::cout << "Нечего повторять\n"; return; }
        auto cmd = redoStack.top(); redoStack.pop();
        cmd->Execute();
        history.push(cmd);
    }
};

#endif