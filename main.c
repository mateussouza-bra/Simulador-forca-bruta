#include<stdio.h>
#include<string.h>
int main() {
    
    //Quais tipos de carácteres irá ler 
    
	char SenhaSecreta[] = "w8W";
	int tentativas = 0;
	char alfabeto[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
	int tamanho = strlen(alfabeto);
	char tentativa[4];
	int achou = 0;
	
	//Procura dos carácteres
	

	for (int i = 0; i < tamanho; i++) {
		for (int j = 0; j < tamanho; j++) {
			for (int k = 0; k < tamanho; k++) {
				tentativa[0] = alfabeto[i];
				tentativa[1] = alfabeto[j];
				tentativa[2] = alfabeto[k];
				tentativa[3] = '\0';
				
	//Tentativa e finalização

				tentativas++;
				printf("%s ", tentativa);

				if (strcmp(tentativa,  SenhaSecreta) == 0) {
					printf("\nACHEI! A senha é: %s\n", tentativa);
					achou = 1;
					break;
				}
			}
			if (achou) break;
		}
		if (achou) break;
	}
	printf("total de tentativas: %d\n", tentativas);
	return 0;

}
