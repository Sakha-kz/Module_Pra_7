#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H

#include <iostream>
#include <string>

class ReportGenerator {
public:
    void GenerateReport() {
        GatherData();
        FormatData();
        if (CustomerWantsHeader()) AddHeader();
        Save();
        if (CustomerWantsSend()) Send();
    }

    virtual ~ReportGenerator() = default;

protected:
    virtual void GatherData() = 0;
    virtual void FormatData() = 0;


    virtual bool CustomerWantsHeader() const { return true; }
    virtual bool CustomerWantsSend() const { return false; }


    virtual void AddHeader() { std::cout << "Добавление заголовка\n"; }
    virtual void Save() { std::cout << "Сохранение отчёта (общая логика)\n"; }
    virtual void Send() { std::cout << "Отправка отчёта по e-mail\n"; }
};

#endif