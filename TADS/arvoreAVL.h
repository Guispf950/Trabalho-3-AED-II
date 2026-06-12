#ifndef AVL_H
#define AVL_H
#include <stdio.h>

typedef struct NoAVL {
    int chave;               // O ID ou Matrícula do funcionário
    int numero_registro;     // A posição dele no arquivo binário (ex: 0, 1, 2...)
    int altura;
    struct NoAVL *esq;
    struct NoAVL *dir;
} NoAVL;


NoAVL* criarNoAVL(int chave, int numero_registro);
NoAVL* inserirAVL(NoAVL* no, int chave, int numero_registro);
NoAVL* buscarAVL(NoAVL* raiz, int chave);
void imprimirInOrdemAVL(NoAVL* raiz);
void liberarAVL(NoAVL* raiz);
void buscarIntervaloAVL(NoAVL* raiz, int valor_buscado, const char* operador, FILE* arquivo, int qtd_registros);

#endif