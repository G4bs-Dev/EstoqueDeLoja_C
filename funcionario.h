#pragma once

typedef struct{
    int id;
    char nome[50];
    char sexo; // 'M' ou 'F'
    char cargo[20];
    float salario;
    int idade;
} Funcionario;

typedef struct NodeFuncionario {
    Funcionario dados;
    struct NodeFuncionario *next;
} NodeFuncionario;

typedef struct {
    NodeFuncionario *start;
} ListaFuncionario;

// Declarações das funções:
void InicializarListaFuncionario(ListaFuncionario *lista);

NodeFuncionario* NovoNodeFuncionario(int id, char *nome, char sexo, char *cargo, float salario, int idade);

void CadastrarFuncionario(ListaFuncionario *lista);

void ListarFuncionarios(ListaFuncionario *lista);

void BuscarFuncionario(ListaFuncionario *lista);

void RemoverFuncionario(ListaFuncionario *lista); // Remoção por ID

void LiberarListaFuncionario(ListaFuncionario *lista);

Funcionario* ObterFuncionarioPorId(ListaFuncionario *lista, int id);
