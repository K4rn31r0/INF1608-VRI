#include "../volume.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define TMP_PATH "test_volume_tmp.raw"
#define EPS 1e-12

static int falhas = 0;
static int total = 0;

static void check(int cond, const char *msg)
{
    total++;
    if (!cond) {
        falhas++;
        printf("  FALHOU: %s\n", msg);
    }
}

static void check_near(double obtido, double esperado, const char *msg)
{
    total++;
    if (fabs(obtido - esperado) > EPS) {
        falhas++;
        printf("  FALHOU: %s (obtido %.15f, esperado %.15f)\n", msg, obtido, esperado);
    }
}

static int write_file(const char *path, const unsigned char *buf, size_t n)
{
    FILE *fp = fopen(path, "wb");
    if (!fp) return -1;
    size_t w = fwrite(buf, 1, n, fp);
    fclose(fp);
    return (w == n) ? 0 : -1;
}

/* Monta um Volume na memoria (sem arquivo) para testar volume_sample. */
static Volume make_volume(int nx, int ny, int nz, unsigned char *data)
{
    Volume v;
    v.nx = nx; v.ny = ny; v.nz = nz; v.data = data;
    return v;
}

/* ---------------------------------------------------------------------- */

static void test_load(void)
{
    printf("[volume_load / volume_free]\n");

    /* 2x2x2 em arquivo: deve carregar exatamente os bytes escritos */
    unsigned char buf[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    check(write_file(TMP_PATH, buf, 8) == 0, "escrever arquivo temporario");

    Volume *v = volume_load(TMP_PATH, 2, 2, 2);
    check(v != NULL, "carrega arquivo 2x2x2 valido");
    if (v) {
        check(v->nx == 2 && v->ny == 2 && v->nz == 2, "dimensoes preservadas");
        int ok = 1;
        for (int n = 0; n < 8; n++) ok = ok && (v->data[n] == buf[n]);
        check(ok, "conteudo identico ao arquivo");
    }
    volume_free(v);

    /* arquivo menor que o esperado -> NULL */
    check(volume_load(TMP_PATH, 2, 2, 3) == NULL, "arquivo curto retorna NULL");

    /* arquivo inexistente -> NULL */
    check(volume_load("arquivo_que_nao_existe.raw", 2, 2, 2) == NULL,
          "arquivo ausente retorna NULL");

    /* dimensoes invalidas / path NULL -> NULL */
    check(volume_load(TMP_PATH, 0, 2, 2) == NULL, "nx = 0 retorna NULL");
    check(volume_load(TMP_PATH, 2, -1, 2) == NULL, "ny < 0 retorna NULL");
    check(volume_load(NULL, 2, 2, 2) == NULL, "path NULL retorna NULL");

    remove(TMP_PATH);

    /* volume_free aceita NULL (nao deve quebrar) */
    volume_free(NULL);
    check(1, "volume_free(NULL)");
}

static void test_voxel_index(void)
{
    printf("[volume_voxel: indice k*ny*nx + j*nx + i]\n");

    /* volume nao cubico 3x2x4, data[idx] = idx */
    unsigned char data[24];
    for (int n = 0; n < 24; n++) data[n] = (unsigned char) n;
    Volume v = make_volume(3, 2, 4, data);

    int ok = 1;
    for (int k = 0; k < 4; k++)
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < 3; i++)
                ok = ok && (volume_voxel(&v, i, j, k) == k * 2 * 3 + j * 3 + i);
    check(ok, "todos os voxels de 3x2x4");
}

static void test_sample_linear(void)
{
    printf("[volume_sample: 2x2x2 com campo linear V = 10 + 20i + 40j + 80k]\n");

    /* Campo linear: a interpolacao tri-linear e exata,
     * logo sample(s,t,p) = (10 + 20s + 40t + 80p) / 255. */
    unsigned char data[8];
    for (int k = 0; k < 2; k++)
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < 2; i++)
                data[k * 4 + j * 2 + i] = (unsigned char) (10 + 20 * i + 40 * j + 80 * k);
    Volume v = make_volume(2, 2, 2, data);

#define F(s, t, p) ((10.0 + 20.0 * (s) + 40.0 * (t) + 80.0 * (p)) / 255.0)

    /* cantos */
    for (int k = 0; k < 2; k++)
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < 2; i++) {
                char msg[64];
                snprintf(msg, sizeof msg, "canto (%d,%d,%d)", i, j, k);
                check_near(volume_sample(&v, i, j, k), F(i, j, k), msg);
            }

    /* centro */
    check_near(volume_sample(&v, 0.5, 0.5, 0.5), F(0.5, 0.5, 0.5), "centro");

    /* meio das arestas */
    check_near(volume_sample(&v, 0.5, 0.0, 0.0), F(0.5, 0.0, 0.0), "aresta x (t=0,p=0)");
    check_near(volume_sample(&v, 0.0, 0.5, 0.0), F(0.0, 0.5, 0.0), "aresta y (s=0,p=0)");
    check_near(volume_sample(&v, 0.0, 0.0, 0.5), F(0.0, 0.0, 0.5), "aresta z (s=0,t=0)");
    check_near(volume_sample(&v, 0.5, 1.0, 1.0), F(0.5, 1.0, 1.0), "aresta x (t=1,p=1)");

    /* centro das faces */
    check_near(volume_sample(&v, 0.5, 0.5, 0.0), F(0.5, 0.5, 0.0), "face p=0");
    check_near(volume_sample(&v, 0.5, 0.5, 1.0), F(0.5, 0.5, 1.0), "face p=1");
    check_near(volume_sample(&v, 1.0, 0.5, 0.5), F(1.0, 0.5, 0.5), "face s=1");

    /* ponto generico */
    check_near(volume_sample(&v, 0.25, 0.7, 0.9), F(0.25, 0.7, 0.9), "ponto (0.25,0.7,0.9)");

    /* clamp fora do dominio */
    check_near(volume_sample(&v, -0.5, 2.0, 0.5), F(0.0, 1.0, 0.5), "clamp (-0.5,2,0.5)");
    check_near(volume_sample(&v, 1.5, 1.5, 1.5), F(1.0, 1.0, 1.0), "clamp (1.5,1.5,1.5)");
    check_near(volume_sample(&v, -1.0, -1.0, -1.0), F(0.0, 0.0, 0.0), "clamp (-1,-1,-1)");

