#include "../render.h"

#include <assert.h>
#include <math.h>
#include <stddef.h>

static Axis expected_axis;
static int invalid_coordinates;
static int saw_ray_start;
static int saw_ray_end;

double volume_sample(const Volume *vol, double s, double t, double p)
{
    (void)vol;

    double ray_coordinate;
    switch (expected_axis) {
        case AXIS_X:
            invalid_coordinates |= fabs(t - 0.5) > 1e-12 ||
                                   fabs(p - 0.5) > 1e-12;
            ray_coordinate = s;
            break;
        case AXIS_Y:
            invalid_coordinates |= fabs(s - 0.5) > 1e-12 ||
                                   fabs(p - 0.5) > 1e-12;
            ray_coordinate = t;
            break;
        case AXIS_Z:
            invalid_coordinates |= fabs(s - 0.5) > 1e-12 ||
                                   fabs(t - 0.5) > 1e-12;
            ray_coordinate = p;
            break;
        default:
            invalid_coordinates = 1;
            return 0.8;
    }

    if (ray_coordinate < 0.0 || ray_coordinate > 1.0)
        invalid_coordinates = 1;
    if (fabs(ray_coordinate) < 1e-12)
        saw_ray_start = 1;
    if (fabs(ray_coordinate - 1.0) < 1e-12)
        saw_ray_end = 1;

    return 0.8;
}

static double constant_opacity(double density, void *ctx)
{
    (void)density;
    return *(const double *)ctx;
}

static RenderParams make_params(Axis axis, const double *opacity)
{
    RenderParams params = {
        .axis = axis,
        .n_steps = 100,
        .tau = constant_opacity,
        .tau_ctx = (void *)opacity
    };
    return params;
}

static void test_invalid_arguments(void)
{
    Volume vol = { 1, 1, 1, NULL };
    const double opacity = 0.5;
    RenderParams params = make_params(AXIS_Z, &opacity);
    RenderParams missing_tau = { AXIS_Z, 100, NULL, NULL };

    assert(render_volume(NULL, &params, 1, 1) == NULL);
    assert(render_volume(&vol, NULL, 1, 1) == NULL);
    assert(render_volume(&vol, &missing_tau, 1, 1) == NULL);
    assert(render_volume(&vol, &params, 0, 1) == NULL);
    assert(render_volume(&vol, &params, 1, 0) == NULL);
}

static void test_axis_mapping(Axis axis)
{
    Volume vol = { 1, 1, 1, NULL };
    const double opacity = 0.5;
    RenderParams params = make_params(axis, &opacity);

    expected_axis = axis;
    invalid_coordinates = 0;
    saw_ray_start = 0;
    saw_ray_end = 0;

    Image *image = render_volume(&vol, &params, 1, 1);
    assert(image != NULL);
    assert(image->width == 1);
    assert(image->height == 1);
    assert(!invalid_coordinates);
    assert(saw_ray_start);
    assert(saw_ray_end);
    assert(image->pixels[0] == intensity_to_byte(1.0 - exp(-opacity)));

    image_free(image);
}

static void test_image_dimensions(void)
{
    Volume vol = { 1, 1, 1, NULL };
    const double opacity = 0.5;
    RenderParams params = make_params(AXIS_Z, &opacity);
    const unsigned char expected =
        intensity_to_byte(1.0 - exp(-opacity));

    Image *image = render_volume(&vol, &params, 3, 2);
    assert(image != NULL);
    assert(image->width == 3);
    assert(image->height == 2);
    for (int i = 0; i < image->width * image->height; i++)
        assert(image->pixels[i] == expected);

    image_free(image);
}

int main(void)
{
    test_invalid_arguments();
    test_axis_mapping(AXIS_X);
    test_axis_mapping(AXIS_Y);
    test_axis_mapping(AXIS_Z);
    test_image_dimensions();
    return 0;
}
