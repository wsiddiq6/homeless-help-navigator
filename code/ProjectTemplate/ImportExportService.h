#ifndef IMPORTEXPORTSERVICE_H
#define IMPORTEXPORTSERVICE_H

#include "MList.h"
#include <string>
#include <sstream>

class ImportExportService {
public:
    MList importZones(const std::string& csv);
    std::string exportImpactCsv(double total, int fed);
};

#endif // IMPORTEXPORTSERVICE_H
