#include "render.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const Volume *vol;
    Axis axis;
    double u, v;   /* coordenadas normalizadas do pixel (u,v) em [0,1] */
} RayCastCtx;

/* Funcao estatica de densidade que faz mapeamento de (r,u,v) -> (s,t,p).
 *  Caso AXIS_Z: raycast perpendicular ao plano xy. (s,t,p) -> (u, v, r)
 *  Caso AXIS_Y: raycast perpendicular ao plano xz. (s,t,p) -> (u, r, v)
 *  Caso AXIS_X: raycast perpendicular ao plano yz. (s,t,p) -> (r, u, v)
 * Com ela, torna-se possivel definir a partir de qual lado a "foto" sera renderizada.*/
static double ray_density(double r, void *ctx)
{
    const RayCastCtx *rc = (const RayCastCtx *) ctx;
    
    switch (rc->axis) {
        case AXIS_Z: return volume_sample(rc->vol, rc->u, rc->v, r);
        case AXIS_Y: return volume_sample(rc->vol, rc->u, r, rc->v);
        default:     return volume_sample(rc->vol, r, rc->u, rc->v);
    }
}

Image *render_volume(const Volume *vol, const RenderParams *params, int w, int h)
{
    unsigned char this_pixel;

    if (!vol || !params || !params->tau || w <= 0 || h <= 0) {
        fprintf(stderr, "render_volume: argumentos invalidos");
        return NULL;
    }
    
    Image *image = image_create(w, h);
    if (!image) {
        fprintf(stderr, "render_volume: falha ao criar imagem");
        return NULL; 
    }
    
    // objeto de contexto para raios, u e v mudam a cada pixel
    RayCastCtx rc = { .vol = vol, .axis = params->axis, 0.0, 0.0 };

    // iterar sobre os pixels
    for (int py = 0; py < h; py++) {
        rc.v = (h > 1) ? (double) py / (h - 1) : 0.5;

        for (int px = 0; px < w; px++) {
            rc.u = (w > 1) ? (double) px / (w - 1) : 0.5;

            // calcula-se a intensidade do pixel (px, py)
            double I = ray_integral(
                ray_density,    // funcao ray_density passada como callback 
                &rc,
                params->tau,
                params->tau_ctx,
                1.0,
                params->n_steps // numero de passos (Simpson) 
            );
            
            this_pixel = intensity_to_byte(I);  // "draw call" :)
            image->pixels[py * w + px] = this_pixel;
            if (this_pixel > image->max_val) {
                image->max_val = this_pixel;
            }
        }
    }

    return image;  // imagem renderizada, vetor de pixels preenchido
}
