#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agrupamento_anagramas.h"

#define MAX_TAM_PALAVRA 1024

int comparar_chars(const void *a, const void *b)
{
    const char _a = *(const char *)a;
    const char _b = *(const char *)b;
    return (_a > _b) - (_a < _b);
}

char *ordenar_chars(size_t tamanho, const char *vetor)
{

    if (vetor == NULL)
    {
        return NULL;
    }

    char *ordenado = malloc((tamanho + 1) * sizeof(char));

    if (ordenado == NULL)
    {
        return NULL;
    }

    memcpy(ordenado, vetor, tamanho);
    ordenado[tamanho] = '\0';

    qsort(ordenado, tamanho, sizeof(char), comparar_chars);

    return ordenado;
}

int comparar_palavra_anagrama(const void *a, const void *b)
{
    const PALAVRA_ASSINATURA *_a = a;
    const PALAVRA_ASSINATURA *_b = b;
    return strcmp(_a->assinatura, _b->assinatura);
}

void agrupar_anagramas(int tamanho_vetor_palavras, char **vetor_palavras)
{

    if (tamanho_vetor_palavras <= 0 || vetor_palavras == NULL)
    {
        return;
    }
    // Transforma o vetor de palavras em um vetor de PALAVRA_ASSINATURA

    PALAVRA_ASSINATURA *palavras;
    palavras = malloc(sizeof(PALAVRA_ASSINATURA) * tamanho_vetor_palavras);

    if (palavras == NULL)
    {
        return;
    }

    for (int i = 0; i < tamanho_vetor_palavras; i++)
    {
        palavras[i].palavra = vetor_palavras[i];
        size_t tamanho_palavra = strnlen(vetor_palavras[i], MAX_TAM_PALAVRA);
        palavras[i].assinatura = ordenar_chars(tamanho_palavra, vetor_palavras[i]);
    }

    // Ordena pela assinatura

    qsort(palavras, tamanho_vetor_palavras, sizeof(PALAVRA_ASSINATURA), comparar_palavra_anagrama);

    for (int i = 0; i < tamanho_vetor_palavras; i++)
    {
        printf("%s %s\n", palavras[i].assinatura, palavras[i].palavra);
    }

    // Monta grupos

    int n_grupos_diferentes = 1;
    for (int i = 1; i < tamanho_vetor_palavras; i++)
    {
        if (comparar_palavra_anagrama(&palavras[i], &palavras[i - 1]))
        {
            n_grupos_diferentes++;
        }
    }

    GRUPO *grupos = calloc((size_t)n_grupos_diferentes, sizeof(GRUPO));

    if (grupos == NULL)
    {
        for (int i = 0; i < tamanho_vetor_palavras; i++)
        {

            free(palavras[i].assinatura);
        }
        free(palavras);
        return;
    }

    int indice_grupo = 0;
    grupos[indice_grupo].vetor = malloc(sizeof(char *));
    grupos[indice_grupo].tamanho = 1;
    grupos[indice_grupo].vetor[0] = palavras[0].palavra;

    for (int i = 1; i < tamanho_vetor_palavras; i++)
    {
        if (comparar_palavra_anagrama(&palavras[i], &palavras[i - 1]))
        {
            if (++indice_grupo >= n_grupos_diferentes)
            {
                break;
            }
            grupos[indice_grupo].vetor = malloc(sizeof(char *));
            grupos[indice_grupo].tamanho = 1;
            grupos[indice_grupo].vetor[0] = palavras[i].palavra;
        }
        else
        {
            grupos[indice_grupo].tamanho += 1;
            char **temp = realloc(grupos[indice_grupo].vetor, grupos[indice_grupo].tamanho * sizeof(char *));
            if (temp != NULL)
            {
                grupos[indice_grupo].vetor = temp;
                grupos[indice_grupo].vetor[grupos[indice_grupo].tamanho - 1] = palavras[i].palavra;
            }
        }
    }

    // Impressão formatada
    printf("[");
    for (int i = 0; i < n_grupos_diferentes; i++)
    {
        printf("[");

        for (int j = 0; j < grupos[i].tamanho; j++)
        {
            printf("\"%s\"", grupos[i].vetor[j]); // NOSONAR
            if (j < grupos[i].tamanho - 1)
            {
                printf(", ");
            }
        }
        printf("]");
        if (i < n_grupos_diferentes - 1)
        {
            printf(", ");
        }
    }
    printf("]\n");

    // Liberação de memória

    // Libera cada string de assinatura e depois o vetor 'palavras'
    // OBS: NÃO dar free em palavras[i].palavra, pois ele apontam para literais da main
    for (int i = 0; i < tamanho_vetor_palavras; i++)
    {
        free(palavras[i].assinatura);
    }
    free(palavras);

    // Libera o vetor interno de cada GRUPO e depois o vetor 'grupos'
    // OBS: NÃO dar free em grupos[i].vetor[j], pois eles apontam para literais da main)
    for (int i = 0; i < n_grupos_diferentes; i++)
    {
        free(grupos[i].vetor);
    }
    free(grupos);
}
