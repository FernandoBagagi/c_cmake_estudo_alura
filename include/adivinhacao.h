#ifndef ADIVINHACAO_H
#define ADIVINHACAO_H

#define MAX_TENTATIVAS 5

#define MENOR_NUMERO_SECRETO 0
#define MAIOR_NUMERO_SECRETO 99

void advinhacao(void);

void mostrar_mensagem_boas_vindas(void);
int gerar_numero_secreto(void);
void mostrar_tentativa(int);
int ler_chute_valido(void);
void mostrar_proximidade_numero_secreto(int, int);
void mostrar_se_chute_maior_menor_numero_secreto(int);
double calcular_custo_tentativa(int, int);
void mostrar_mensagem_final(int, int, double);

#endif
