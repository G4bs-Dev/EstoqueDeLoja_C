#pragma once

typedef struct{
    char nome[50];
    char cpf[16];
    char sexo; // 'M' ou 'F'
    int idade;
} Cliente;

typedef struct NodeCliente{
    Cliente dados;
    struct NodeCliente *next;
} NodeCliente;

typedef struct{
    NodeCliente *start;
}ListaCliente;

void InicializarListaCliente(ListaCliente *lista);

NodeCliente* NovoNodeCliente(char *nome, char *cpf, char sexo, int idade);

//criar uma lista para clientes
void CadastrarCliente(ListaCliente *lista);

void ListarClientes(ListaCliente *lista);

void BuscarCliente(ListaCliente *lista);

void RemoverCliente(ListaCliente *lista);

void LiberarListaCliente(ListaCliente *lista);

Cliente* ObterClientePorCpf(ListaCliente *lista, char *cpf);
