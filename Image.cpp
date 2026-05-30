#include "Image.hpp"

#include <stdexcept>
#include <fstream>

Image::Image() : width(0), height(0), image_data(nullptr) {}

Image::Image(int size)
{
    width = size;
    height = size;  
    image_data = new RGBPIXEL[width*height];
    for (int i =0; i<width *height ; i++)
    {
        image_data[i] = GREEN;
    }
}

Image::Image(int w, int h)
{
    width = w;
    height = h;
    image_data = new RGBPIXEL[width*height];
    for (int i =0; i<width *height ; i++)
    {
        image_data[i] = GREEN;
    }
}
//deep copy
Image::Image(const Image &im)
{
    width = im.width;
    height = im.height;

    if (im.image_data != nullptr)
    {
        image_data = new RGBPIXEL[width * height];
        for (int i = 0; i < width * height; i++)
        {
            image_data[i] = im.image_data[i];
        }
    }
    else
    {
        image_data = nullptr;
    }
    
}

Image::~Image()
{
    delete [] image_data; 
}

Image &Image::operator=(Image im)
{
    std::swap(width,im.width);
    std::swap(height, im.height);
    std::swap(image_data, im.image_data);
    return *this;
    
}

int Image::get_width() const
{
    return width;
}

int Image::get_height() const
{
    return height;
}

RGBPIXEL Image::get_pixel(int index) const
{
    if (index >= width * height)
    {
        throw std::out_of_range("Pixel index out of range");
    }
    return image_data[index];
}

void Image::set_pixel(int index, const RGBPIXEL color)
{
    if (index >= width * height)
    {
        throw std::out_of_range("Pixel index out of range");
    }
    image_data[index] = color;
}

bool Image::load_from_file(std::string filename)
{
    if (filename.empty()) return false;
    //load from bitmap utility
    RGBIMAGEDATA loaded = import_bmp(filename);
    //check if failed
    
    if (loaded.data == nullptr || loaded.width ==0 || loaded.height ==0)
    {
        return false;
    }
        
    delete [] image_data;

    width = loaded.width;
    height = loaded.height;

    image_data = new RGBPIXEL [width*height];
    for (int i =0; i<width*height; i++)
    {
        image_data[i] = loaded.data[i];
    }

    delete [] loaded.data;
    return true;
}

bool Image::save_to_file(std::string filename)
{
    // BONUS
    //takes a string argument
    //specifies an output file name
    //writes current image data to the file in bitmap format
    //use export_bmp from bitmap.hpp
    //nline bool export_bmp(RGBIMAGEDATA im, std::string outfile_name)

    RGBIMAGEDATA im; 
    im.data = image_data;
    im.width = width;
    im.height = height;

    bool yes = export_bmp(im,filename);

    return yes;
}

Image operator+(const Image &im, const RGBPIXEL &val)
{
    //takes one image arg and one RBG pizel arg and adds to pixels of image
    //implemented as nonmber function
    //operators are defined for RGBPIXELS, use these
    //copy constructor to make a new image
    Image res = im;

    for (int i =0; i<res.get_width()*res.get_height(); i++)
    {
       // for (int j = 0; j<res.get_height(); j++)
        //{
            RGBPIXEL current = res.get_pixel(i);
            res.set_pixel(i, current+val);
        //}
    }
    //void Image::set_pixel(int index, const RGBPIXEL color)
    return res;
}

Image operator+(const RGBPIXEL &val, const Image &im)
{
    Image res = im;

    for (int i =0; i<res.get_width()*res.get_height(); i++)
    {
      //  for (int j = 0; j<res.get_height(); j++)
       // {
            RGBPIXEL current = res.get_pixel(i);
            res.set_pixel(i, current+val);
      //  }
    }
   
    return res;
}

// This will be useful if attempting bonus
// Image operator-(const Image &im, const RGBPIXEL &val)
// {
//     // OPTIONAL for bonus, to simply return im is wrong
//     return im;
// }

// Image operator-(const RGBPIXEL &val, const Image &im)
// {
//     // OPTIONAL for bonus, to simply return im is wrong
//     return im;
// }