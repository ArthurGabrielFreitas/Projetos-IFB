//Função que recebe um número na base binária e o retorna na base decimal

int binario_para_decimal(int num)
{
    int decimal=0, i=0;
    while(num>0)
    {
        decimal+=(num%2)*pow(2,i);
        num=num/10;
        i++;
    }
    return decimal;
}
