#include "EntropyAnalyzer.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <numeric>

EntropyAnalyzer::EntropyMetrics EntropyAnalyzer::analyzeFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    // Read entire file
    file.seekg(0, std::ios::end);
    size_t fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> data(fileSize);
    file.read(reinterpret_cast<char*>(data.data()), fileSize);
    file.close();
    
    return analyzeData(data);
}

EntropyAnalyzer::EntropyMetrics EntropyAnalyzer::analyzeData(const std::vector<uint8_t>& data) {
    EntropyMetrics metrics{};
    metrics.totalBytes = data.size();
    
    // Create position lists for each byte value
    auto positionLists = createPositionLists(data);
    
    // Count distinct values
    for (const auto& list : positionLists) {
        if (!list.empty()) {
            metrics.listsCreated++;
            metrics.distinctValues++;
        }
    }
    
    // Calculate marker statistics
    metrics.minMarkersPerList = LIST_SIZE;
    metrics.maxMarkersPerList = 0;
    uint64_t totalMarkerSum = 0;
    
    for (const auto& list : positionLists) {
        if (list.empty()) continue;
        
        uint32_t markerCount = calculateMarkerCount(list);
        metrics.totalMarkers += markerCount;
        totalMarkerSum += markerCount;
        
        metrics.minMarkersPerList = std::min(metrics.minMarkersPerList, markerCount);
        metrics.maxMarkersPerList = std::max(metrics.maxMarkersPerList, markerCount);
    }
    
    metrics.averageMarkersPerList = metrics.distinctValues > 0 ? 
        (double)metrics.totalMarkers / metrics.distinctValues : 0.0;
    
    // Entropy calculations
    // For files smaller than LIST_SIZE, use actual file size for bounds
    uint32_t effectiveListSize = std::min((uint32_t)data.size(), LIST_SIZE);
    metrics.rawDataPercentage = (data.size() * 100.0) / LIST_SIZE;
    
    // Sparsity: what percentage of marker positions contain data
    if (metrics.distinctValues > 0) {
        uint64_t totalPositions = (uint64_t)metrics.distinctValues * effectiveListSize;
        metrics.sparsityRatio = (double)metrics.totalMarkers / totalPositions;
    }
    
    // Theoretical bounds (based on actual data range)
    metrics.theoreticalMinMarkers = metrics.distinctValues * (effectiveListSize / 2);
    metrics.theoreticalMaxMarkers = metrics.distinctValues * effectiveListSize;
    
    // Entropy ratio: how close are we to best case?
    if (metrics.theoreticalMaxMarkers > metrics.theoreticalMinMarkers) {
        metrics.markerEntropyRatio = (metrics.totalMarkers - metrics.theoreticalMinMarkers) / 
                                      (metrics.theoreticalMaxMarkers - metrics.theoreticalMinMarkers);
        metrics.markerEntropyRatio = std::max(0.0, std::min(1.0, metrics.markerEntropyRatio));
    }
    
    // Shannon entropy
    metrics.shannonEntropy = calculateShannonEntropy(data);
    metrics.normalizedEntropy = metrics.shannonEntropy / 8.0;  // Max entropy for 8-bit values
    
    // Compression estimate based on entropy
    // Higher entropy (closer to 8 bits) = less compressible
    metrics.compressionEstimate = (1.0 - metrics.markerEntropyRatio) * 0.7 + 0.3;
    
    return metrics;
}

std::vector<std::set<uint32_t>> EntropyAnalyzer::createPositionLists(const std::vector<uint8_t>& data) {
    std::vector<std::set<uint32_t>> lists(256);
    
    for (uint32_t pos = 0; pos < data.size(); ++pos) {
        uint8_t value = data[pos];
        lists[value].insert(pos);
    }
    
    return lists;
}

uint32_t EntropyAnalyzer::calculateMarkerCount(const std::set<uint32_t>& list) const {
    uint32_t markerCount = 0;
    
    if (list.empty()) return 0;
    
    auto it = list.begin();
    while (it != list.end()) {
        uint32_t pos = *it;
        auto nextIt = std::next(it);
        
        // Check for contiguous pair
        if (nextIt != list.end() && *nextIt == pos + 1) {
            // Contiguous pair: 1 marker for 2 positions
            markerCount++;
            it = std::next(nextIt);
        } else {
            // Single position: 1 marker
            markerCount++;
            ++it;
        }
    }
    
    return markerCount;
}

