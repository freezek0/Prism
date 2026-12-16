#pragma once

////#includ <engine/logger.hpp>

#include <fstream>
//#includ <string>
//#includ <vector>
#include <filesystem>

namespace core {
    bool writeFile(const std::string& text, const std::string& path, const bool rewrite = false);

    std::string loadFile(const std::string& path);

    std::vector<uint32_t> loadSPIRV(const std::string& path);
}