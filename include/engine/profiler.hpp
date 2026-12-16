#pragma once
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>

struct Profiler {
    struct Timer {
        uint32_t count = 0;
        double total_time = 0.0;
    };

    const char* name;
    std::chrono::high_resolution_clock::time_point start;
    inline static std::unordered_map<std::string, Timer> timers;

    inline Profiler(const char* blockName) : name(blockName) {
        start = std::chrono::high_resolution_clock::now();
    }

    inline ~Profiler() {
        auto end = std::chrono::high_resolution_clock::now();
        double ms = std::chrono::duration<double, std::milli>(end - start).count();
        
        Timer& timer = timers[name];
        timer.total_time += ms;
        timer.count++;
    }

    static inline void print() {
        for (const auto& [key, value] : timers) {
            double avg = (value.count > 0) ? (value.total_time / value.count) : 0.0;
            std::cout << key << " | Calls: " << value.count 
                      << " | Avg: " << avg << " ms"
                      << " | Total: " << value.total_time << " ms\n";
        }
    }
};

#define CONCAT_IMPL(x, y) x##y
#define CONCAT(x, y) CONCAT_IMPL(x, y)
#define PROFILE_SCOPE(name) Profiler CONCAT(timer_, __LINE__)(name)