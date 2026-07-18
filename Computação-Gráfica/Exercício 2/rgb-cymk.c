#include <stdio.h>

double max(double red, double green, double blue);

int main(int argc, char **argv)
{
    int red, green, blue;
    double rCon, gCon, bCon, k, c, m, y, maior;

    printf("Digite o valor inteiro de 0 a 255 para vermelho: ");
    scanf("%i", &red);
    printf("Digite o valor inteiro de 0 a 255 para verde: ");
    scanf("%i", &green);
    printf("Digite o valor inteiro de 0 a 255 para azul: ");
    scanf("%i", &blue);

    rCon = (double)red / 255;
    gCon = (double)green / 255;
    bCon = (double)blue / 255;

    maior = max(rCon, gCon, bCon);

    k = 1 - maior;

    c = (1 - rCon - k) / (1 - k);
    m = (1 - gCon - k) / (1 - k);
    y = (1 - bCon - k) / (1 - k);

    printf("\nDados os valores RGB: R %d G %d B %d, \n", red, green, blue);

    printf("Os valores CMYK finais são: c %.2f M %.2f Y %.2f K %.2f \n", c, m, y, k);
}

double max(double red, double green, double blue)
{
    double max = red;
    if (green > max)
    {
        max = green;
    }
    if (blue > max)
    {
        max = blue;
    }
    return max;
}