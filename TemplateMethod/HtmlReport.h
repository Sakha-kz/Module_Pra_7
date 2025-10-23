#ifndef HTML_REPORT_H
#define HTML_REPORT_H

#include "ReportGenerator.h"

class HtmlReport : public ReportGenerator {
protected:
    void GatherData() override { std::cout << "[HTML] Сбор данных\n"; }
    void FormatData() override { std::cout << "[HTML] Форматирование в HTML\n"; }
    void Save() override { std::cout << "[HTML] Сохранение файла report.html\n"; }
};

#endif