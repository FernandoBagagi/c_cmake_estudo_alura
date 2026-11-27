#include <stdio.h>
#include "forca_view.h"


void mostrar_nome_jogo() {
    printf("\n");
    printf("/****************/\n");
    printf("/ Jogo de Forca */\n");
    printf("/****************/\n");
    printf("\n\n");
}

void mostrar_forca(int tentativas) {
    const char orelha_esquerda = tentativas > 0 ? '(' : ' ';
    const char boca = tentativas > 1 ? '_' : ' ';
    const char orelha_direita = tentativas > 2 ? ')' : ' ';

    const char braco_esquerdo = tentativas > 3 ? '\\' : ' ';
    const char peito = tentativas > 4 ? '|' : ' ';
    const char braco_direito = tentativas > 5 ? '/' : ' ';

    const char barriga = tentativas > 6 ? '|' : ' ';

    const char perna_esquerda = tentativas > 7 ? '/' : ' ';
    const char perna_direita = tentativas > 8 ? '\\' : ' ';
    
    printf("  _______ \n");
    printf(" |/      |\n");
    printf(" |      %c%c%c\n", orelha_esquerda, boca, orelha_direita);
    printf(" |      %c%c%c\n", braco_esquerdo, peito, braco_direito);
    printf(" |       %c\n", barriga);
    printf(" |      %c %c\n", perna_esquerda, perna_direita);
    printf(" |\n");
    printf("_|___\n");
    printf("\n\n");
}

void mostrar_chutes(int qtde_chutes, const char* chutes) {
    printf("Chutes:");
    for(int i = 0; i < qtde_chutes; i++) {
        printf(" %c", chutes[i]);
    }
    printf("\n");
}

void mostrar_palavra(char* palavra) {
    printf("%s\n\n", palavra);
}

char perguntar_letra() {
    char letra_digitada = ' ';

    int tentativas = 0;
    const int max_tentativas = 10;
    for(; tentativas < max_tentativas; tentativas++) {
        
        printf("Qual letra? ");
        scanf(" %c", &letra_digitada);

        printf("\nA letra digitada foi: %c\n", letra_digitada);

        if(letra_digitada >= 'A' && letra_digitada <= 'Z') {
            letra_digitada += 32;
        }

        if (letra_digitada < 'a' || letra_digitada > 'z') {
            printf("\nDigite uma letra minuscula [a ~ z]\n");
        } else {
            break;
        }
        

    }
    
    return letra_digitada;

}

void mostrar_feedback_letra(int acertou, char letra) {
    if (acertou) {
        printf("Você acertou: a palavra tem a letra %c\n", letra);
    } else {
        printf("Você errou: a palavra NÃO tem a letra %c\n", letra);
    }
}

void mostrar_fim_de_jogo(int venceu) {
    if (venceu) {
        mostrar_trofeu();
    } else {
        mostrar_caveira();
    }
}

void mostrar_trofeu() {
    printf("\n\n");
    printf("  ___________\n");
    printf(" '._==_==_=_.'\n");
    printf(" .-\\:      /-.\n");
    printf("| (|:.     |) |\n");
    printf(" '-|:.     |-'\n");
    printf("   \\::.    /\n");
    printf("    '::. .'\n");
    printf("      ) (\n");
    printf("    _.' '._\n");
    printf("   '-------'\n");
    printf("\n\n");
}

void mostrar_caveira() {
    printf("\n\n");
    printf("    _______________\n");
    printf("   /               \\\n");
    printf("  /                 \\\n");
    printf("//                   \\/\\\n");
    printf("\\|   XXXX     XXXX   | /\n");
    printf(" |   XXXX     XXXX   |/\n");
    printf(" |   XXX       XXX   |\n");
    printf(" |                   |\n");
    printf(" \\__      XXX      __/\n");
    printf("   |\\     XXX     /|\n");
    printf("   | |           | |\n");
    printf("   | I I I I I I I |\n");
    printf("   |  I I I I I I  |\n");
    printf("   \\_             _/\n");
    printf("     \\_         _/\n");
    printf("       \\_______/\n");
    printf("\n\n");
}
