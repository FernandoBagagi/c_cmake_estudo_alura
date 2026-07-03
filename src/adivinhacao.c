#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include "adivinhacao.h"

void advinhacao()
{

    double pontos = 1000.0;
    int acertou = 0;

    mostrar_mensagem_boas_vindas();

    int numero_secreto = gerar_numero_secreto();

    for (int tentativa = 1; tentativa <= MAX_TENTATIVAS; tentativa++)
    {

        mostrar_tentativa(tentativa);

        int chute = ler_chute_valido();

        if (chute == numero_secreto)
        {
            acertou = 1;
            break;
        }

        mostrar_proximidade_numero_secreto(chute, numero_secreto);
        mostrar_se_chute_maior_menor_numero_secreto(chute > numero_secreto);

        pontos -= calcular_custo_tentativa(chute, numero_secreto);
    }

    mostrar_mensagem_final(acertou, numero_secreto, pontos);
}

void mostrar_mensagem_boas_vindas()
{
    printf("*********************************************\n");
    printf("* Bem-vinda(o) ao nosso jogo de adivinhação *\n");
    printf("*********************************************\n");
}

int gerar_numero_secreto()
{
    long segundos_desde_unix_epoch = time(0);
    unsigned int semente = (unsigned int)(segundos_desde_unix_epoch & 0xFFFFFFFF);

    srand(semente);

    return rand() % (MAIOR_NUMERO_SECRETO + 1);
}

void mostrar_tentativa(int tentativa)
{
    printf("Tentativa %d de %d\n", tentativa, MAX_TENTATIVAS);
}

int ler_chute_valido()
{
    int chute = -1;
    int is_chute_valido = 0;

    while (!is_chute_valido)
    {
        printf("Qual o seu chute? ");
        scanf("%d", &chute);

        if (chute < MENOR_NUMERO_SECRETO || chute > MAIOR_NUMERO_SECRETO)
        {
            printf("O número secreto está entre %d e %d.\n", MENOR_NUMERO_SECRETO, MAIOR_NUMERO_SECRETO);
            printf("Por favor, digite um valor válido.\n");
        }
        else
        {
            is_chute_valido = 1;
        }
    }

    return chute;
}

void mostrar_proximidade_numero_secreto(int chute, int numero_secreto)
{

    int diferenca = abs(chute - numero_secreto);

    if (diferenca < 2)
    {
        printf("Seu chute foi bem próximo do número secreto!\n");
    }
    else if (diferenca < 5)
    {
        printf("Seu chute foi próximo do número secreto!\n");
    }
    else if (diferenca < 10)
    {
        printf("Seu chute foi um pouco longe do número secreto!\n");
    }
    else
    {
        printf("Seu chute foi bem longe do número secreto!\n");
    }
}

void mostrar_se_chute_maior_menor_numero_secreto(int isChuteMaior)
{
    char *aux = isChuteMaior ? "maior" : "menor";
    printf("Seu chute foi %s do que o número secreto!\n", aux);
}

double calcular_custo_tentativa(int chute, int numero_secreto)
{
    return abs(chute - numero_secreto) / 2.0;
}

void mostrar_mensagem_final(int acertou, int numero_secreto, double pontos)
{
    if (acertou)
    {
        printf("Parabéns! Você acertou o número!\n");
    }
    else
    {
        printf("O número secreto era %.d.\n", numero_secreto);
    }

    printf("Você fez %.2f pontos!\n", pontos);
    printf("Obrigado por jogar!\n");
}
