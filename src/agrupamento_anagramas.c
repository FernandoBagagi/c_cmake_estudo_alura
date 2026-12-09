#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agrupamento_anagramas.h"

/**
 * Agrupamento de Anagramas (Nível Médio)
 * Problema: Dada uma lista de strings, agrupe todas as palavras que são anagramas entre si. 
 * A ordem dos grupos e das palavras dentro deles não importa.
 * Foco: Manipulação de strings, hash e ordenação.
 * Exemplo:
 * Entrada: ["eat", "tea", "tan", "ate", "nat", "bat"]
 * Saída: [["bat"], ["nat", "tan"], ["ate", "eat", "tea"]]
 */

void main_agrupar_anagramas()
{
    char *entrada[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    const int n = 6;

    agrupar_anagramas(n, entrada);
}

void agrupar_anagramas(const int tamanho_palavras, char **palavras)
{

    if (tamanho_palavras <= 0 || palavras == NULL)
    {
        printf("Vetor de palavras inválido!\n");
        return;
    }

    // Converte palavras em palavras-assinatura

    PALAVRA_ASSINATURA *palavras_assinaturas =
        converter_para_palavra_assinatura(tamanho_palavras, palavras);

    if (palavras_assinaturas == NULL)
    {
        printf("Não foi possível alocar memória para processar as palavras.\n");
        return;
    }

    // Ordena pela assinatura

    qsort(palavras_assinaturas, tamanho_palavras, sizeof(PALAVRA_ASSINATURA), comparar_palavra_assinatura);

    // Monta grupos

    const int tamanho_grupos =
        contar_grupos_diferentes(tamanho_palavras, palavras_assinaturas);

    GRUPO *grupos = calloc(tamanho_grupos, sizeof(GRUPO));

    if (grupos == NULL)
    {
        liberar_memoria_palavras_assinaturas(tamanho_palavras, palavras_assinaturas);
        printf("Não foi possível alocar memória para montar os grupos.\n");
        return;
    }

    preencher_grupos(tamanho_palavras, palavras_assinaturas, tamanho_grupos, grupos);

    // Impressão formatada

    mostrar_grupos(tamanho_grupos, grupos);

    // Liberação de memória

    liberar_memoria_palavras_assinaturas(tamanho_palavras, palavras_assinaturas);

    liberar_memoria_grupos(tamanho_grupos, grupos);
}

PALAVRA_ASSINATURA *converter_para_palavra_assinatura(
    const int tamanho_palavras,
    char **palavras)
{

    const size_t memoria_necessaria = tamanho_palavras * sizeof(PALAVRA_ASSINATURA);
    PALAVRA_ASSINATURA *vetor_palavra_assinatura = malloc(memoria_necessaria);

    if (vetor_palavra_assinatura == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < tamanho_palavras; i++)
    {
        vetor_palavra_assinatura[i].palavra = palavras[i];
        vetor_palavra_assinatura[i].assinatura = ordenar_chars(palavras[i]);
    }

    return vetor_palavra_assinatura;
}

char *ordenar_chars(const char *palavra)
{

    if (palavra == NULL)
    {
        return NULL;
    }

    const size_t tamanho_palavra = strnlen(palavra, MAX_TAM_PALAVRA);

    const size_t tamanho_vetor_ordenado = tamanho_palavra + 1;

    const size_t memoria_necessaria = tamanho_vetor_ordenado * sizeof(char);

    char *vetor_ordenado = malloc(memoria_necessaria);

    if (vetor_ordenado == NULL)
    {
        return NULL;
    }

    memcpy(vetor_ordenado, palavra, tamanho_palavra);
    vetor_ordenado[tamanho_palavra] = '\0';

    qsort(vetor_ordenado, tamanho_palavra, sizeof(char), comparar_chars);

    return vetor_ordenado;
}

int comparar_chars(const void *a, const void *b)
{
    const char _a = *(const char *)a;
    const char _b = *(const char *)b;
    // Retorna -1, 0 ou 1
    return (_a > _b) - (_a < _b);
}

int comparar_palavra_assinatura(const void *a, const void *b)
{
    const PALAVRA_ASSINATURA *_a = a;
    const PALAVRA_ASSINATURA *_b = b;
    return strcmp(_a->assinatura, _b->assinatura);
}

int contar_grupos_diferentes(
    const int tamanho_vetor_original,
    const PALAVRA_ASSINATURA *palavras)
{
    int n_grupos_diferentes = 1;
    for (int i = 1; i < tamanho_vetor_original; i++)
    {
        if (comparar_palavra_assinatura(&palavras[i], &palavras[i - 1]))
        {
            n_grupos_diferentes++;
        }
    }
    return n_grupos_diferentes;
}

void preencher_grupos(
    const int tamanho_palavras,
    PALAVRA_ASSINATURA *palavras_assinaturas,
    const int tamanho_grupos,
    GRUPO *grupos)
{
    const size_t memoria_necessaria = sizeof(char *);
    int indice_grupo = 0;
    grupos[indice_grupo].vetor = malloc(memoria_necessaria);
    grupos[indice_grupo].tamanho = 1;
    grupos[indice_grupo].vetor[0] = palavras_assinaturas[0].palavra;

    for (int i = 1; i < tamanho_palavras; i++)
    {
        if (comparar_palavra_assinatura(&palavras_assinaturas[i], &palavras_assinaturas[i - 1]))
        {
            if (++indice_grupo >= tamanho_grupos)
            {
                break;
            }
            grupos[indice_grupo].vetor = malloc(memoria_necessaria);
            grupos[indice_grupo].tamanho = 1;
            grupos[indice_grupo].vetor[0] = palavras_assinaturas[i].palavra;
        }
        else
        {
            grupos[indice_grupo].tamanho += 1;

            const size_t nova_memoria_necessaria =
                grupos[indice_grupo].tamanho * memoria_necessaria;
            char **temp = realloc(grupos[indice_grupo].vetor, nova_memoria_necessaria);
            if (temp != NULL)
            {
                grupos[indice_grupo].vetor = temp;
                grupos[indice_grupo].vetor[grupos[indice_grupo].tamanho - 1] =
                    palavras_assinaturas[i].palavra;
            }
        }
    }
}

void mostrar_grupos(const int tamanho_grupos, const GRUPO *grupos)
{
    printf("[");
    for (int i = 0; i < tamanho_grupos; i++)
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
        if (i < tamanho_grupos - 1)
        {
            printf(", ");
        }
    }
    printf("]\n");
}

void liberar_memoria_palavras_assinaturas(
    const int tamanho_palavras,
    PALAVRA_ASSINATURA *palavras_assinaturas)
{
    // Libera cada string de assinatura e depois o vetor 'palavras'
    // OBS: NÃO dar free em palavras[i].palavra, pois ele apontam para literais da main
    for (int i = 0; i < tamanho_palavras; i++)
    {
        free(palavras_assinaturas[i].assinatura);
    }
    free(palavras_assinaturas);
}

void liberar_memoria_grupos(const int tamanho_grupos, GRUPO *grupos)
{
    // Libera o vetor interno de cada GRUPO e depois o vetor 'grupos'
    // OBS: NÃO dar free em grupos[i].vetor[j], pois eles apontam para literais da main)
    for (int i = 0; i < tamanho_grupos; i++)
    {
        free(grupos[i].vetor);
    }
    free(grupos);
}
