#include<stdio.h>
int main(){
    char SenhaSecreta = 'f';
    int tentativas = 0;
    for(char letra = 'a'; letra <='z'; letra++) {
        tentativas++;
        printf("%c", letra);
        if (letra == SenhaSecreta) {
            printf("\nACHEI! A senha é: %c\n", letra);
            break;
        }
    
    }
    printf("total de tentativas: %d\n", tentativas);
    return 0;
       
}
