#ifndef EXCEL_REPORT_H
#define EXCEL_REPORT_H

#include "ReportGenerator.h"

class ExcelReport : public ReportGenerator {
protected:
    void GatherData() override { std::cout << "[Excel] Сбор данных\n"; }
    void FormatData() override { std::cout << "[Excel] Форматирование в Excel (таблицы)\n"; }
    void Save() override { std::cout << "[Excel] Сохранение файла report.xlsx\n"; }
    bool CustomerWantsHeader() const override { return false; }
};

#endif