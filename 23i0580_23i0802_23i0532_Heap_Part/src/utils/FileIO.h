#ifndef FILEIO_H
#define FILEIO_H

#include <string>
#include <fstream>
#include <vector>
#include "Metrics.h"

class FileIO {
public:
    static void writeResults(const std::string& filename, const std::vector<Metrics>& allMetrics) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open output file: " + filename);
        }
        
        // Write CSV header
        file << Metrics::getCSVHeader() << std::endl;
        
        // Write all metrics
        for (const auto& metrics : allMetrics) {
            file << metrics.toCSV() << std::endl;
        }
        
        file.close();
    }
    
    static void appendResult(const std::string& filename, const Metrics& metrics, bool writeHeader = false) {
        std::ofstream file(filename, std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open output file: " + filename);
        }
        
        if (writeHeader) {
            file << Metrics::getCSVHeader() << std::endl;
        }
        
        file << metrics.toCSV() << std::endl;
        file.close();
    }
};

#endif // FILEIO_H
