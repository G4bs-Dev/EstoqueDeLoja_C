#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cleaners.h"
#include "cliente.h"
#include "funcionario.h"
#include "produto.h"
#include "vendas.h"

void MenuClientes(ListaCliente *lista);
void MenuFuncionarios(ListaFuncionario *lista);
void MenuProdutos(ListaProduto *lista);
void MenuVendas(ListaVenda *listaVendas, ListaCliente *listaClientes, ListaFuncionario *listaFuncionarios, ListaProduto *listaProdutos);


int main(){
    ListaCliente listaClientes;
    ListaFuncionario listaFuncionarios;
    ListaProduto listaProdutos;
    ListaVenda listaVendas;

    InicializarListaCliente(&listaClientes);
    InicializarListaFuncionario(&listaFuncionarios);
    InicializarListaProduto(&listaProdutos);
    InicializarListaVenda(&listaVendas);

    int resp = 0;

    do{
        printf("\n\n================================\n");
        printf("|        MENU PRINCIPAL        |\n");
        printf("================================\n\n");
        printf("1. Menu de Clientes\n");
        printf("2. Menu de Funcionarios\n");
        printf("3. Menu de Produtos\n");
        printf("4. Menu de Vendas\n");
        printf("0. Sair do Sistema\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &resp);
        CleanBufferInput();

        switch(resp){
            case 1:
                MenuClientes(&listaClientes);
                break;
            case 2:
                MenuFuncionarios(&listaFuncionarios);
                break;
            case 3:
                MenuProdutos(&listaProdutos);
                break;
            case 4:
                MenuVendas(&listaVendas, &listaClientes, &listaFuncionarios, &listaProdutos);
                break;
            case 0:
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    }while(resp != 0);

    return 0;
}

void MenuClientes(ListaCliente *lista){
    int op = 0;

    do{
        printf("\n\n================================\n");
        printf("|       MENU DE CLIENTES       |\n");
        printf("================================\n\n");
        printf("1. Cadastrar Cliente\n");
        printf("2. Listar Clientes\n");
        printf("3. Buscar Cliente\n");
        printf("4. Remover Cliente\n");
        printf("5. Liberar Lista de Clientes\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        CleanBufferInput();

        switch(op){
            case 1:
                CadastrarCliente(lista);
                break;
            case 2:
                ListarClientes(lista);
                break;
            case 3:
                BuscarCliente(lista);
                break;
            case 4:
                RemoverCliente(lista);
                break;
            case 5:
                LiberarListaCliente(lista);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }while(op != 0);
}

void MenuFuncionarios(ListaFuncionario *lista){
    int op = 0;

    do{
        printf("\n\n================================\n");
        printf("|     MENU DE FUNCIONARIOS     |\n");
        printf("================================\n\n");
        printf("1. Cadastrar Funcionario\n");
        printf("2. Listar Funcionarios\n");
        printf("3. Buscar Funcionario\n");
        printf("4. Remover Funcionario\n");
        printf("5. Liberar Lista de Funcionarios\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        CleanBufferInput();

        switch(op){
            case 1:
                CadastrarFuncionario(lista);
                break;
            case 2:
                ListarFuncionarios(lista);
                break;
            case 3:
                BuscarFuncionario(lista);
                break;
            case 4:
                RemoverFuncionario(lista);
                break;
            case 5:
                LiberarListaFuncionario(lista);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }while(op != 0);
}

void MenuProdutos(ListaProduto *lista){
    int op = 0;

    do{
        printf("\n\n================================\n");
        printf("|       MENU DE PRODUTOS       |\n");
        printf("================================\n\n");
        printf("1. Cadastrar Produto\n");
        printf("2. Listar Produtos\n");
        printf("3. Buscar Produto\n");
        printf("4. Remover Produto\n");
        printf("5. Liberar Lista de Produtos\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        CleanBufferInput();

        switch(op){
            case 1:
                CadastrarProduto(lista);
                break;
            case 2:
                ListarProdutos(lista);
                break;
            case 3:
                BuscarProduto(lista);
                break;
            case 4:
                RemoverProduto(lista);
                break;
            case 5:
                LiberarListaProduto(lista);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }while(op != 0);
}

void MenuVendas(ListaVenda *listaVendas, ListaCliente *listaClientes, ListaFuncionario *listaFuncionarios, ListaProduto *listaProdutos){
    int op = 0;

    do{
        printf("\n\n================================\n");
        printf("|        MENU DE VENDAS        |\n");
        printf("================================\n\n");
        printf("1. Realizar Venda\n");
        printf("2. Listar Vendas\n");
        printf("3. Total Faturado\n");
        printf("4. Liberar Lista de Vendas\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op);
        CleanBufferInput();

        switch(op){
            case 1:
                RealizarVenda(listaVendas, listaClientes, listaFuncionarios, listaProdutos);
                break;
            case 2:
                ListarVendas(listaVendas);
                break;
            case 3:
                TotalFaturado(listaVendas);
                break;
            case 4:
                LiberarListaVenda(listaVendas);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
        }
    }while(op != 0);
}