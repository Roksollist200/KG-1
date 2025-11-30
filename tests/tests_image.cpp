#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#define DOCTEST_CONFIG_NO_DEBUG_BREAK
#include "../include/doctest.h"
#include "../include/Image.h"
#include <filesystem> 
TEST_CASE("Constructor allocates memory correctly") {
    Image img(10, 20, 3);
    CHECK(img.width() == 10);
    CHECK(img.height() == 20);
    CHECK(img.nChannels() == 3);
}

TEST_CASE("Empty image has width=0 and isWrite returns false") {
    Image img;
    CHECK(img.width() == 0);
    CHECK(img.isWrite("test.png") == false);
}

TEST_CASE("Image(filepath) throws on invalid path") {
    CHECK_THROWS_AS(Image("nonexistent_file.png"), std::runtime_error);
}

TEST_CASE("Set/Get color works for 3-channel image") {
    Image img(2, 2, 3);
    img.setColor(0, 0, 255, 128, 64);

    int r, g, b;
    img.getColor(0, 0, r, g, b);

    CHECK(r == 255);
    CHECK(g == 128);
    CHECK(b == 64);
}

TEST_CASE("Set/Get works safely (out of bounds no crash)") {
    Image img(2, 2, 3);
    // Не должно упасть
    img.setColor(100, 100, 255, 255, 255);
    int r, g, b;
    img.getColor(100, 100, r, g, b);
    CHECK(true); // если дошло — всё ок
}

TEST_CASE("Deep copy works correctly") {
    Image a(2, 2, 3);
    a.setColor(0, 0, 255, 0, 0);

    Image b = a; // копия
    a.setColor(0, 0, 0, 255, 0);

    int r1, g1, b1;
    int r2, g2, b2;

    a.getColor(0, 0, r1, g1, b1);
    b.getColor(0, 0, r2, g2, b2);

    CHECK(r1 != r2); // должны отличаться (глубокое копирование)
}

TEST_CASE("Write and read PNG correctly") {
    Image img(4, 4, 3);
    img.setColor(0, 0, 255, 255, 255);

    
    std::filesystem::path p = "../test_output/test_image.png";
    std::filesystem::create_directories(p.parent_path()); // создаст ../test_output
    CHECK(img.isWrite(p.string()));

    Image readImg;
    CHECK(readImg.isRead(p.string()));

    CHECK(readImg.width() == 4);
    CHECK(readImg.height() == 4);
    CHECK(readImg.nChannels() == 3);
}