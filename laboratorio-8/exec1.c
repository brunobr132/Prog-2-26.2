// Exercício 1

// A conversão de números inteiros, na base 10,
// para outras bases numéricas se dá através de
// sucessivas divisões de um dado valor n pelo valor
// da base na qual se queira converter.

#include <stdio.h>

#define true 1
#define false 0
typedef int bool;
typedef int TIPOCHAVE;

typedef struct
{
    TIPOCHAVE chave;

} REGISTRO;
typedef struct aux
{
    REGISTRO reg;
    struct aux *prox;
} ELEMENTO;

typedef ELEMENTO *PONT;
typedef struct
{
    PONT topo;
} PILHA;

void inicializarPilha(PILHA *p)
{
    p->topo = NULL;
}
int tamanho(PILHA *p)
{
    PONT end = p->topo;
    int tam = 0;
    while (end != NULL)
    {
        tam++;
        end = end->prox;
    }
    return tam;
}

bool estaVazia(PILHA *p)
{
    if (p->topo == NULL)
        return true;
    return false;
}

void exibirPilha(PILHA *p)
{
    PONT end = p->topo;
    while (end != NULL)
    {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    printf("\"\n");
}
bool inserirElemPilha(PILHA *p, REGISTRO reg)
{
    PONT novo = (PONT)malloc(sizeof(ELEMENTO));
    if (novo == NULL)
        return false;
    novo->reg = reg;
    novo->prox = p->topo;
    p->topo = novo;
    return true;
}
bool excluirElemPilha(PILHA *p, REGISTRO *reg)
{
    if (p->topo == NULL)
        return false;
    *reg = p->topo->reg;
    PONT apagar = p->topo;
    p->topo = p->topo->prox;
    free(apagar);
    return true;
}


int main(){
    PILHA pilha;
    inicializarPilha(&pilha);
    int numero, base;

    printf("Digite um número inteiro positivo: ");
    scanf("%d", &numero);
    printf("Digite a base para conversão (2 a 16): ");
    scanf("%d", &base);

    if (base < 2 || base > 16) {
        printf("Base inválida. Por favor, escolha uma base entre 2 e 16.\n");
        return 1;
    }

    while (numero > 0) {
        REGISTRO reg;
        reg.chave = numero % base;
        inserirElemPilha(&pilha, reg);
        numero /= base;
    }

    printf("Número convertido para base %d: ", base);

    while (!estaVazia(&pilha)) {
        REGISTRO reg;
        excluirElemPilha(&pilha, &reg);
        if (reg.chave < 10) {
            printf("%d", reg.chave);
        } else {
            printf("%c", 'A' + (reg.chave - 10));
        }
    }



}