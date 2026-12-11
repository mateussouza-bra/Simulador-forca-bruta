/*
 * Programa: Simulador de Forca Bruta
 * Disciplina: Bases de Programacao
 * Autores: Arthur Guimaraes Brandao e Mateus Alves de Souza
 *
 * Descricao: o usuario define uma senha de 3 caracteres (letras e numeros)
 * e o programa a descobre testando todas as combinacoes possiveis.
 */

#include <stdio.h>
#include <string.h>

// Constantes do programa
#define TAM_SENHA 3        // quantidade de caracteres da senha
#define TAM_ALFABETO 62    // 26 minusculas + 26 maiusculas + 10 digitos
#define MAX_HISTORICO 5    // quantidade de resultados guardados no vetor

// Mostra as opcoes do menu
void exibirMenu() {
    printf("\n===== SIMULADOR DE FORCA BRUTA =====\n");
    printf("1 - Definir senha secreta\n");
    printf("2 - Quebrar a senha\n");
    printf("3 - Ver historico de tentativas\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");
}

// Le a opcao do menu e repete a leitura ate o valor ser valido (0 a 3)
// Se a entrada de dados acabar, retorna 0 para encerrar o programa
int lerOpcao() {
    int opcao = 0;
    int lixo;
    int lidos;

    // scanf retorna 1 quando conseguiu ler um numero inteiro
    lidos = scanf("%d", &opcao);
    while (lidos != 1 || opcao < 0 || opcao > 3) {
        if (lidos == EOF) {
            return 0;
        }
        // limpa o que sobrou no teclado para nao travar o programa
        while ((lixo = getchar()) != '\n' && lixo != EOF) {
        }
        printf("Opcao invalida! Digite um numero de 0 a 3: ");
        lidos = scanf("%d", &opcao);
    }
    return opcao;
}

// Verifica se a senha tem exatamente 3 caracteres e se todos sao letras ou numeros
// Retorna 1 se for valida e 0 se for invalida
int senhaEhValida(char senha[]) {
    int i;

    if (strlen(senha) != TAM_SENHA) {
        return 0;
    }
    for (i = 0; i < TAM_SENHA; i++) {
        char c = senha[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) {
            return 0;
        }
    }
    return 1;
}

// Le a senha (vetor de caracteres) e repete ate ela ser valida
// Retorna 1 se a senha foi definida e 0 se a entrada de dados acabou
int lerSenha(char senha[]) {
    int lidos;

    printf("Digite a senha secreta (%d caracteres, so letras e numeros): ", TAM_SENHA);
    lidos = scanf("%9s", senha);

    while (lidos == 1 && !senhaEhValida(senha)) {
        printf("Senha invalida! Digite exatamente %d letras ou numeros: ", TAM_SENHA);
        lidos = scanf("%9s", senha);
    }
    if (lidos != 1) {
        return 0;
    }
    printf("Senha definida: %s\n", senha);
    return 1;
}

// Calcula quantas combinacoes existem: tamanho do alfabeto multiplicado por ele mesmo TAM_SENHA vezes
double calcularTotalCombinacoes(int tamanhoAlfabeto) {
    double total = 1;
    int i;

    for (i = 0; i < TAM_SENHA; i++) {
        total = total * tamanhoAlfabeto;
    }
    return total;
}

// Testa todas as combinacoes ate achar a senha. Retorna o numero de tentativas
int quebrarSenha(char senha[]) {
    char alfabeto[TAM_ALFABETO + 1] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    char tentativa[TAM_SENHA + 1];
    int tentativas = 0;
    int achou = 0;
    int i, j, k;

    for (i = 0; i < TAM_ALFABETO; i++) {
        for (j = 0; j < TAM_ALFABETO; j++) {
            for (k = 0; k < TAM_ALFABETO; k++) {
                // monta a combinacao atual
                tentativa[0] = alfabeto[i];
                tentativa[1] = alfabeto[j];
                tentativa[2] = alfabeto[k];
                tentativa[3] = '\0';

                tentativas++;

                // mostra o progresso a cada 10000 tentativas
                if (tentativas % 10000 == 0) {
                    printf("Tentativa %d: %s\n", tentativas, tentativa);
                }

                // compara a combinacao com a senha secreta
                if (strcmp(tentativa, senha) == 0) {
                    achou = 1;
                    break;
                }
            }
            if (achou) {
                break;
            }
        }
        if (achou) {
            break;
        }
    }
    return tentativas;
}

// Mostra o resultado e classifica quanto a busca demorou
void mostrarResultado(int tentativas, double total) {
    float percentual = (float) tentativas / total * 100;

    printf("\nACHEI! Total de tentativas: %d de %.0f combinacoes (%.2f%%)\n",
           tentativas, total, percentual);

    if (percentual < 33.0) {
        printf("Senha encontrada rapido!\n");
    } else if (percentual < 66.0) {
        printf("Senha encontrada no meio da busca.\n");
    } else {
        printf("Senha encontrada no final da busca.\n");
    }
}

// Guarda o numero de tentativas no vetor. Retorna a nova quantidade guardada
int registrarHistorico(int historico[], int quantidade, int tentativas) {
    if (quantidade < MAX_HISTORICO) {
        historico[quantidade] = tentativas;
        quantidade++;
    } else {
        printf("Historico cheio! Este resultado nao foi guardado.\n");
    }
    return quantidade;
}

// Mostra o vetor de historico e calcula soma, media, maior e menor valor
void mostrarHistorico(int historico[], int quantidade) {
    int i;
    int soma = 0;
    int maior, menor;
    float media;

    if (quantidade == 0) {
        printf("Nenhuma senha foi quebrada ainda.\n");
        return;
    }

    maior = historico[0];
    menor = historico[0];

    printf("\n--- Historico de tentativas ---\n");
    for (i = 0; i < quantidade; i++) {
        printf("Busca %d: %d tentativas\n", i + 1, historico[i]);
        soma = soma + historico[i];
        if (historico[i] > maior) {
            maior = historico[i];
        }
        if (historico[i] < menor) {
            menor = historico[i];
        }
    }
    media = (float) soma / quantidade;

    printf("Media: %.2f | Maior: %d | Menor: %d\n", media, maior, menor);
}

int main() {
    char senha[10] = "";
    int historico[MAX_HISTORICO];
    int quantidade = 0;
    int senhaDefinida = 0;
    int opcao;
    int tentativas;
    double total = calcularTotalCombinacoes(TAM_ALFABETO);

    // repete o menu ate o usuario escolher sair (opcao 0)
    do {
        exibirMenu();
        opcao = lerOpcao();

        switch (opcao) {
            case 1:
                senhaDefinida = lerSenha(senha);
                break;
            case 2:
                if (!senhaDefinida) {
                    printf("Defina a senha primeiro (opcao 1).\n");
                } else {
                    tentativas = quebrarSenha(senha);
                    mostrarResultado(tentativas, total);
                    quantidade = registrarHistorico(historico, quantidade, tentativas);
                }
                break;
            case 3:
                mostrarHistorico(historico, quantidade);
                break;
            case 0:
                printf("Encerrando o programa...\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
