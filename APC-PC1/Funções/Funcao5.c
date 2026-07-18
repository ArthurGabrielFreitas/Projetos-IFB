#include <stdio.h>

int tempo_convertido(int *seg, int *min, int *h)
{
    *h=*seg/360;
    *min=(*seg%360)/60;
    *seg=*seg%60;
}
main()
{
    int a=546848, b, c;
    tempo_convertido(&a,&b,&c);
    printf("%d horas, %d minutos, %d segundos", c, b, a);
}
