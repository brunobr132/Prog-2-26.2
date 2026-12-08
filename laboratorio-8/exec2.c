// Escreva uma função que verifique se uma palavra é um
// palíndromo (pode-se ler, indiferentemente, da
// esquerda para a direita e vice-versa). Em sua solução,
// utilize uma pilha que armazene caracteres e faça um
// programa principal (main) que use essa função. 

#include <stdio.h>
#include <stdlib.h>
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

int main()
{
    PILHA pilha;
    inicializarPilha(&pilha);
    char palavra[100];
    printf("Digite uma palavra: ");
    scanf("%s", palavra);

    // Inserir caracteres na pilha
    for (int i = 0; palavra[i] != '\0'; i++)
    {
        REGISTRO reg;
        reg.chave = palavra[i];
        inserirElemPilha(&pilha, reg);
    }

    // Verificar se é palíndromo
    bool palindromo = true;
    for (int i = 0; palavra[i] != '\0'; i++)
    {
        REGISTRO reg;
        excluirElemPilha(&pilha, &reg);
        if (reg.chave != palavra[i])
        {
            palindromo = false;
            break;
        }
    }

    if (palindromo)
        printf("A palavra '%s' é um palíndromo.\n", palavra);
    else
        printf("A palavra '%s' não é um palíndromo.\n", palavra);

    return 0;
}