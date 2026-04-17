#include "warp_field.h"
#include <cmath>


double shapeFunction(double r, double R, double sigma) {
    return (tanh(sigma * (r + R)) -
            tanh(sigma * (r - R))) /
           (2.0 * tanh(sigma * R));
}


double warpVelocity(double r, double v_s, double R, double sigma) {
    return v_s * shapeFunction(r, R, sigma);
}
