#include "produto.h"
#include "cleaners.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void InicializarListaProduto(ListaProduto *lista){
    lista->start = NULL;
}

NodeProduto* NovoNodeProduto(int id, char *nome, float preco, int quantidade){
    NodeProduto *novo = (NodeProduto *) malloc(sizeof(NodeProduto));

    if(novo != NULL){
        novo->dados.id = id;
        strcpy(novo->dados.nome, nome);
        novo->dados.preco = preco;
        novo->dados.quantidade = quantidade;
        novo->next = NULL;
    }

    return novo;
}

void CadastrarProduto(ListaProduto *lista){
    printf("\n\n-----------------------------------\n");
    printf("|       CADASTRO DE PRODUTO       |\n");
    printf("-----------------------------------\n");

    static int proximoId = 1;
    int id = proximoId++;

    char nome[50];
    float preco;
    int quantidade;

    printf("Nome do Produto: ");
    fgets(nome, sizeof(nome), stdin);
    CleanLine(nome);
    printf("Preco: R$");
    scanf("%f", &preco);
    CleanBufferInput();
    printf("Quantidade em estoque: ");
    scanf("%d", &quantidade);
    CleanBufferInput();

    NodeProduto *novo = NovoNodeProduto(id, nome, preco, quantidade);
    if(novo == NULL){
        printf("ERRO: Memoria insulficiente!\n");
        return;
    }

    if(lista->start == NULL){
        lista->start = novo;
    }else{
        NodeProduto *current = lista->start;
        while(current->next != NULL){
            current = current->next;
        }
        current->next = novo;
    }

    printf("Produto cadastrado com sucesso! ID: %d\n", id);
}

void ListarProdutos(ListaProduto *lista){
    printf("\n\n-------------------------------\n");
    printf("|      LISTA DE PRODUTOS      |\n");
    printf("-------------------------------\n");

    if(lista->start == NULL){
        printf("| Lista de produtos vazia |\n");
        return;
    }

    NodeProduto *p = lista->start;

    printf("| ID | Nome | Preco | Quantidade |\n");
    while(p != NULL){
        printf("| %d | %s | R$%.2f | %d |\n", p->dados.id, p->dados.nome, p->dados.preco, p->dados.quantidade);
        p = p->next;
    }
}

void BuscarProduto(ListaProduto *lista){
    printf("\n\n--------------------------------\n");
    printf("|        BUSCAR PRODUTO        |\n");
    printf("--------------------------------\n");

    if(lista->start == NULL){
        printf("Sem Produtos Cadastrados!\n");
        return;
    }

    char buscarProduto[50];
    int encontrado = 0;
    printf("Nome: ");
    fgets(buscarProduto, sizeof(buscarProduto), stdin);
    CleanLine(buscarProduto);

    NodeProduto *p = lista->start;

    while(p != NULL){
        if(strcasecmp(p->dados.nome, buscarProduto) == 0){
            printf("\nProduto encontrado!\n\n");
            printf("| ID | Nome | Preco | Quantidade |\n");
            printf("| %d | %s | R$%.2f | %d |\n", p->dados.id, p->dados.nome, p->dados.preco, p->dados.quantidade);
            encontrado++;
        }
        p = p->next;
    }

    if(encontrado == 0){
        printf("Produto nao cadastrado!\n");
    }
}

void RemoverProduto(ListaProduto *lista){
    printf("\n\n--------------------------------\n");
    printf("|       REMOVER PRODUTO        |\n");
    printf("--------------------------------\n");

    if(lista->start == NULL){
        printf("Lista Vazia!\n");
        return;
    }

    int buscarId;
    printf("Digite o ID: ");
    scanf("%d", &buscarId);
    CleanBufferInput();

    if(lista->start->dados.id == buscarId){
        NodeProduto *toDelete = lista->start;
        lista->start = lista->start->next;
        free(toDelete);
        printf("Produto removido com sucesso!\n");
        return;
    }

    NodeProduto *current = lista->start;
    while(current->next != NULL && current->next->dados.id != buscarId){
        current = current->next;
    }

    if(current->next == NULL){
        printf("Produto nao encontrado!\n");
        return;
    }

    NodeProduto *toDelete = current->next;
    current->next = toDelete->next;
    free(toDelete);
    printf("Produto removido com sucesso!\n");
}

void LiberarListaProduto(ListaProduto *lista){
    char resp;
    printf("Voce quer mesmo liberar a lista inteira? (s/n)");
    scanf(" %c", &resp);
    CleanBufferInput();
    resp = tolower(resp);

    if(resp == 's'){
        NodeProduto *current = lista->start;

        while(current != NULL){
            NodeProduto *prox = current->next;
            free(current);
            current = prox;
        }
        lista->start = NULL;
        printf("Memoria da lista de produtos liberada com sucesso!\n");
    }else if(resp == 'n'){
        return;
    }
}

Produto* ObterProdutoPorId(ListaProduto *lista, int id){
    if(lista->start == NULL){
        return NULL;
    }

    NodeProduto *current = lista->start;

    while(current != NULL){
        if(current->dados.id == id){
            return &(current->dados);
        }
        current = current->next;
    }

    return NULL;
}

