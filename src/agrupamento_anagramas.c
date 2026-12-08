#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agrupamento_anagramas.h"

int comparar_chars(const void *a, const void *b)
{
    return (*(const char *)a - *(const char *)b);
}

char *ordenar_chars(int tamanho, const char *vetor)
{

    char *ordenado = (char *)malloc((tamanho + 1) * sizeof(char));

    if (ordenado == NULL)
    {
        return NULL;
    }

    strcpy(ordenado, vetor);

    qsort(ordenado, tamanho, sizeof(char), comparar_chars);

    return ordenado;
}

int calcular_hash(int tamanho, const char *vetor) {

    int hash = 0;

    for (int i = 0; i < tamanho; i++) {
        hash += (vetor[i] << i);
    }

    return hash;

}

int comparar_palavra_anagrama(const void *a, const void *b)
{
    return (((const palavra_anagrama *)a)->hash_anagrama - ((const palavra_anagrama *)b)->hash_anagrama);
}

palavra_anagrama *ordenar_palavra_anagrama(int tamanho, const palavra_anagrama *vetor)
{
    palavra_anagrama *ordenado = (palavra_anagrama *)malloc(tamanho * sizeof(palavra_anagrama));

    if (ordenado == NULL)
    {
        return NULL;
    }

    for(int i =0; i < tamanho; i++) {
        ordenado[i] = vetor[i];
    }

    qsort(ordenado, tamanho, sizeof(palavra_anagrama), comparar_palavra_anagrama);

    return ordenado;
}

char ***agrupar_anagramas(int tamanho_vetor_palavras, int tamanho_palavra, char **vetor_palavras)
{

    // transformar_palavra_em_palavra_anagrama
    
    palavra_anagrama *palavras;

    palavras = malloc(sizeof(palavra_anagrama) * tamanho_vetor_palavras);

    for (int i = 0; i < tamanho_vetor_palavras; i++)
    {
        palavra_anagrama aux;
        
        aux.palavra = vetor_palavras[i];
        const char * palavra_ordenada = ordenar_chars(tamanho_palavra, aux.palavra);
        aux.hash_anagrama = calcular_hash(tamanho_palavra, palavra_ordenada);
        
        palavras[i] = aux;

    }

    // ordernar_por_hash
    palavras = ordenar_palavra_anagrama(tamanho_vetor_palavras, palavras);

    for (int i = 0; i < tamanho_vetor_palavras; i++){
        printf("%d %s\n", palavras[i].hash_anagrama, palavras[i].palavra);
    }

    // montar_array_agrupado

    int num = palavras[0].hash_anagrama;
    int nums_diferentes = 1;
    for (int i = 1; i < tamanho_vetor_palavras; i++)
    {
        if(palavras[i].hash_anagrama != num) {
            num = palavras[i].hash_anagrama;
            nums_diferentes++;
        }
    }

    char *** grupos = (char ***) malloc(sizeof(char **) * nums_diferentes);

    num = palavras[0].hash_anagrama;
    int grupo = 0;
    int tamanho_grupo = 1;
    grupos[grupo] = (char **) malloc(sizeof(char *));
    grupos[grupo][tamanho_grupo - 1] = palavras[0].palavra; 
    for (int i = 1; i < tamanho_vetor_palavras; i++)
    {
        if(palavras[i].hash_anagrama == num) {
            tamanho_grupo++;
            char ** temp = realloc(grupos[grupo], tamanho_grupo * sizeof(char *));
            grupos[grupo] = temp;
            grupos[grupo][tamanho_grupo - 1] = palavras[i].palavra;
        } else {
            grupos[++grupo] = (char **) malloc(sizeof(char *));
            tamanho_grupo = 1;
            grupos[grupo][tamanho_grupo - 1] = palavras[i].palavra;
        }
    }

    printf("[ ");
    // Não sei como faria para apresentar isso
    printf(" ]");

    return grupos;

}
