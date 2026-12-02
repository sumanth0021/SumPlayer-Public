#pragma once
#include <string>

namespace SumPlayer
{
    class ThumbnailGenerator
    {
    public:
        static bool generate(const std::string& videoPath,
                              const std::string& outputPath);
    };
}
