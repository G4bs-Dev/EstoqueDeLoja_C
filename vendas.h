#pragma once

#include "cliente.h"
#include "funcionario.h"
#include "produto.h"

typedef struct{
    int id;
    char cpfCliente[16];
    char nomeCliente[50];
    int idFuncionario;
    char nomeFuncionario[50];
    int idProduto;
    char nomeProduto[50];
    int quantidade;
    float valorTotal;
} Venda;

typedef struct NodeVenda{
    Venda dados;
    struct NodeVenda *next;
}NodeVenda;

typedef struct{
    NodeVenda *start;
}ListaVenda;

void InicializarListaVenda(ListaVenda *lista);

NodeVenda* NovoNodeVenda(int id, char *cpfCliente, char *nomeCliente, int idFuncionario, char *nomeFuncionario, int idProduto, char *nomeProduto, int quantidade, float valorTotal);

void RealizarVenda(ListaVenda *listaVendas, ListaCliente *listaClientes, ListaFuncionario *listaFuncionarios, ListaProduto *listaProdutos);

void ListarVendas(ListaVenda *lista);

void TotalFaturado(ListaVenda *lista);

void LiberarListaVenda(ListaVenda *lista);
