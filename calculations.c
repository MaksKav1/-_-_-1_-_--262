#include <math.h>
#include "config.h"
#include "calculations.h"

double calculateQ(double x)
{
    if (x < T_LOW)
    {
        return LOW_FACTOR * (x - T_LOW) + Q_LOW_OFFSET;
    }
    else if (x <= T_HIGH)
    {
        return (x - T_CENTER) * (x - T_CENTER)
            / DIVISOR + Q0;
    }
    else
    {
        return HIGH_FACTOR * sqrt(x - T_HIGH + SQRT_OFFSET)
            + Q_HIGH_OFFSET;
    }
}

int control(double x, double q, double previousQ,
            int first, double dqMax)
{
    if (!first && fabs(q - previousQ) > dqMax)
    {
        return 2;
    }
    else if (x < T_LOW || x > T_HIGH)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
