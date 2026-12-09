#include "render.h"
#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(const char *progname) 
{
    printf("Uso: %s [OPTIONS] <input_file> <output_file>\n", progname);
    printf("Options:\n");
    printf("  -a, --axis <x|y|z>\tEspecifica a direcao que os raios sao disparados (default: x)\n");
    printf("  -n, --n-steps <n>\tNumero de subintervalos de Simpson (default: 2)\n");
    printf("  -t, --threshold <t>\tLimiar de tau: todas as saídas abaixo dele sao zero (default: 0.3)\n");
    printf("  -s, --slope <s>\tSlope de tau: quanto maior, mais abrupta a transicao (default: 0.05)\n");
    printf("  -W, --width <width>\tLargura da imagem de saida em pixels (default: 256)\n");
    printf("  -H, --height <height>\tAltura da imagem de saida em pixels (default: 256)\n");
    printf("  -h, --help\t\tExibe esta mensagem de ajuda\n");
}

static int parse_int(const char *s, int min, int *out)
{
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);

    if (errno != 0 || end == s || *end != '\0' || v < min || v > INT_MAX) {
        return -1; // erro de conversao
    }

    *out = (int) v;
    return 0;
}

static int parse_double(const char *s, double *out)
{
    char *end;
    errno = 0;
    double v = strtod(s, &end);

    if (errno != 0 || end == s || *end != '\0' || !isfinite(v)) {
        return -1;
    }

    *out = v;
    return 0;
}

int main(int argc, char *argv[]) 
{
    char axis = 'x';    // eixo padrao
    int n_steps = 2;    // numero padrao de subintervalos de Simpson
    double threshold = 0.3; // limiar padrao de tau
    double slope = 0.05;    // slope padrao de tau
    int width = 256;    // largura padrao da imagem de saida
    int height = 256;   // altura padrao da imagem de saida

    static const struct option long_opts[] = {
        {"axis",        required_argument,  NULL, 'a'},
        {"n-steps",     required_argument,  NULL, 'n'},
        {"threshold",   required_argument,  NULL, 't'},
        {"slope",       required_argument,  NULL, 's'},
        {"width",       required_argument,  NULL, 'W'},
        {"height",      required_argument,  NULL, 'H'},
        {"help",        no_argument,        NULL, 'h'},
        {NULL, 0, NULL, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "a:n:t:s:W:H:h", long_opts, NULL)) != -1) {
        switch (opt) {
        case 'a':
            if (strlen(optarg) == 1 && strchr("xyz", optarg[0])) {
                axis = optarg[0];
            } 
            else {
                fprintf(stderr, "main: eixo invalido: %s. Use x, y ou z\n", optarg);
                return 1;
            }
            break;
        
        case 'n':
            if (parse_int(optarg, 2, &n_steps) != 0) {
                fprintf(stderr, "main: n_steps invalido: %s (minimo 2)\n", optarg); return 1;
            }
            break;
        
        case 't':
            if (parse_double(optarg, &threshold) != 0 || threshold < 0.0 || threshold > 1.0) {
                fprintf(stderr, "main: threshold invalido: %s (esperado em [0,1])\n", optarg);
                return 1;
            }
            break;
        
        case 's':
            if (parse_double(optarg, &slope) != 0 || slope < 0.0) {
                fprintf(stderr, "main: slope invalido: %s (esperado >= 0)\n", optarg);
                return 1;
            }
            break;
        
        case 'W':
            if (parse_int(optarg, 1, &width) != 0) {
                fprintf(stderr, "main: largura invalida: %s\n", optarg); return 1;
            }
            break;
        
        case 'H':
            if (parse_int(optarg, 1, &height) != 0) {
                fprintf(stderr, "main: altura invalida: %s\n", optarg); return 1;
            }
            break;
        
        case 'h':
            usage(argv[0]);
            return 0;
        
        case '?':
            usage(argv[0]);
            return 1;
        }
    }

    int npos = argc - optind;

    if (npos < 2) {
        fprintf(
            stderr, 
            "main: %s\n",
            npos == 0 ? "arquivo de entrada nao especificado"
                      : "arquivo de saida nao especificado"
        );
        usage(argv[0]);
        return 1;
    }
    if (npos > 2) {
        fprintf(stderr, "main: argumentos demais\n");
        usage(argv[0]);
        return 1;
    }

    const char *in_path = argv[optind];
    const char *out_path = argv[optind + 1];

    Volume *ct_scan = volume_load(in_path, 256, 256, 99);
    if (!ct_scan) {
        fprintf(stderr, "main: erro ao carregar o volume\n");
        return 1;
    }

    Axis render_axis;
    switch (axis) {
        case 'x': render_axis = AXIS_X; break;
        case 'y': render_axis = AXIS_Y; break;
        default : render_axis = AXIS_Z; break;
    }

    TFLinear tf_params = { .threshold = threshold, .slope = slope };
    RenderParams params = {
        .axis = render_axis,
        .n_steps = n_steps,
        .tau = tf_linear,
        .tau_ctx = &tf_params
    };

    Image *image = render_volume(ct_scan, &params, width, height);
    if (!image) {
        fprintf(stderr, "main: erro ao renderizar o volume em imagem\n");
        volume_free(ct_scan);
        return 1;
    }

    int write_status = pgm_write(image, out_path);

    image_free(image);
    volume_free(ct_scan);

    if (write_status != 0) {
        fprintf(stderr, "main: erro ao salvar a imagem em %s\n", out_path);
        return 1;
    }

    printf("main: renderizacao concluida. Imagem salva em %s\n", out_path);
    
    return 0;
}