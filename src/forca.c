#include <stdio.h>
#include "forca.h"
#include "forca_view.h"

void forca()
{

    Palavra palavra = definir_palavra();

    Palavra palavra_ocultada = criar_palavra_ocultada(palavra.tamanho);

    int acertou_palavra = 0;
    int tentativas = 0;
    int foi_enforcado = 0;

    char chutes[MAX_TENTATIVAS + 1];

    mostrar_nome_jogo();

    do
    {
        mostrar_forca(tentativas);

        mostrar_chutes(tentativas, chutes);

        mostrar_palavra(palavra_ocultada.texto);

        const char letra_digitada = perguntar_letra();

        const int acertou_letra = verificar_se_acertou_letra(palavra, letra_digitada);

        mostrar_feedback_letra(acertou_letra, letra_digitada);

        if (acertou_letra)
        {
            revelar_letra_na_palavra(palavra, letra_digitada, palavra_ocultada.texto);
        }
        else
        {
            chutes[tentativas++] = letra_digitada;
        }

        acertou_palavra = verificar_se_acertou_palavra(palavra_ocultada);

        foi_enforcado = tentativas > MAX_TENTATIVAS;

    } while (!acertou_palavra && !foi_enforcado);

    mostrar_fim_de_jogo(acertou_palavra);
}

Palavra definir_palavra()
{
    Palavra palavra;
    size_t tamanho_max = sizeof(palavra.texto);
    palavra.tamanho = snprintf(palavra.texto, tamanho_max, "melancia");
    return palavra;
}

Palavra criar_palavra_ocultada(int tamanho_da_palavra)
{
    Palavra palavra_ocultada;

    for (int i = 0; i < tamanho_da_palavra; i++)
    {
        palavra_ocultada.texto[2 * i] = ' ';
        palavra_ocultada.texto[2 * i + 1] = '_';
    }

    palavra_ocultada.tamanho = tamanho_da_palavra * 2;

    palavra_ocultada.texto[palavra_ocultada.tamanho] = '\0';

    return palavra_ocultada;
}

int verificar_se_acertou_letra(Palavra palavra, char letra_digitada)
{

    for (int i = 0; i < palavra.tamanho; i++)
    {
        if (palavra.texto[i] == letra_digitada)
        {
            return 1;
        }
    }

    return 0;
}

void revelar_letra_na_palavra(Palavra palavra, char letra_digitada, char* texto_palavra_ocultada)
{
    for (int i = 0; i < palavra.tamanho; i++)
    {
        if (palavra.texto[i] == letra_digitada)
        {
            const int indice_equivalente = 2 * i + 1;
            texto_palavra_ocultada[indice_equivalente] = letra_digitada;
        }
    }
}

int verificar_se_acertou_palavra(Palavra palavra_ocultada)
{

    for (int i = 0; i < palavra_ocultada.tamanho; i++)
    {
        if (palavra_ocultada.texto[i] == '_')
        {
            return 0;
        }
    }

    return 1;
}
