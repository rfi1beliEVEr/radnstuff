#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "bitmap.hpp"
#include "Image.hpp"

#include <cstdint>

/* Provided test cases */
TEST_CASE("Test size constructor", "[image]")
{
    int size = 10;
    Image im(size);

    REQUIRE(im.get_width() == size);
    REQUIRE(im.get_height() == size);
}

TEST_CASE("Test set/get pixels after size construction", "[image]")
{
    int size = 8;
    Image im(size);
    int first = 12;
    int second = 13;
    im.set_pixel(first, BLACK);
    im.set_pixel(second, RED);

    bool match = true;
    for (int i = 0; i < size * size; i++)
    {
        if (i == first)
        {
            match = (im.get_pixel(i) == BLACK);
        }
        else if (i == second)
        {
            match = (im.get_pixel(i) == RED);
        }
        else
        {
            match = (im.get_pixel(i) == GREEN);
        }
        if (!match)
        {
            break;
        }
    }
    REQUIRE(match);
}

TEST_CASE("Test copy constructor", "[image]")
{
    // initial image
    int width = 10;
    int height = 8;
    Image im(width, height);

    int first = 0;
    int last = width * height - 1;
    int middle = (width * height - 1) / 2;

    im.set_pixel(first, BLACK);
    im.set_pixel(last, RED);

    // copy image
    Image imgcopy(im);

    // change initial
    im.set_pixel(first, RED);
    im.set_pixel(middle, BLUE);
    im.set_pixel(last, WHITE);

    // test copy
    bool match = true;
    for (int i = 0; i < width * height; i++)
    {
        if (i == first)
        {
            match = (imgcopy.get_pixel(i) == BLACK);
        }
        else if (i == last)
        {
            match = (imgcopy.get_pixel(i) == RED);
        }
        else
        {
            match = (imgcopy.get_pixel(i) == GREEN);
        }
        if (!match)
        {
            break;
        }
    }
    REQUIRE(match);
}

TEST_CASE("Test operator+", "[image]")
{
    int width = 10;
    int height = 12;
    Image im(width, height);

    for (int i = 0; i < width * height; i++)
    {
        im.set_pixel(i, {0x80, 0x05, 0xAA});
    }

    RGBPIXEL val = {0x21, 0x05, 0xFF};

    Image res = im + val;

    bool match = true;
    for (int i = 0; i < width * height; i++)
    {
        match = (res.get_pixel(i) == im.get_pixel(i) + val);
        if (!match)
        {
            break;
        }
    }
    REQUIRE(match);
}

/* Your test cases here */

//1) two versions parametrized constructor
TEST_CASE ("Two versions parametrized constructor","[image]")
{
    Image im1 (10);
    Image im2 (20,30);

    REQUIRE (im1.get_height() == 10);
    REQUIRE(im1.get_width() == 10);

    REQUIRE (im2.get_height() == 30);
    REQUIRE(im2.get_width() == 20);


    //testing image_data
    for (int i = 0; i < 10 * 10; i++)
    {
        REQUIRE(im1.get_pixel(i)==GREEN);
    }
    for (int i = 0; i < 20 * 30; i++)
    {
        REQUIRE(im2.get_pixel(i)==GREEN);
    }
}

//2) test copy constructor
TEST_CASE ("copy construct test","[image]")
{
      int w = 1;
    int h = 10;
    Image im (w,h);
    im.set_pixel(1, BLACK);
    im.set_pixel(2, RED);
    im.set_pixel(3, GREEN);
    im.set_pixel(4, BLUE);
    im.set_pixel(5, BLUE);

    Image imgcopy(im);
   
    REQUIRE (imgcopy.get_pixel(1)==BLACK);
    REQUIRE (imgcopy.get_pixel(2)==RED);
    REQUIRE (imgcopy.get_pixel(3)==GREEN);
    REQUIRE (imgcopy.get_pixel(4)==BLUE);
    REQUIRE (imgcopy.get_pixel(5)==BLUE);

    REQUIRE(imgcopy.get_width()==1);
    REQUIRE(imgcopy.get_height()==10);
    
}

//3) overloaded operator in both directions
TEST_CASE ("overloaded + in both ways","[image]")
{
    int width = 5;
    int height = 6;
    Image im(width, height);

    for (int i = 0; i < width * height; i++)
    {
        im.set_pixel(i, {0x06, 0x05, 0xCC});
    }

    RGBPIXEL val = {0x21, 0x15, 0xCC};

    Image res = im + val;

    bool match = true;
    for (int i = 0; i < width * height; i++)
    {
        match = (res.get_pixel(i) == im.get_pixel(i) + val);
        if (!match)
        {
            break;
        }
    }
    REQUIRE(match);


    //test in reverse
    int width2 = 10;
    int height2 = 12;
    Image im2(width2, height2);

    for (int i = 0; i < width2 * height2; i++)
    {
        im2.set_pixel(i, {0xCC, 0xDD, 0xAA});
    }

    RGBPIXEL val2 = {0x21, 0x05, 0xFF};

    Image res2 = im2 + val2;

    bool match2 = true;
    for (int i = 0; i < width * height; i++)
    {
        match2 = (res2.get_pixel(i) == val2+ im2.get_pixel(i));
        if (!match2)
        {
            break;
        }
    }
    REQUIRE(match2);

}

TEST_CASE("Removing red nosie","[bonus]")
{
    std::string filename = "../bonus_test2.bmp";
    Image img;

    bool yes = img.load_from_file(filename);
    REQUIRE (yes);
    int total = img.get_width()*img.get_height();

    for (int i =0; i<total; i++)
    {
        RGBPIXEL p = img.get_pixel(i);
    

    //if red is much stronger than green/blue, dampen
        if (p.red >180 && p.red>1.5 *p.green && p.red >1.5 *p.blue)
         {
            p.red= static_cast<unsigned char>(p.red * 0.0005); // reduce red
            img.set_pixel(i, p);
        }
    }
    img.save_to_file("../clean.bmp");
    bool saved = img.save_to_file("../clean.bmp");

   REQUIRE(saved);

}
