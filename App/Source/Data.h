#pragma once
#include <thread>
#include <mutex>

struct FImageData
{
    std::vector<unsigned char> Image;

    FImageData(std::vector<unsigned char> data)
    {
        Image = data;
    }

    //copy
    FImageData(const FImageData& other)
    {
        std::copy(other.Image.begin(), other.Image.end(), std::back_inserter(Image));
    }

    FImageData& operator=(const FImageData& other)
    {
        std::copy(other.Image.begin(), other.Image.end(), std::back_inserter(Image));
        return *this;
    }

    //move
    FImageData(FImageData&& other) noexcept
    {
        if (Image != other.Image)
        {
            std::move(other.Image.begin(), other.Image.end(), std::back_inserter(Image));
        }
    }

    FImageData& operator=(FImageData&& other) noexcept
    {
        if (Image != other.Image)
        {
            Image.clear();
            std::move(other.Image.begin(), other.Image.end(), std::back_inserter(Image));
        }
        return *this;
    }
};

