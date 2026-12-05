/* integrate.h -- DONO: Pessoa B
 * Simpson, funcao de transferencia e integral de renderizacao.
 * NAO conhece Volume nem Image: so funcoes de callback. */
#ifndef INTEGRATE_H
#define INTEGRATE_H

/* f(x, ctx): funcao escalar generica; ctx = dados do chamador (pode ser NULL). */
typedef double (*ScalarFn)(double x, void *ctx);

/* Regra de Simpson composta em [a,b] com n subintervalos.
 * Pre-condicao: n >= 2 e par (se impar, a funcao usa n+1 -- documentar!).
 * Passo h = (b-a)/n constante. */
double simpson(ScalarFn f, void *ctx, double a, double b, int n);

/* Funcao de transferencia tau(d): densidade [0,1] -> opacidade (>= 0). */
typedef double (*TransferFn)(double d, void *ctx);

/* Parametros da funcao de transferencia do enunciado:
 * tau(d) = 0 se d < threshold; slope*(d - threshold) caso contrario.
 * Padrao do enunciado: threshold = 0.3, slope = 0.05. */
typedef struct {
    double threshold;
    double slope;
} TFLinear;

double tf_linear(double d, void *ctx);   /* ctx = (TFLinear *) */

/* Integral de renderizacao volumetrica ao longo de um raio de comprimento L:
 *   I = int_0^L tau(d(s)) * exp(-int_0^s tau(d(t)) dt) ds
 * density(s, dctx): densidade em [0,1] na posicao s do raio, s em [0,L].
 * n: numero de subintervalos de Simpson (par), usado nas duas integrais.
 * Retorna I SEM clamp (o clamp em [0,1] e feito por quem chama). */
double ray_integral(ScalarFn density, void *dctx,
                    TransferFn tau, void *tctx,
                    double L, int n);

#endif
