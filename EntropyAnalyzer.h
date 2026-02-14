#pragma once

#include <vector>
#include <set>
#include <cstdint>
#include <string>
#include <cmath>
#include <algorithm>

/**
 * EntropyAnalyzer: A tool for analyzing data entropy through sparse list representation
 * 
 * This class reads data files and creates 32768-element sorted lists to measure entropy.
 * Each list represents a byte value's positions in the file, and the number of markers
 * required to represent each list indicates data entropy.
 */
class EntropyAnalyzer {
public:
    struct EntropyMetrics {
        // Basic statistics
        uint64_t totalBytes;
        uint32_t distinctValues;
        uint32_t listsCreated;
        
        // Marker statistics
        uint64_t totalMarkers;
        double averageMarkersPerList;
        uint32_t minMarkersPerList;
        uint32_t maxMarkersPerList;
        
        // Entropy analysis
        double rawDataPercentage;           // Actual bytes read vs list size
        double sparsityRatio;               // Non-zero elements / total positions
        double markerEntropyRatio;          // Actual markers vs theoretical best case
        double theoreticalMinMarkers;       // Best case (uniform distribution)
        double theoreticalMaxMarkers;       // Worst case (alternating pattern)
        
        // Statistical entropy
        double shannonEntropy;              // Information-theoretic entropy
        double normalizedEntropy;           // Shannon entropy / max possible
        double compressionEstimate;         // Estimated compression ratio
    };

public:
    EntropyAnalyzer(uint32_t listSize = 32768) 
        : LIST_SIZE(listSize), HALF_SIZE(listSize / 2) {}
    
    /**
     * Analyze entropy of a file
     * @param filename Path to file
     * @return Entropy metrics
     */
    EntropyMetrics analyzeFile(const std::string& filename);
    
    /**
     * Analyze entropy of byte buffer
     * @param data Buffer containing file data
     * @return Entropy metrics
     */
    EntropyMetrics analyzeData(const std::vector<uint8_t>& data);
    
    /**
     * Format metrics for display
     * @param metrics Entropy metrics to format
     * @return Formatted string
     */
    static std::string formatMetrics(const EntropyMetrics& metrics);

private:
    const uint32_t LIST_SIZE;
    const uint32_t HALF_SIZE;
    
    /**
     * Create position lists for each byte value
     * @param data File data
     * @return Maps byte values to their positions
     */
    std::vector<std::set<uint32_t>> createPositionLists(const std::vector<uint8_t>& data);
    
    /**
     * Calculate markers needed with contiguous pair optimization
     * @param list Set of positions
     * @return Number of markers needed
     */
    uint32_t calculateMarkerCount(const std::set<uint32_t>& list) const;
    
    /**
     * Calculate Shannon entropy from byte frequency distribution
     * @param data File data
     * @return Shannon entropy value
     */
    double calculateShannonEntropy(const std::vector<uint8_t>& data) const;
};
