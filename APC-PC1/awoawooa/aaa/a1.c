int fatorial(int x)
{
    int y;
    if( x == 1 || x==0)
    {
        printf("1 \n");
        return 1;
    }
    else
    {
        printf(" %d * ",x);
        y = x * fatorial(x - 1);
        printf("produto parcial = %d\n",y);
        return y;
    }
}
int main()
{
    int num;
    printf("Digite o numero: ");
    scanf("%d",&num);
    printf("\n\t\t%d! = %d\n\n",num,fatorial(num));
    system("pause");
    return 0;
}
