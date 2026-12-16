#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <stb_image.h>
#include <engine/enum.hpp>

struct Image {
    unsigned char* data = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t channels = 0;
    bool custom = false;

    Image(const std::string& path, uint32_t loadType) {
        int32_t targetChannels = 0;

        switch (loadType) {
            case R:    targetChannels = 1; break;
            case RG:   targetChannels = 2; break;
            case RGB:  targetChannels = 3; break;
            case RGBA: targetChannels = 4; break;
            default:   break;
        }

        int w = 0, h = 0, c = 0;
        data = stbi_load(path.c_str(), &w, &h, &c, targetChannels);

        if (data) {
            custom = 0;
            width = (uint32_t)w;
            height = (uint32_t)h;
            channels = (targetChannels > 0) ? (uint32_t)targetChannels : (uint32_t)c;
        } else {
            custom = 1;
            width = 2;
            height = 2;
            channels = (targetChannels > 0) ? (uint32_t)targetChannels : 4;

            size_t size = width * height * channels;
            data = (unsigned char*)std::malloc(size);

            if (data) {
                const bool isMagenta[4] = { true, false, false, true };

                for (size_t i = 0; i < 4; ++i) {
                    size_t offset = i * channels;
                    uint8_t r = isMagenta[i] ? 255 : 0;
                    uint8_t g = 0;
                    uint8_t b = isMagenta[i] ? 255 : 0;

                    if (channels >= 1) data[offset + 0] = r;
                    if (channels >= 2) data[offset + 1] = g;
                    if (channels >= 3) data[offset + 2] = b;
                    if (channels == 4) data[offset + 3] = 255;
                }
            }
        }
    }

    ~Image() {
        if (data) {
            if (custom) std::free(data);
            else stbi_image_free(data);
        }
    }

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;

    Image(Image&& other) noexcept
        : data(std::exchange(other.data, nullptr)),
          width(std::exchange(other.width, 0)),
          height(std::exchange(other.height, 0)),
          channels(std::exchange(other.channels, 0)),
          custom(std::exchange(other.custom, false)) {}

    Image& operator=(Image&& other) noexcept {
        if (this != &other) {
            if (data) {
                if (custom) std::free(data);
                else stbi_image_free(data);
            }
            data = std::exchange(other.data, nullptr);
            width = std::exchange(other.width, 0);
            height = std::exchange(other.height, 0);
            channels = std::exchange(other.channels, 0);
            custom = std::exchange(other.custom, false);
        }
        return *this;
    }
};