#ifndef PDF_REPORT_H
#define PDF_REPORT_H

#include "ReportGenerator.h"

class PdfReport : public ReportGenerator {
protected:
    void GatherData() override { std::cout << "[PDF] Сбор данных\n"; }
    void FormatData() override { std::cout << "[PDF] Форматирование в PDF\n"; }
    void Save() override { std::cout << "[PDF] Сохранение файла report.pdf\n"; }
    bool CustomerWantsSend() const override { return true; }
};

#endif