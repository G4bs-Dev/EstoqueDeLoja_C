#include "cliente.h"
#include "cleaners.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//                      ao inves de usar [] eu estou usando *

void InicializarListaCliente(ListaCliente *lista) {
    lista->start = NULL;
}

NodeCliente* NovoNodeCliente(char *nome, char *cpf, char sexo, int idade){ 
    NodeCliente *novo = (NodeCliente *) malloc(sizeof(NodeCliente));
    //                  casting para ponteiro
    if(novo != NULL){
        strcpy(novo->dados.nome, nome);
        strcpy(novo->dados.cpf, cpf);
        novo->dados.sexo = sexo;
        novo->dados.idade = idade;
        novo->next = NULL;
    }
    return novo;
}

void CadastrarCliente(ListaCliente *lista){
    printf("\n\n--------------------------------\n");
    printf("|     CADASTRO DE CLIENTES     |\n");
    printf("--------------------------------\n");

    char nome[50];
    char cpf[16];
    char sexo;
    int idade;

    printf("Nome do Cliente: ");
    fgets(nome, sizeof(nome), stdin);
    CleanLine(nome);
    printf("CPF: ");
    fgets(cpf, sizeof(cpf), stdin);
    CleanLine(cpf);
    printf("Sexo (M/F): ");
    scanf(" %c", &sexo);
    CleanBufferInput();
    sexo = toupper(sexo);
    if(sexo != 'M' && sexo != 'F'){
        printf("ERRO: Sexo invalido! Digite apenas M ou F.\n");
        return;
    }
    printf("idade: ");
    scanf("%d", &idade);
    CleanBufferInput();

    NodeCliente *novo = NovoNodeCliente(nome, cpf, sexo, idade);
    if(novo == NULL){
        printf("ERRO: Memoria insuficiente!\n");
        return;
    }
    
    if(lista->start == NULL){
        lista->start = novo;
    }else{
        NodeCliente *atual = lista->start;
        while(atual->next != NULL){
            atual = atual->next;
        }
        atual->next = novo;
    }

    printf("Cliente Cadastrado com Sucesso!\n");
}

void ListarClientes(ListaCliente *lista){
    printf("\n\n---------------------------\n");
    printf("|    LISTA DE CLIENTES    |\n");
    printf("---------------------------\n");

    if(lista->start == NULL){
        printf("| Lista de cliente vazia |\n");
        return;
    }

    NodeCliente *p = lista->start;

    printf("|   Nome    |   Idade   |   CPF   |     Sexo    |\n");
    while(p != NULL){
        printf("| %s | %d | %s | %c |\n", p->dados.nome, p->dados.idade, p->dados.cpf, p->dados.sexo);
        p = p->next;
    }
}

void BuscarCliente(ListaCliente *lista){
    printf("\n\n---------------------------\n");
    printf("|     BUSCAR CLIENTES     |\n");
    printf("---------------------------\n");

    if(lista->start == NULL){
        printf("Sem Clientes Cadastrados!\n");
        return;
    }

    char buscarCliente[50];
    int encontrado = 0;
    printf("Nome: ");
    fgets(buscarCliente, sizeof(buscarCliente), stdin);
    CleanLine(buscarCliente);

    NodeCliente *p = lista->start;
    
    while(p != NULL){
        if(strcasecmp(p->dados.nome, buscarCliente) == 0){
            printf("\nCliente encontrado!\n\n");
            printf("|   Nome    |   Idade   |   CPF   |     Sexo    |\n");
            printf("| %s | %d | %s | %c |\n", p->dados.nome, p->dados.idade, p->dados.cpf, p->dados.sexo);
            encontrado++;
        }
        p = p->next;
    }

    if(encontrado == 0){
        printf("Cliente nao cadastrado!\n");
    }
}

void RemoverCliente(ListaCliente *lista){

    printf("\n\n--------------------------------\n");
    printf("|       REMOVER CLIENTE        |\n");
    printf("--------------------------------\n");

    if(lista->start == NULL){
        printf("Lista Vazia!\n");
        return;
    }//testa se nao esta vazia

    char BuscarCpf[16];
    printf("Digite o CPF: ");
    fgets(BuscarCpf, sizeof(BuscarCpf), stdin);
    CleanLine(BuscarCpf);

    if(strcmp(BuscarCpf, lista->start->dados.cpf) == 0){//se o primeiro for deletado
        NodeCliente *toDelete = lista->start;
        lista->start = lista->start->next;
        free(toDelete);
        printf("Cliente removido com sucesso!\n");
        return;
    }
    NodeCliente *current = lista->start;
    while(current->next != NULL && strcmp(current->next->dados.cpf, BuscarCpf) != 0){//se o que for deletado estiver no meio ou no fim 
        current = current->next;
    }

    if(current->next == NULL){//se for null nao encontrou 
        printf("Cliente nao encontrado!\n");
        return;
    }
    NodeCliente *toDelete = current->next;
    current->next = toDelete->next;
    free(toDelete);
    printf("Cliente removido com sucesso!\n");
}

void LiberarListaCliente(ListaCliente *lista){
    char resp;
    printf("Voce quer mesmo liberar a lista inteira? (s/n)");
    scanf(" %c", &resp);
    CleanBufferInput();
    resp = tolower(resp);
    if(resp == 's'){
        NodeCliente *current = lista->start;

        while(current != NULL){
            NodeCliente *prox = current->next;
            free(current);
            current = prox;
        }
        lista->start = NULL;
        printf("Memoria da lista de clientes liberada com sucesso!\n");
    }else if(resp == 'n'){
        return;
    }    
}

Cliente* ObterClientePorCpf(ListaCliente *lista, char *cpf){
    if(lista->start == NULL || cpf == NULL){
        return NULL;
    }
    
    NodeCliente *current = lista->start;
    
    while(current != NULL){
        if(strcmp(cpf, current->dados.cpf) == 0){
            return &(current->dados);
        }
        current = current->next;
    }

    return NULL;
}

// A sua função atual é do tipo void e apenas imprime o cliente na tela (perfeito para consulta no menu).
// Mais para a frente, quando for criar as vendas, o módulo de vendas vai precisar saber qual cliente está comprando. Para isso, será muito útil ter uma função que retorna o ponteiro do cliente encontrado (por exemplo: Cliente* ObterCliente(ListaCliente *lista, char *cpf)).

