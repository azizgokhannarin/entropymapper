# EntropyMapper 🔬

**Understanding Data Through Entropy - A Research-Grade Analysis Tool**

## Quick Start

```bash
cd entropy-mapper
mkdir build && cd build
cmake ..
make
./EntropyMapper yourfile.bin
```

## What It Does

EntropyMapper analyzes data entropy through a sophisticated sparse list representation:

1. **Creates 32,768-element position lists** for each byte value (0-255)
2. **Counts markers needed** with contiguous position optimization
3. **Measures entropy** through: data density, marker ratios, Shannon entropy
4. **Predicts compression** potential

## Example Output

```
📊 DATA STATISTICS
  Total Bytes: 410,895
  Distinct Values: 256
  
🎯 MARKER ANALYSIS  
  Total Markers: 408,978
  Average/List: 1,597.57
  
📈 ENTROPY METRICS
  Marker Entropy Ratio: 0.00% ← Highly compressible!
  Shannon Entropy: 8.00 bits
  Compression Estimate: 100.00%
```

## Key Innovations

| Metric | Meaning |
|--------|---------|
| **Marker Entropy Ratio** | 0% = best compression potential, 100% = random |
| **Data Density** | % of 32,768 positions used |
| **Sparsity Ratio** | How spread out is the data? |
| **Theoretical Bounds** | Best vs worst case scenarios |

## Use Cases

- Compression algorithm selection
- Data quality assessment
- Cryptographic randomness verification
- File characterization & benchmarking
- Research paper documentation

## Features

✓ Multi-file analysis  
✓ Information theory integration (Shannon entropy)  
✓ Theoretical compression bounds  
✓ Professional formatted output  
✓ C++17 clean code, well-documented  

---

**See [README.md](README.md) for complete documentation and theory**
