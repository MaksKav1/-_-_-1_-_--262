#ifndef CALCULATIONS_H
#define CALCULATIONS_H

double calculateQ(double x);

int control(double x, double q, double previousQ,
            int first, double dqMax);

#endif
