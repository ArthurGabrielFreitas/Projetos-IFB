#include <stdio.h>
#include <stdlib.h>
#include <strings.h>

char *invert(char *s){
    int tam = strlen(s);
    int c, i, j;
    for(i=0, j=tam-1; i<j; i++, j--){
        c=s[i];
        s[i]=s[j];
        s[j]=c;
    }
    return s;
}


int main(void)
{
    char str[]="ABCDE";
    printf("\n%s\n", invert(str));
    getch();
}
