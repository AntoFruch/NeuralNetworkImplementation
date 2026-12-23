#ifndef FUZZY_SETS_IMAGE_TO_PIXELS_H
#define FUZZY_SETS_IMAGE_TO_PIXELS_H

#include <string>
#include <vector>

class ImageToPixels
{
public:
    // Returns pixels in row-major order: transparent -> 0, non-transparent -> 1.
    static std::vector<int> load(const std::string& pngPath);
};

#endif
