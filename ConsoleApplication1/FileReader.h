#pragma once


#include <string>
#include <vector>

class IFileReader {
public:
    virtual ~IFileReader() = default;
    virtual std::vector<std::string> readChunk(const std::string& filename,
        long long startPos,
        long long endPos) = 0;
};

