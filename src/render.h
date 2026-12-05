/* render.h -- DONO: Pessoa C
 * Une Volume + integrate + Image. Unico modulo que conhece os tres. */
#ifndef RENDER_H
#define RENDER_H

#include "volume.h"
#include "integrate.h"
#include "image.h"

typedef enum { AXIS_X = 0, AXIS_Y = 1, AXIS_Z = 2 } Axis;

typedef struct {
    Axis       axis;      /* direcao do raio (perpendicular ao plano da imagem) */
    int        n_steps;   /* subintervalos de Simpson (par) */
    TransferFn tau;       /* funcao de transferencia */
    void      *tau_ctx;   /* parametros de tau (ex.: TFLinear *) */
} RenderParams;

/* Gera a imagem w x h. Pixel (px,py) -> (u,v) = (px/(w-1), py/(h-1)) em [0,1]
 * (se w ou h == 1, usa 0.5). Mapeamento (u,v,s) -> (s,t,p) do volume:
 *   AXIS_Z: (s,t,p) = (u, v, r)
 *   AXIS_Y: (s,t,p) = (u, r, v)
 *   AXIS_X: (s,t,p) = (r, u, v)     onde r = posicao ao longo do raio, L = 1.
 * Retorna NULL em erro. */
Image *render_volume(const Volume *vol, const RenderParams *params, int w, int h);

#endif
