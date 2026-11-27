#ifndef FORCA_H
#define FORCA_H

const int MAX_TENTATIVAS = 8;

typedef struct
{
    char texto[255];
    int tamanho;
} Palavra;

void forca();

Palavra definir_palavra();

Palavra criar_palavra_ocultada(int);

int verificar_se_acertou_letra(Palavra, char);

void revelar_letra_na_palavra(Palavra, char, char *);

int verificar_se_acertou_palavra(Palavra);

#endif