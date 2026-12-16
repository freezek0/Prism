#pragma once

#include <engine/file.hpp>

#include <iostream>
#include <string>

namespace core {
    namespace logger {

        inline void clear() {
            writeFile("", "logs.txt", true);
        }

        inline void error(const unsigned int code, const std::string text) {
            const std::string errorText = "error " + std::to_string(code) + ": " + text + "\n";
            std::cerr << errorText << std::endl;
            writeFile(errorText, "logs.txt");
        }
        inline void warning(const unsigned int code, const std::string text) {
            const std::string warningText = "warning " + std::to_string(code) + ": " + text + "\n";
            std::cerr << warningText << std::endl;
            writeFile(warningText, "logs.txt");
        }
        inline void log(const std::string text) {
            const std::string logText = "log: " + text + "\n";
            std::cerr << logText << std::endl;
            writeFile(logText, "logs.txt");
        }
    }
}