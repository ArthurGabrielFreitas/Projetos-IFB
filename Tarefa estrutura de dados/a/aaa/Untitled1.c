#include <stdio.h>
#include <math.h>


void calcula_hexagono(float l, float *area, float *perimetro);

int main(){
    float l, area, perimetro;
    printf("Digite a medida do lado do hexágono ");
    scanf("%f", &l);
    calcula_hexagono(l, &area, &perimetro);
    printf("Área: %.2f\nPerímetro: %.2f", area, perimetro);
}

void calcula_hexagono(float l, float *area, float *perimetro){
    *area=(3*pow(l,2)*sqrt(3))/2;
    *perimetro=6*l;

}

