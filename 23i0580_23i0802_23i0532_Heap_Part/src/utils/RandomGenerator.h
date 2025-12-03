#ifndef RANDOM_GENERATOR_H
#define RANDOM_GENERATOR_H

// Simple Linear Congruential Generator (LCG) for random numbers
// Avoids dependency on <random>
class RandomGenerator {
private:
    unsigned long seed;
    
    // LCG parameters (same as glibc)
    static const unsigned long a = 1103515245;
    static const unsigned long c = 12345;
    static const unsigned long m = 2147483648; // 2^31
    
public:
    RandomGenerator(unsigned long s = 12345) : seed(s) {}
    
    // Generate next random number
    unsigned long next() {
        seed = (a * seed + c) % m;
        return seed;
    }
    
    // Generate random integer in range [min, max]
    int nextInt(int min, int max) {
        if (min > max) {
            int temp = min;
            min = max;
            max = temp;
        }
        unsigned long range = max - min + 1;
        return min + (next() % range);
    }
    
    // Generate random double in range [min, max]
    double nextDouble(double min, double max) {
        if (min > max) {
            double temp = min;
            min = max;
            max = temp;
        }
        double normalized = (double)next() / (double)m;
        return min + normalized * (max - min);
    }
    
    // Set seed
    void setSeed(unsigned long s) {
        seed = s;
    }
};

#endif // RANDOM_GENERATOR_H
