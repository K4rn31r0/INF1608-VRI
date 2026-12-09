/* image.h -- DONO: Pessoa C
 * Imagem em tons de cinza e escrita PGM. */
#ifndef IMAGE_H
#define IMAGE_H

typedef struct {
    int width, height;
    unsigned char max_val;
    unsigned char *pixels;   /* width*height; pixel (x,y) = pixels[y*width + x] */
} Image;

Image *image_create(int width, int height);   /* NULL em erro; zera pixels */
void   image_free(Image *img);                /* aceita NULL */

/* Converte intensidade em [0,1] para 0..255: clamp e arredondamento. */
unsigned char intensity_to_byte(double I);

/* Escreve PGM ASCII (P2), maxval 255. Retorna 0 em sucesso, -1 em erro. */
int pgm_write(const Image *img, const char *path);

#endif
