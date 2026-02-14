#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include "EntropyAnalyzer.h"

namespace fs = std::filesystem;

void printUsage(const std::string& programName) {
    std::cout << "\n🔬 EntropyMapper - Data Entropy Analysis Tool\n";
    std::cout << "Usage: " << programName << " <file_path> [file_path ...]\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << programName << " data.bin\n";
    std::cout << "  " << programName << " file1.bin file2.bin file3.bin\n\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    std::vector<std::string> files;
    
    // Collect all file arguments
    for (int i = 1; i < argc; ++i) {
        std::string filePath = argv[i];
        
        // Check if file exists
        if (!fs::exists(filePath)) {
            std::cerr << "❌ File not found: " << filePath << "\n";
            continue;
        }
        
        files.push_back(filePath);
    }
    
    if (files.empty()) {
        std::cerr << "❌ No valid files provided\n";
        return 1;
    }
    
    std::cout << "\n🚀 Starting Entropy Analysis...\n";
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    
    EntropyAnalyzer analyzer;
    
    // Analyze each file
    for (const auto& filePath : files) {
        try {
            std::cout << "\n📂 Analyzing: " << filePath << "\n";
            std::cout << "   File size: " << fs::file_size(filePath) << " bytes\n";
            
            auto metrics = analyzer.analyzeFile(filePath);
            std::cout << analyzer.formatMetrics(metrics);
            
        } catch (const std::exception& e) {
            std::cerr << "❌ Error analyzing " << filePath << ": " << e.what() << "\n";
        }
    }
    
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "✅ Analysis complete!\n\n";
    
    return 0;
}
