#pragma once
#ifndef PATH_EXPORT_H
#define PATH_EXPORT_H

#include <vector>
#include <string>
#include <fstream>
#include <utility>

void exportPathToCSV(const std::vector<std::pair<double, double>>& path, const std::string& filename) {
    std::ofstream file(filename);
    file << "Time,Price\n";
    for (const auto& [t, S] : path) {
        file << t << "," << S << "\n";
    }
}

#endif // PATH_EXPORT_H
