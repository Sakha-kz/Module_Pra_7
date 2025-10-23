#include <iostream>
#include <memory>
#include "Devices.h"
#include "Commands.h"
#include "RemoteControl.h"

int main() {
    Light living("Гостинная");
    Television tv("Зал");
    AirConditioner ac("Спальня");


    auto lightOn  = std::make_shared<LightOnCommand>(&living);
    auto lightOff = std::make_shared<LightOffCommand>(&living);
    auto tvOn     = std::make_shared<TvOnCommand>(&tv);
    auto tvOff    = std::make_shared<TvOffCommand>(&tv);
    auto acOn     = std::make_shared<AcOnCommand>(&ac);
    auto acOff    = std::make_shared<AcOffCommand>(&ac);
    auto tempSet  = std::make_shared<AcSetTempCommand>(&ac, 20);


    auto evening = std::make_shared<MacroCommand>();
    evening->Add(lightOn);
    evening->Add(tvOn);
    evening->Add(tempSet);


    RemoteControl remote(4);
    remote.SetCommand(0, lightOn, lightOff);
    remote.SetCommand(1, tvOn, tvOff);
    remote.SetCommand(2, acOn, acOff);
    remote.SetCommand(3, evening, nullptr); 

    std::cout << " Упр. светом \n";
    remote.PressOn(0);
    remote.PressOff(0);
    remote.Undo();
    remote.Redo();

    std::cout << "\n TV \n";
    remote.PressOn(1);
    remote.PressOff(1);
    remote.Undo();

    std::cout << "\n Макро (вечерний режим) \n";
    remote.PressOn(3);
    std::cout << "Отмена макрокоманды:\n";
    remote.Undo();

    std::cout << "\n Повтор отмены \n";
    remote.Redo();

    return 0;
}