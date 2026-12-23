#include "ImageToPixels.h"

#include <stdexcept>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

std::vector<int> ImageToPixels::load(const std::string& pngPath)
{
    int width = 0;
    int height = 0;
    int sourceChannels = 0;
    stbi_uc* rgba = stbi_load(pngPath.c_str(), &width, &height, &sourceChannels, STBI_rgb_alpha);
    if (rgba == nullptr)
        throw std::runtime_error("Could not decode PNG '" + pngPath + "': " + stbi_failure_reason());

    std::vector<int> pixels;
    pixels.reserve(static_cast<std::size_t>(width) * static_cast<std::size_t>(height));
    for (int i = 0; i < width * height; ++i)
        pixels.push_back(rgba[4 * i + 3] == 0 ? 0 : 1);
    stbi_image_free(rgba);
    return pixels;
}
