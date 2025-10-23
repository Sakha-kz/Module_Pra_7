#include <iostream>
#include "PdfReport.h"
#include "ExcelReport.h"
#include "HtmlReport.h"

int main() {
    std::cout << " PDF Report \n";
    PdfReport pdf; pdf.GenerateReport();

    std::cout << "\n Excel Report \n";
    ExcelReport excel; excel.GenerateReport();

    std::cout << "\n HTML Report \n";
    HtmlReport html; html.GenerateReport();

    return 0;
}