double EntropyAnalyzer::calculateShannonEntropy(const std::vector<uint8_t>& data) const {
    if (data.empty()) return 0.0;
    
    // Calculate frequency of each byte value
    std::vector<uint32_t> frequency(256, 0);
    for (uint8_t byte : data) {
        frequency[byte]++;
    }
    
    // Calculate Shannon entropy: H = -Σ(p_i * log2(p_i))
    double entropy = 0.0;
    double dataSize = data.size();
    
    for (uint32_t freq : frequency) {
        if (freq > 0) {
            double probability = freq / dataSize;
            entropy -= probability * std::log2(probability);
        }
    }
    
    return entropy;
}

std::string EntropyAnalyzer::formatMetrics(const EntropyMetrics& metrics) {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "\n╔════════════════════════════════════════════════════════════════╗\n";
    ss << "║                    ENTROPY ANALYSIS REPORT                      ║\n";
    ss << "╚════════════════════════════════════════════════════════════════╝\n\n";
    
    ss << "📊 DATA STATISTICS\n";
    ss << "  Total Bytes Analyzed:        " << metrics.totalBytes << "\n";
    ss << "  Distinct Byte Values:        " << metrics.distinctValues << "\n";
    ss << "  Position Lists Created:      " << metrics.listsCreated << "\n\n";
    
    ss << "🎯 MARKER ANALYSIS (List Size: 32,768)\n";
    ss << "  Total Markers Required:      " << metrics.totalMarkers << "\n";
    ss << "  Average Markers/List:        " << metrics.averageMarkersPerList << "\n";
    ss << "  Min Markers in Single List:  " << metrics.minMarkersPerList << "\n";
    ss << "  Max Markers in Single List:  " << metrics.maxMarkersPerList << "\n\n";
    
    ss << "📈 ENTROPY METRICS\n";
    ss << "  Data Density:                " << metrics.rawDataPercentage << "%\n";
    ss << "  Sparsity Ratio:              " << (metrics.sparsityRatio * 100) << "%\n";
    ss << "  Marker Entropy Ratio:        " << (metrics.markerEntropyRatio * 100) << "%\n";
    ss << "    (0% = best compression potential, 100% = worst)\n\n";
    
    ss << "🔬 THEORETICAL BOUNDS\n";
    ss << "  Best Case (Uniform):         " << (uint64_t)metrics.theoreticalMinMarkers 
       << " markers\n";
    ss << "  Worst Case (Alternating):    " << (uint64_t)metrics.theoreticalMaxMarkers 
       << " markers\n";
    ss << "  Actual vs Theoretical Gap:   " 
       << (metrics.totalMarkers - metrics.theoreticalMinMarkers) << " markers\n\n";
    
    ss << "📚 INFORMATION THEORY\n";
    ss << "  Shannon Entropy:             " << metrics.shannonEntropy << " bits\n";
    ss << "  Normalized Entropy:          " << (metrics.normalizedEntropy * 100) << "%\n";
    ss << "  Compression Estimate:        " << (metrics.compressionEstimate * 100) << "%\n";
    ss << "    (Lower = more compressible)\n\n";
    
    // Interpretation
    ss << "💡 INTERPRETATION\n";
    if (metrics.markerEntropyRatio < 0.1) {
        ss << "  ✓ Data is HIGHLY COMPRESSIBLE (low entropy)\n";
    } else if (metrics.markerEntropyRatio < 0.3) {
        ss << "  ✓ Data is MODERATELY COMPRESSIBLE\n";
    } else if (metrics.markerEntropyRatio < 0.7) {
        ss << "  ⚠ Data is WEAKLY COMPRESSIBLE (medium entropy)\n";
    } else {
        ss << "  ✗ Data is HIGHLY RANDOM (high entropy, poor compression)\n";
    }
    ss << "\n";
    
    return ss.str();
}
