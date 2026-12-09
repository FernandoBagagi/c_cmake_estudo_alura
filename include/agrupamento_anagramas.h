#ifndef AGRUPAMENTO_ANAGRAMAS_H
#define AGRUPAMENTO_ANAGRAMAS_H

typedef struct
{
    char *palavra;
    char *assinatura;
} PALAVRA_ASSINATURA;

#define MAX_TAM_PALAVRA 1024

typedef struct
{
    char **vetor;
    int tamanho;
} GRUPO;

void main_agrupar_anagramas();

void agrupar_anagramas(const int, char **);

PALAVRA_ASSINATURA *converter_para_palavra_assinatura(const int, char **);

char *ordenar_chars(const char *);

int comparar_chars(const void *, const void *);

int comparar_palavra_assinatura(const void *, const void *);

int contar_grupos_diferentes(const int, const PALAVRA_ASSINATURA *);

void preencher_grupos(const int, PALAVRA_ASSINATURA *, const int, GRUPO *);

void mostrar_grupos(const int, const GRUPO *);

void liberar_memoria_palavras_assinaturas(const int, PALAVRA_ASSINATURA *);

void liberar_memoria_grupos(const int, GRUPO *);

#endif