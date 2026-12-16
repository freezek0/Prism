#include <engine/file.hpp>

#include <fstream>
//#includ <string>
//#includ <vector>
#include <filesystem>

namespace core {
    bool writeFile(const std::string& text, const std::string& path, const bool rewrite) {
        auto mode = rewrite ? std::ios::trunc : std::ios::app;
        
        std::ofstream file(std::filesystem::path(path), std::ios::binary | mode);

        if (!file.is_open()) {
            //logger::error(1220, "Ошибка открытия файла для записи");
            return false; 
        }

        file << text;
        if (file.fail()) {
            //logger::error(1221, "Ошибка записи файла"); 
        }

        file.close();
        return true; 
    }

    std::string loadFile(const std::string& path) {
        std::ifstream file(std::filesystem::path(path), std::ios::binary | std::ios::ate);
        
        if (!file) {
            ///logger::error(1111, "Ошибка загрузки файла");
            return "";
        }

        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::string out;
        out.resize(size);

        if (!file.read(out.data(), size)) {
            return "";
        }

        file.close();
        return out;
    }

    std::vector<uint32_t> loadSPIRV(const std::string& path) {
        std::ifstream file(std::filesystem::path(path), std::ios::ate | std::ios::binary);

        if (!file.is_open()) {
            // logger::error(1111, "Ошибка загрузки бинарного шейдера: " + path);
            return {};
        }

        size_t fileSize = (size_t)file.tellg();
        
        std::vector<uint32_t> buffer((fileSize + sizeof(uint32_t) - 1) / sizeof(uint32_t));

        file.seekg(0);
        file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
        file.close();

        return buffer;
    }
}