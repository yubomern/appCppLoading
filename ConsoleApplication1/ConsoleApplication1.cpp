// main.cpp
#include "FileProcessor.h"
#include "LoggerSingleton.h"
#include <iostream>
#include <iomanip>

void printResults(const std::vector<ProcessingResult>& results) {
    std::cout << "\n=== Processing Results ===\n";
    std::cout << std::left << std::setw(15) << "Chunk ID"
        << std::setw(15) << "Lines"
        << std::setw(15) << "Words"
        << std::setw(15) << "Characters"
        << std::setw(15) << "Time(ms)" << std::endl;
    std::cout << std::string(75, '-') << std::endl;

    size_t totalLines = 0;
    size_t totalWords = 0;
    size_t totalChars = 0;
    double totalTime = 0.0;

    for (const auto& result : results) {
        std::cout << std::left << std::setw(15) << result.chunkId
            << std::setw(15) << result.lineCount
            << std::setw(15) << result.wordCount
            << std::setw(15) << result.charCount
            << std::setw(15) << std::fixed << std::setprecision(2)
            << result.processingTime << std::endl;

        totalLines += result.lineCount;
        totalWords += result.wordCount;
        totalChars += result.charCount;
        totalTime += result.processingTime;
    }

    std::cout << std::string(75, '-') << std::endl;
    std::cout << std::left << std::setw(15) << "TOTAL"
        << std::setw(15) << totalLines
        << std::setw(15) << totalWords
        << std::setw(15) << totalChars
        << std::setw(15) << std::fixed << std::setprecision(2)
        << totalTime << std::endl;
}

int main(int argc, char* argv[]) {
    auto logger = Logger::getInstance();
    logger->info("Application started");

    try {
        // Parse command line arguments
        std::string filename = "sample.txt";
        size_t numThreads = std::thread::hardware_concurrency();
        size_t chunkSize = 1024 * 1024; // 1MB

        if (argc > 1) filename = argv[1];
        if (argc > 2) numThreads = std::stoul(argv[2]);
        if (argc > 3) chunkSize = std::stoul(argv[3]) * 1024;

        logger->info("Processing file: " + filename);
        logger->info("Using threads: " + std::to_string(numThreads));
        logger->info("Chunk size: " + std::to_string(chunkSize / 1024) + "KB");

        // Create file processor and process
        FileProcessor processor(numThreads);
        auto results = processor.processFile(filename, "text", chunkSize);

        // Print results
        printResults(results);

        logger->info("Processing completed successfully");

    }
    catch (const std::exception& e) {
        logger->error(std::string("Error: ") + e.what());
        return 1;
    }

    logger->info("Application finished");
    return 0;
}