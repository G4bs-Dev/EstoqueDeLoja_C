#include "vendas.h"
#include "cleaners.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//inicialização da lista
void InicializarListaVenda(ListaVenda *lista){
    lista->start = NULL;
}

//criação de um node
NodeVenda* NovoNodeVenda(int id, char *cpfCliente, char *nomeCliente, int idFuncionario, char *nomeFuncionario, int idProduto, char *nomeProduto, int quantidade, float valorTotal){
    NodeVenda *novo = (NodeVenda *) malloc(sizeof(NodeVenda));

    if(novo != NULL){
        novo->dados.id = id;
        strcpy(novo->dados.cpfCliente, cpfCliente);
        strcpy(novo->dados.nomeCliente, nomeCliente);
        novo->dados.idFuncionario = idFuncionario;
        strcpy(novo->dados.nomeFuncionario, nomeFuncionario);
        novo->dados.idProduto = idProduto;
        strcpy(novo->dados.nomeProduto, nomeProduto);
        novo->dados.quantidade = quantidade;
        novo->dados.valorTotal = valorTotal;
        novo->next = NULL;
    }

    return novo;
}

void RealizarVenda(ListaVenda *listaVendas, ListaCliente *listaClientes, ListaFuncionario *listaFuncionarios, ListaProduto *listaProdutos){
    char cpf[16];
    int idFuncionario;
    int idProduto;
    int qtd;

    //pedidos sobre o cliente
    printf("CPF do Cliente: ");
    fgets(cpf, sizeof(cpf), stdin);
    CleanLine(cpf);
    Cliente *cliente = ObterClientePorCpf(listaClientes, cpf);
    if(cliente == NULL){
        printf("Erro: Cliente nao cadastrado!\n");
        return;
    }

    //pedidos sobre o funcionario
    printf("ID do Vendedor:");
    scanf("%d", &idFuncionario);
    CleanBufferInput();
    Funcionario *funcionario = ObterFuncionarioPorId(listaFuncionarios, idFuncionario);
    if(funcionario == NULL){
        printf("Funcionario nao encontrado!\n");
        return;
    }

    //pedidos sobre o produto
    printf("ID do Produto: ");
    scanf("%d", &idProduto);
    CleanBufferInput();
    Produto *produto = ObterProdutoPorId(listaProdutos, idProduto);
    if(produto == NULL){
        printf("Produto nao encontrado!\n");
        return;
    }

    //pedindo a quantidade
    printf("Quantidade: ");
    scanf("%d", &qtd);
    CleanBufferInput();

    if(qtd <= 0){
        printf("Erro: Quantidade invalida!\n");
        return;
    }else if(qtd > produto->quantidade){
        printf("Erro: Estoque insuficiente!\n");
        printf("Temos apenas %d unidades\n", produto->quantidade);
        return;
    }else{
        produto->quantidade = produto->quantidade - qtd;
    }
    
    //calcula o valor total da compra
    float valorTotal = qtd * produto->preco;

    //gera o ID da venda aqui
    static int proximoId = 1;
    int id = proximoId++;

    //cria um nó da venda
    NodeVenda *novo = NovoNodeVenda(id, cliente->cpf, cliente->nome, funcionario->id, funcionario->nome, produto->id, produto->nome, qtd, valorTotal);

    if(novo == NULL){
        printf("ERRO: memoria insulficiente!\n");
        return;
    }

    if(listaVendas->start == NULL){
        listaVendas->start = novo;
    }else{
        NodeVenda *current = listaVendas->start;
        while(current->next != NULL){
            current = current->next;
        }
        current->next = novo;
    }
    
    //mostra ao usuario que 
    printf("\n====================================\n");
    printf("|   VENDA REALIZADA COM SUCESSO!    |\n");
    printf("====================================\n");
    printf("ID da Venda: %d\n", id);
    printf("Cliente: %s (CPF: %s)\n", cliente->nome, cliente->cpf);
    printf("Vendedor: %s\n", funcionario->nome);
    printf("Produto: %s (Qtd: %d)\n", produto->nome, qtd);
    printf("Valor Total: R$ %.2f\n", valorTotal);
    printf("====================================\n");
}

void ListarVendas(ListaVenda *lista){
    if(lista->start == NULL){ //testa pra ver se nao esta vazia
        printf("Sem vendas Registradas ainda!\n");
        return;
    }

    printf("\n|   ID   |   Cliente   |   Funcionario   |     Produto     |   Quantidade   |   Valor Total   |\n");
    
    NodeVenda *current = lista->start;
    
    while(current != NULL){ //print de todas as informações de cada venda
        printf("|   %d   |   %s   |   %s   |   %s   |   %d   |   R$ %.2f   |\n", current->dados.id, current->dados.nomeCliente, current->dados.nomeFuncionario, current->dados.nomeProduto, current->dados.quantidade, current->dados.valorTotal);
        current = current->next;
    }
}

void TotalFaturado(ListaVenda *lista){
    float totalFaturado = 0;

    if(lista->start == NULL){
        printf("Sem vendas Registradas ainda!\n");
        return;
    }

    //logica de somar os valores de cada venda
    NodeVenda *current = lista->start;

    while(current != NULL){
        totalFaturado = totalFaturado + current->dados.valorTotal; 
        current = current->next;
    }

    printf("\n\n=================================\n");
    printf("|    TOTAL FATURADO: R$ %.2f    |\n", totalFaturado);
    printf("=================================\n");
}

void LiberarListaVenda(ListaVenda *lista){
    char resp;
    printf("Voce quer mesmo liberar a lista inteira? (s/n)");
    scanf(" %c", &resp);
    CleanBufferInput();
    resp = tolower(resp);

    if(resp == 's'){
        NodeVenda *current = lista->start;

        while(current != NULL){
            NodeVenda *prox = current->next;
            free(current);
            current = prox;
        }
        lista->start = NULL;
        printf("Memoria da lista de vendas liberada com sucesso!\n");
    }else if(resp == 'n'){
        return;
    }
}