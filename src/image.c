#include "image.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

Image *image_create(int width, int height) 
{
    if (width <= 0 || height <= 0) {
        fprintf(stderr, "image_create: width e height devem ser positivos");
        return NULL;
    }

    Image *img = (Image*) malloc(sizeof(Image));
    if (!img) {
        perror("image_create: malloc falhou (Image)");
        return NULL;
    }

    img->width = width;
    img->height = height;
    img->max_val = 0;
    unsigned char *pixels = (unsigned char*) calloc(
        width * height, sizeof(unsigned char)
    );
    if (!pixels) {
        perror("image_create: calloc falhou (Image.pixels)");
        free(img);
        return NULL;
    }

    img->pixels = pixels;

    return img;
}

void image_free(Image *img)
{
    if (!img) return;
    free(img->pixels);
    free(img);
}

unsigned char intensity_to_byte(double I)
{
    double clamp = fmax(0.0, fmin(1.0, I));
    return (unsigned char) round(clamp * 255.0);
}

int pgm_write(const Image *img, const char *path)
{
    FILE *fp = fopen(path, "w");
    if (!fp) {
        perror("pgm_write: fopen falhou");
        return -1;
    }

    fprintf(fp, "P2\n%d %d\n%d\n", img->width, img->height, img->max_val);
    
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fprintf(fp, "%d ", img->pixels[y * img->width + x]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
    return 0;
}
