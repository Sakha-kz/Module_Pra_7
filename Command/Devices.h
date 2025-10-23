#ifndef DEVICES_H
#define DEVICES_H

#include <iostream>
#include <string>

struct Light {
    std::string name;
    Light(const std::string& n) : name(n) {}
    void On()  { std::cout << name << ": Свет включен\n"; }
    void Off() { std::cout << name << ": Свет выключен\n"; }
};

struct Television {
    std::string name;
    Television(const std::string& n) : name(n) {}
    void On()  { std::cout << name << ": Телевизор включён\n"; }
    void Off() { std::cout << name << ": Телевизор выключен\n"; }
};

struct AirConditioner {
    std::string name;
    int temperature = 24;
    bool on = false;
    AirConditioner(const std::string& n) : name(n) {}
    void On()  { on = true; std::cout << name << ": Кондиционер включён ("<< temperature <<"°C)\n"; }
    void Off() { on = false; std::cout << name << ": Кондиционер выключен\n"; }
    void SetTemperature(int t) { temperature = t; std::cout << name << ": Установлена температура " << temperature << "°C\n"; }
};

#endif