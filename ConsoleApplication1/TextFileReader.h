#pragma

#include "FileReader.h"
#include <fstream>
#include <iostream>

class TextFileReader : public IFileReader {
public:
    std::vector<std::string> readChunk(const std::string& filename,
        long long startPos,
        long long endPos) override {
        std::vector<std::string> lines;
        std::ifstream file(filename);

        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        // Seek to start position
        file.seekg(startPos);

        // If not at beginning, read until next newline to avoid partial lines
        if (startPos > 0) {
            std::string dummy;
            std::getline(file, dummy);
        }

        std::string line;
        long long currentPos = file.tellg();

        while (currentPos <= endPos && std::getline(file, line)) {
            lines.push_back(line);
            currentPos = file.tellg();
            if (currentPos == -1) break; // EOF
        }

        return lines;
    }
};

