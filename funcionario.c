#include "funcionario.h"
#include "cleaners.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void InicializarListaFuncionario(ListaFuncionario *lista){
    lista->start = NULL;
}

NodeFuncionario* NovoNodeFuncionario(int id, char *nome, char sexo, char *cargo, float salario, int idade){
    NodeFuncionario *novo = (NodeFuncionario *) malloc(sizeof(NodeFuncionario));

    if(novo != NULL){
        novo->dados.id = id;
        strcpy(novo->dados.nome, nome);
        novo->dados.sexo = sexo;
        strcpy(novo->dados.cargo, cargo);
        novo->dados.salario = salario;
        novo->dados.idade = idade;
        novo->next = NULL;
    }

    return novo;
}

void CadastrarFuncionario(ListaFuncionario *lista){
    printf("\n\n-----------------------------------\n");
    printf("|     CADASTRO DE FUNCIONARIO     |\n");
    printf("-----------------------------------\n");

    static int proximoId = 1;
    int id = proximoId++;

    char nome[50];
    char sexo;
    char cargo[20];
    float salario;
    int idade;

    printf("Nome do Funcionario: ");
    fgets(nome, sizeof(nome), stdin);
    CleanLine(nome);
    printf("Sexo (M/F): ");
    scanf(" %c", &sexo);
    CleanBufferInput();
    sexo = toupper(sexo);
    if(sexo != 'M' && sexo != 'F'){
        printf("ERRO: Sexo invalido! Digite apenas M ou F.\n");
        return;
    }
    printf("Cargo: ");
    fgets(cargo, sizeof(cargo), stdin);
    CleanLine(cargo);
    printf("Salario: R$");
    scanf("%f", &salario);
    CleanBufferInput();
    printf("idade: ");
    scanf(" %d", &idade);
    CleanBufferInput();

    NodeFuncionario *novo = NovoNodeFuncionario(id, nome, sexo, cargo, salario, idade);
    if(novo == NULL){
        printf("ERRO: Memoria insulficiente!\n");
        return;
    }

    if(lista->start == NULL){
        lista->start = novo;
    }else{
        NodeFuncionario *current = lista->start;
        while(current->next != NULL){
            current = current->next;
        }
        current->next = novo;
    }

    printf("Funcionario cadastrado com sucesso! ID: %d\n", id);
}

void ListarFuncionarios(ListaFuncionario *lista){
    printf("\n\n-------------------------------\n");
    printf("|    LISTA DE FUNCIONARIOS    |\n");
    printf("-------------------------------\n");

    if(lista->start == NULL){
        printf("| Lista de funcionario vazia |\n");
        return;
    }

    NodeFuncionario *p = lista->start;

    printf("| ID | Nome | Sexo | Cargo | Salario | Idade |\n");
    while(p != NULL){
        printf("| %d | %s | %c | %s | R$%.2f | %d |\n", p->dados.id, p->dados.nome, p->dados.sexo, p->dados.cargo, p->dados.salario, p->dados.idade);
        p = p->next;
    }
}

void BuscarFuncionario(ListaFuncionario *lista){
    printf("\n\n--------------------------------\n");
    printf("|      BUSCAR FUNCIONARIO      |\n");
    printf("--------------------------------\n");

    if(lista->start == NULL){
        printf("Sem Funcionarios Cadastrados!\n");
        return;
    }

    char buscarFuncionario[50];
    int encontrado = 0;
    printf("Nome: ");
    fgets(buscarFuncionario, sizeof(buscarFuncionario), stdin);
    CleanLine(buscarFuncionario);

    NodeFuncionario *p = lista->start;

    while(p != NULL){
        if(strcasecmp(p->dados.nome, buscarFuncionario) == 0){
            printf("\nFuncionario encontrado!\n\n");
            printf("| ID | Nome | Sexo | Cargo | Salario | Idade |\n");
            printf("| %d | %s | %c | %s | R$%.2f | %d |\n", p->dados.id, p->dados.nome, p->dados.sexo, p->dados.cargo, p->dados.salario, p->dados.idade);
            encontrado++;
        }
        p = p->next;
    }

    if(encontrado == 0){
        printf("Funcionario nao cadastrado!\n");
    }
}

void RemoverFuncionario(ListaFuncionario *lista){
    printf("\n\n--------------------------------\n");
    printf("|      REMOVER FUNCIONARIO     |\n");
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
        NodeFuncionario *toDelete = lista->start;
        lista->start = lista->start->next;
        free(toDelete);
        printf("Funcionario removido com sucesso!\n");
        return;
    }

    NodeFuncionario *current = lista->start;
    while(current->next != NULL && current->next->dados.id != buscarId){
        current = current->next;
    }

    if(current->next == NULL){
        printf("Funcionario nao encontrado!\n");
        return;
    }

    NodeFuncionario *toDelete = current->next;
    current->next = toDelete->next;
    free(toDelete);
    printf("Funcionario removido com sucesso!\n");
}

void LiberarListaFuncionario(ListaFuncionario *lista){
    char resp;
    printf("Voce quer mesmo liberar a lista inteira? (s/n)");
    scanf(" %c", &resp);
    CleanBufferInput();
    resp = tolower(resp);

    if(resp == 's'){
        NodeFuncionario *current = lista->start;

        while(current != NULL){
            NodeFuncionario *prox = current->next;
            free(current);
            current = prox;
        }
        lista->start = NULL;
        printf("Memoria da lista de funcionarios liberada com sucesso!\n");
    }else if(resp == 'n'){
        return;
    }
}

Funcionario* ObterFuncionarioPorId(ListaFuncionario *lista, int id){
    if(lista->start == NULL){
        return NULL;
    }

    NodeFuncionario *current = lista->start;

    while(current != NULL){
        if(current->dados.id == id){
            return &(current->dados);
        }
        current = current->next;
    }

    return NULL;
}
