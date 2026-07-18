#include <stdio.h>
#include <math.h>
double raizes(double *a, double *b, double *c, double *raiz1, double *raiz2)
{
    double x=*a, y=*b, z=*c, d; //d=delta
    d=pow(y,2)-4*x*z;
    if(d>=0)
    {
        *raiz1=((-1)*y+sqrt(d))/(2*x);
        *raiz2=((-1)*y-sqrt(d))/(2*x);
    }
}
main()
{
    double a=2, b=8, c=6, raiz1, raiz2;
    raizes(&a, &b, &c, &raiz1, &raiz2);
    printf("%lf %lf", raiz1, raiz2);
}
