#include "../image.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void test_image_create(void)
{
    assert(image_create(0, 1) == NULL);
    assert(image_create(1, 0) == NULL);
    assert(image_create(-1, 2) == NULL);

    Image *img = image_create(3, 2);
    assert(img != NULL);
    assert(img->width == 3);
    assert(img->height == 2);

    for (int i = 0; i < img->width * img->height; i++)
        assert(img->pixels[i] == 0);

    img->pixels[0] = 10;
    img->pixels[3] = 20;
    assert(img->pixels[0] == 10);
    assert(img->pixels[3] == 20);

    image_free(img);
}

static void test_intensity_to_byte(void)
{
    assert(intensity_to_byte(-0.1) == 0);
    assert(intensity_to_byte(0.0) == 0);
    assert(intensity_to_byte(0.5) == 128);
    assert(intensity_to_byte(1.0) == 255);
    assert(intensity_to_byte(1.1) == 255);
}

static void test_pgm_write(void)
{
    char path[] = "/tmp/test_image_XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0);
    assert(close(fd) == 0);

    Image *img = image_create(2, 2);
    assert(img != NULL);
    img->pixels[0] = 0;
    img->pixels[1] = 128;
    img->pixels[2] = 255;
    img->pixels[3] = 42;

    assert(pgm_write(img, path) == 0);

    FILE *fp = fopen(path, "r");
    assert(fp != NULL);

    char magic[3];
    int width, height, maxval;
    assert(fscanf(fp, "%2s%d%d%d", magic, &width, &height, &maxval) == 4);
    assert(magic[0] == 'P' && magic[1] == '2' && magic[2] == '\0');
    assert(width == 2);
    assert(height == 2);
    assert(maxval == 255);

    const int expected[] = { 0, 128, 255, 42 };
    for (int i = 0; i < 4; i++) {
        int pixel;
        assert(fscanf(fp, "%d", &pixel) == 1);
        assert(pixel == expected[i]);
    }

    assert(fclose(fp) == 0);
    assert(remove(path) == 0);
    image_free(img);
}

int main(void)
{
    test_image_create();
    test_intensity_to_byte();
    test_pgm_write();
    return 0;
}