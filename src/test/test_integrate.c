#include "../integrate.h"

#include <assert.h>
#include <math.h>
#include <stddef.h>

static double square(double x, void *ctx)
{
    (void)ctx;
    return x * x;
}

static double sine(double x, void *ctx)
{
    (void)ctx;
    return sin(x);
}

static double constant_density(double x, void *ctx)
{
    (void)x;
    return *(const double *)ctx;
}

static double constant_opacity(double density, void *ctx)
{
    (void)density;
    return *(const double *)ctx;
}

int main(void)
{
    assert(fabs(simpson(square, NULL, 0.0, 1.0, 100) - 1.0 / 3.0) < 1e-12);
    const double pi = acos(-1.0);
    assert(fabs(simpson(sine, NULL, 0.0, pi, 1000) - 2.0) < 1e-10);
    assert(fabs(simpson(square, NULL, 0.0, 1.0, 3) - 1.0 / 3.0) < 1e-12);

    TFLinear transfer = { 0.3, 0.05 };
    assert(tf_linear(0.2, &transfer) == 0.0);
    assert(fabs(tf_linear(0.7, &transfer) - 0.02) < 1e-12);

    const double density = 0.8;
    const double opacity = 0.7;
    const double expected = 1.0 - exp(-opacity);
    const double actual = ray_integral(constant_density, (void *)&density,
                                       constant_opacity, (void *)&opacity,
                                       1.0, 100);
    assert(fabs(actual - expected) < 1e-7);

    return 0;
}
