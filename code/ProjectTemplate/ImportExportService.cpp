#include "ImportExportService.h"

MList ImportExportService::importZones(const std::string& csv) {
    MList out;
    std::stringstream ss(csv);
    std::string line;
    while (std::getline(ss, line)) {
        if (!line.empty()) out.add(line);
    }
    return out;
}

std::string ImportExportService::exportImpactCsv(double total, int fed) {
    return "total_donations,people_fed\n" + std::to_string(total) + "," + std::to_string(fed) + "\n";
}
