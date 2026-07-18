/* Função multiplicação

    Recebe dois números reais e faz a multiplicação deles

    Retorna a*b
*/

double multiplicacao(double a, double b){

    return(a*b);
}


/*  Função divisão

    Recebe dois números reais, x e y, com y diferente de zero

    Retorna x/y
*/

double divisao(double x, double y){

    return(x/y);
}


/*  Função MDC

    Recebe dois números naturais x e y e calcula o MDC entre eles

    Retorna MDC(x,y)
*/

int MDC(int x, int y){

    int i, mdc;
    for(i=1;i<x&&i<y;i++){
        if(x%i==0 && y%i==0) mdc=i;
    }

    return(mdc);
}
