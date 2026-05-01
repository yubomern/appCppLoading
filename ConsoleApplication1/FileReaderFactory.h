#pragma once


#include "FileReader.h"
#include "TextFileReader.h"
#include <memory>
#include <string>

class FileReaderFactory {
public:
    static std::unique_ptr<IFileReader> createReader(const std::string& fileType) {
        if (fileType == "text" || fileType == "txt") {
            return std::make_unique<TextFileReader>();
        }
        // Add more readers here (CSV, JSON, etc.)
        throw std::invalid_argument("Unsupported file type: " + fileType);
    }
};