#undef F
}

static void test_sample_trilinear(void)
{
    printf("[volume_sample: 2x2x2 com unico canto aceso V(1,1,1) = 255]\n");

    /* So o canto (1,1,1) vale 255: sample(s,t,p) = s*t*p (termo nao linear). */
    unsigned char data[8] = { 0, 0, 0, 0, 0, 0, 0, 255 };
    Volume v = make_volume(2, 2, 2, data);

    check_near(volume_sample(&v, 0.5, 0.5, 0.5), 0.125, "centro = 1/8");
    check_near(volume_sample(&v, 1.0, 1.0, 1.0), 1.0, "canto aceso = 1");
    check_near(volume_sample(&v, 0.0, 1.0, 1.0), 0.0, "canto vizinho = 0");
    check_near(volume_sample(&v, 1.0, 1.0, 0.5), 0.5, "aresta (1,1,0.5) = 1/2");
    check_near(volume_sample(&v, 1.0, 0.5, 0.5), 0.25, "face (1,0.5,0.5) = 1/4");
    check_near(volume_sample(&v, 0.2, 0.4, 0.8), 0.2 * 0.4 * 0.8, "ponto (0.2,0.4,0.8)");
}

static void test_sample_borders(void)
{
    printf("[volume_sample: alpha = 0, borda superior e eixo com n = 1]\n");

    /* 3x2x4, data[idx] = idx. s = 0.5 com nx = 3 -> beta = 1, alpha = 0: voxel exato */
    unsigned char data[24];
    for (int n = 0; n < 24; n++) data[n] = (unsigned char) n;
    Volume v = make_volume(3, 2, 4, data);

    check_near(volume_sample(&v, 0.5, 0.0, 0.0), 1.0 / 255.0, "alpha = 0 em s (nx = 3)");
    check_near(volume_sample(&v, 1.0, 1.0, 1.0), 23.0 / 255.0, "borda superior (1,1,1)");
    check_near(volume_sample(&v, 0.0, 0.0, 1.0 / 3.0), 6.0 / 255.0, "alpha = 0 em p (nz = 4)");

    /* volume 1x1x1: qualquer ponto devolve o unico voxel */
    unsigned char um[1] = { 51 };
    Volume v1 = make_volume(1, 1, 1, um);
    check_near(volume_sample(&v1, 0.3, 0.7, 1.0), 51.0 / 255.0, "volume 1x1x1");
}

static void test_ct_scan(const char *path)
{
    printf("[CT scan 256x256x99: %s]\n", path);

    FILE *fp = fopen(path, "rb");
    if (!fp) {
        printf("  (arquivo nao encontrado, teste pulado)\n");
        return;
    }
    fclose(fp);

    Volume *v = volume_load(path, 256, 256, 99);
    check(v != NULL, "carrega CT scan");
    if (!v) return;

    /* amostra em cantos e no centro: deve estar em [0,1] e bater com o voxel */
    check_near(volume_sample(v, 0, 0, 0), volume_voxel(v, 0, 0, 0) / 255.0, "canto (0,0,0)");
    check_near(volume_sample(v, 1, 1, 1), volume_voxel(v, 255, 255, 98) / 255.0, "canto (1,1,1)");

    int ok = 1;
    for (int n = 0; n <= 20; n++) {
        double x = n / 20.0;
        double d = volume_sample(v, x, 1.0 - x, x * x);
        ok = ok && (d >= 0.0 && d <= 1.0);
    }
    check(ok, "amostras em [0,1]");

    volume_free(v);

    /* dimensoes maiores que o arquivo -> NULL */
    check(volume_load(path, 256, 256, 100) == NULL, "nz = 100 (arquivo curto) retorna NULL");
}

int main(int argc, char **argv)
{
    test_load();
    test_voxel_index();
    test_sample_linear();
    test_sample_trilinear();
    test_sample_borders();
    test_ct_scan(argc > 1 ? argv[1] : "bin/head-8bit.raw");

    printf("\n%d/%d verificacoes passaram.\n", total - falhas, total);
    return falhas ? EXIT_FAILURE : EXIT_SUCCESS;
}
