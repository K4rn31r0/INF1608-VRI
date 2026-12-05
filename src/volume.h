/* volume.h -- DONO: Pessoa A
 * Carga do volume e amostragem com interpolacao tri-linear. */
#ifndef VOLUME_H
#define VOLUME_H

typedef struct {
    int nx, ny, nz;          /* nx,ny = dimensoes da fatia; nz = numero de fatias */
    unsigned char *data;     /* nx*ny*nz valores; indice (i,j,k) = k*ny*nx + j*nx + i */
} Volume;

/* Le arquivo binario (nx*ny*nz unsigned char).
 * Retorna NULL em caso de erro (arquivo ausente, tamanho menor que o esperado). */
Volume *volume_load(const char *path, int nx, int ny, int nz);

/* Libera data e a propria struct. Aceita NULL. */
void volume_free(Volume *v);

/* Valor bruto (0..255) no voxel (i,j,k). Pre-condicao: indices validos. */
unsigned char volume_voxel(const Volume *v, int i, int j, int k);

/* Densidade interpolada (tri-linear) em [0,1].
 * (s,t,p) em [0,1]^3 correspondem a (x,y,z). Fora do dominio: faz clamp.
 * Trata alpha == 0 e a borda superior (i+1 nao pode sair do vetor). */
double volume_sample(const Volume *v, double s, double t, double p);

#endif
