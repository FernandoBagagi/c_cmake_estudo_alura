#ifndef AGRUPAMENTO_ANAGRAMAS_H
#define AGRUPAMENTO_ANAGRAMAS_H

typedef struct
{
    char *palavra;
    char *assinatura;
} PALAVRA_ASSINATURA;

typedef struct{
    char ** vetor;
    int tamanho;
} GRUPO;

int comparar_chars(const void *, const void *);

char *ordenar_chars(size_t, const char *);

int comparar_palavra_anagrama(const void *, const void *);

/**
 * Nível Médio: Agrupamento de Anagramas (Group Anagrams)
 * Foco: Manipulação de strings, tabelas hash (dicionários/mapas) e ordenação.
 * Problema: Dada uma lista de strings, agrupe todas as palavras que são anagramas entre si. A ordem dos grupos e das palavras dentro deles não importa.
 * Exemplo:
 * Entrada: ["eat", "tea", "tan", "ate", "nat", "bat"]
 * Saída: [["bat"], ["nat", "tan"], ["ate", "eat", "tea"]]
 * Meta de complexidade: Tente resolver em tempo O(NxKxlogK), onde N é o número de palavras e K é o tamanho máximo de uma palavra. (Bônus: dá para otimizar para O(NxK) usando contagem de frequência de caracteres como chave do hash).
 */

void agrupar_anagramas(int , char **);

#endif