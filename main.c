#include <stdlib.h>
#include "agrupamento_anagramas.h"

/**
 * Nível Médio: Agrupamento de Anagramas (Group Anagrams)
 * Foco: Manipulação de strings, tabelas hash (dicionários/mapas) e ordenação.
 * Problema: Dada uma lista de strings, agrupe todas as palavras que são anagramas entre si. A ordem dos grupos e das palavras dentro deles não importa.
 * Exemplo:
 * Entrada: ["eat", "tea", "tan", "ate", "nat", "bat"]
 * Saída: [["bat"], ["nat", "tan"], ["ate", "eat", "tea"]]
 * Meta de complexidade: Tente resolver em tempo O(NxKxlogK), onde N é o número de palavras e K é o tamanho máximo de uma palavra. (Bônus: dá para otimizar para O(NxK) usando contagem de frequência de caracteres como chave do hash).
 */

int main(int argc, char **argv)
{
    char *entrada[] = {"eat", "tea", "tan", "ate", "nat", "bat"};
    int n = 6;

    agrupar_anagramas(n, 3, entrada);
    
    return EXIT_SUCCESS;
}
