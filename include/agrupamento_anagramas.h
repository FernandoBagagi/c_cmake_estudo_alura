#ifndef AGRUPAMENTO_ANAGRAMAS_H
#define AGRUPAMENTO_ANAGRAMAS_H

typedef struct
{
    char *palavra;
    int hash_anagrama;
} palavra_anagrama;

int comparar_chars(const void *, const void *);

char *ordenar_chars(int, const char *);

int calcular_hash(int, const char *);

int comparar_palavra_anagrama(const void *, const void *);

palavra_anagrama *ordenar_palavra_anagrama(int, const palavra_anagrama *);

char ***agrupar_anagramas(int , int , char **);

#endif