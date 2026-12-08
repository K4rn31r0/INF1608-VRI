#include "volume.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

Volume *volume_load(const char *path, int nx, int ny, int nz)
{
    if (!path) {
        fprintf(stderr, "volume_load: path NULL\n");
        return NULL;
    }
    if (nx <= 0 || ny <= 0 || nz <= 0) {
        fprintf(stderr, "volume_load: dimensoes devem ser positivas\n");
        return NULL;
    }

    size_t total = (size_t) nx * (size_t) ny * (size_t) nz;

    FILE *fp = fopen(path, "rb");
    if (!fp) {
        perror("volume_load: fopen falhou");
        return NULL;
    }

    Volume *v = (Volume *) malloc(sizeof(Volume));
    if (!v) {
        perror("volume_load: malloc falhou (Volume)");
        fclose(fp);
        return NULL;
    }

    v->data = (unsigned char *) malloc(total);
    if (!v->data) {
        perror("volume_load: malloc falhou (Volume.data)");
        free(v);
        fclose(fp);
        return NULL;
    }

    size_t lidos = fread(v->data, 1, total, fp);
    fclose(fp);

    if (lidos != total) {
        fprintf(stderr,
                "volume_load: arquivo menor que o esperado (%zu de %zu bytes)\n",
                lidos, total);
        free(v->data);
        free(v);
        return NULL;
    }

    v->nx = nx;
    v->ny = ny;
    v->nz = nz;
    return v;
}

void volume_free(Volume *v)
{
    if (!v)
        return;
    free(v->data);
    free(v);
}

unsigned char volume_voxel(const Volume *v, int i, int j, int k)
{
    size_t idx = (size_t) k * (size_t) v->ny * (size_t) v->nx
               + (size_t) j * (size_t) v->nx
               + (size_t) i;
    return v->data[idx];
}

/* Localiza a coordenada parametrica s em [0,1] num eixo com n amostras:
 *   beta = s (n-1),  i = floor(beta),  alpha = beta - i.
 * Faz clamp de s em [0,1]. Na borda superior (i >= n-1) usa i = n-1 e
 * alpha = 0, de modo que i+1 nunca e acessado fora do vetor. */
static void locate(double s, int n, int *i0, int *i1, double *alpha)
{
    if (!(s > 0.0)) s = 0.0;   /* tambem trata NaN */
    if (s > 1.0)    s = 1.0;

    double beta = s * (double) (n - 1);
    int i = (int) floor(beta);
    double a = beta - (double) i;

    if (i >= n - 1) {
        i = n - 1;
        a = 0.0;
    }

    *i0 = i;
    *i1 = (a == 0.0) ? i : i + 1;   /* alpha == 0: v = V[i] */
    *alpha = a;
}

static double lerp(double a, double b, double alpha)
{
    return (1.0 - alpha) * a + alpha * b;
}

double volume_sample(const Volume *v, double s, double t, double p)
{
    int i0, i1, j0, j1, k0, k1;
    double ai, aj, ak;

    locate(s, v->nx, &i0, &i1, &ai);
    locate(t, v->ny, &j0, &j1, &aj);
    locate(p, v->nz, &k0, &k1, &ak);

    /* 4 interpolacoes em i (alpha_i) */
    double c00 = lerp(volume_voxel(v, i0, j0, k0), volume_voxel(v, i1, j0, k0), ai);
    double c10 = lerp(volume_voxel(v, i0, j1, k0), volume_voxel(v, i1, j1, k0), ai);
    double c01 = lerp(volume_voxel(v, i0, j0, k1), volume_voxel(v, i1, j0, k1), ai);
    double c11 = lerp(volume_voxel(v, i0, j1, k1), volume_voxel(v, i1, j1, k1), ai);

    /* 2 interpolacoes em j (alpha_j) */
    double c0 = lerp(c00, c10, aj);
    double c1 = lerp(c01, c11, aj);

    /* 1 interpolacao em k (alpha_k) */
    double c = lerp(c0, c1, ak);

    return c / 255.0;
}
