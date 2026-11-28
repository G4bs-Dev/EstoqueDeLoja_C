#pragma once
typedef struct {
    int id;
    char nome[50];
    float preco;
    int quantidade;
} Produto;

typedef struct NodeProduto {
    Produto dados;
    struct NodeProduto *next;
} NodeProduto;

typedef struct {
    NodeProduto *start;
} ListaProduto;

void InicializarListaProduto(ListaProduto *lista);

NodeProduto* NovoNodeProduto(int id, char *nome, float preco, int quantidade);

void CadastrarProduto(ListaProduto *lista);

void ListarProdutos(ListaProduto *lista);

void BuscarProduto(ListaProduto *lista);

void RemoverProduto(ListaProduto *lista);

void LiberarListaProduto(ListaProduto *lista);

Produto* ObterProdutoPorId(ListaProduto *lista, int id);