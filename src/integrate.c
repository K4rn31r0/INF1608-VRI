#include "integrate.h"

#include <limits.h>
#include <math.h>
#include <stddef.h>

double simpson(ScalarFn f, void *ctx, double a, double b, int n)
{
    if (f == NULL || !isfinite(a) || !isfinite(b) || n < 2) {
        return -1.0;
    }

    /* Simpson requires an even number of subintervals. */
    if ((n % 2) != 0) {
        if (n == INT_MAX) {
            return -1.0;
        }
        ++n;
    }

    if (a == b) {
        return 0.0;
    }

    const double h = (b - a) / (double)n;
    double sum = f(a, ctx) + f(b, ctx);

    if (!isfinite(sum)) {
        return -1.0;
    }

    for (int i = 1; i < n; ++i) {
        const double value = f(a + (double)i * h, ctx);

        if (!isfinite(value)) {
            return -1.0;
        }

        sum += ((i % 2) != 0 ? 4.0 : 2.0) * value;
        if (!isfinite(sum)) {
            return -1.0;
        }
    }

    const double result = h * sum / 3.0;
    return isfinite(result) ? result : -1.0;
}

double tf_linear(double d, void *ctx)
{
    const TFLinear defaults = { 0.3, 0.05 };
    const TFLinear *params = ctx != NULL ? (const TFLinear *)ctx : &defaults;

    if (!isfinite(d) || !isfinite(params->threshold) ||
        !isfinite(params->slope)) {
        return NAN;
    }

    if (d < params->threshold) {
        return 0.0;
    }

    /* The transfer function is an opacity and cannot be negative. */
    const double opacity = params->slope * (d - params->threshold);
    return opacity > 0.0 ? opacity : 0.0;
}

typedef struct {
    ScalarFn density;
    void *density_ctx;
    TransferFn tau;
    void *tau_ctx;
    int n;
} RayIntegralCtx;

static double opacity_at(double s, void *ctx)
{
    const RayIntegralCtx *ray = (const RayIntegralCtx *)ctx;
    const double density = ray->density(s, ray->density_ctx);
    const double opacity = ray->tau(density, ray->tau_ctx);

    if (!isfinite(density) || !isfinite(opacity) || opacity < 0.0) {
        return NAN;
    }

    return opacity;
}

static double emitted_intensity_at(double s, void *ctx)
{
    const RayIntegralCtx *ray = (const RayIntegralCtx *)ctx;
    const double opacity = opacity_at(s, ctx);
    const double optical_depth = simpson(opacity_at, ctx, 0.0, s, ray->n);

    if (!isfinite(opacity) || optical_depth < 0.0 ||
        !isfinite(optical_depth)) {
        return NAN;
    }

    return opacity * exp(-optical_depth);
}

double ray_integral(ScalarFn density, void *dctx,
                    TransferFn tau, void *tctx,
                    double L, int n)
{
    if (density == NULL || tau == NULL || !isfinite(L) || L < 0.0 ||
        n < 2) {
        return -1.0;
    }

    if (L == 0.0) {
        return 0.0;
    }

    RayIntegralCtx ray = {
        .density = density,
        .density_ctx = dctx,
        .tau = tau,
        .tau_ctx = tctx,
        .n = n
    };

    return simpson(emitted_intensity_at, &ray, 0.0, L, n);
}
