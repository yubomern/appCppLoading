#pragma once


#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <future>
#include <chrono>
#include "ThreadPool.h"
#include "FileReaderFactory.h"
#define min(x,y)  x < y ? x : y
struct ProcessingResult {
    std::string chunkId;
    size_t lineCount;
    size_t wordCount;
    size_t charCount;
    double processingTime;
};

class FileProcessor {
private:
    std::unique_ptr<ThreadPool> threadPool;
    size_t numThreads;

public:
    FileProcessor(size_t threads = std::thread::hardware_concurrency())
        : numThreads(threads > 0 ? threads : 1) {
        threadPool = std::make_unique<ThreadPool>(numThreads);
    }

    std::vector<ProcessingResult> processFile(const std::string& filename,
        const std::string& fileType,
        size_t chunkSize = 1024 * 1024) { // 1MB chunks
        std::vector<ProcessingResult> results;

        // Get file size
        std::ifstream file(filename, std::ios::binary | std::ios::ate);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        long long fileSize = file.tellg();
        file.close();

        // Create reader using factory
        auto reader = FileReaderFactory::createReader(fileType);

        // Calculate chunks
        std::vector<std::future<ProcessingResult>> futures;
        size_t chunkId = 0;

        for (long long start = 0; start < fileSize; start += chunkSize) {
            long long end = min(start + chunkSize, fileSize);

            // Capture by value to avoid dangling references
            auto future = threadPool->enqueue([this, reader = std::move(reader), filename, start, end, chunkId]() mutable {
                return processChunk(std::move(reader), filename, start, end, chunkId);
                });

            futures.push_back(std::move(future));
            chunkId++;

            // Create a new reader for next chunk (since we moved the unique_ptr)
            reader = FileReaderFactory::createReader(fileType);
        }

        // Collect results
        for (auto& future : futures) {
            try {
                results.push_back(future.get());
            }
            catch (const std::exception& e) {
                std::cerr << "Error processing chunk: " << e.what() << std::endl;
            }
        }

        return results;
    }

private:
    ProcessingResult processChunk(std::unique_ptr<IFileReader> reader,
        const std::string& filename,
        long long start,
        long long end,
        size_t chunkId) {
        auto startTime = std::chrono::high_resolution_clock::now();

        auto lines = reader->readChunk(filename, start, end);

        size_t wordCount = 0;
        size_t charCount = 0;

        for (const auto& line : lines) {
            charCount += line.length();

            // Count words (simple implementation)
            bool inWord = false;
            for (char c : line) {
                if (std::isspace(c)) {
                    if (inWord) {
                        wordCount++;
                        inWord = false;
                    }
                }
                else {
                    inWord = true;
                }
            }
            if (inWord) wordCount++;
        }

        auto endTime = std::chrono::high_resolution_clock::now();
        double elapsed = std::chrono::duration<double, std::milli>(endTime - startTime).count();

        return ProcessingResult{
            "Chunk_" + std::to_string(chunkId),
            lines.size(),
            wordCount,
            charCount,
            elapsed
        };
    }
};

