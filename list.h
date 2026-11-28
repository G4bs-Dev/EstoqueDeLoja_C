#pragma once


/*
    criar lista
    deletar lista
    adicionar elemento
    remover elemento
    atualizar elemento
*/


typedef struct Node Node;

struct Node{
    Data data;
    Node* next;
};

typedef struct{ //typedef -> faz uma struct anonima
    Node* start;
}List; // <- apelidada por isso

List ListCreate();

void ListDelete();

void ListAppend(List* list, Data data);

void ListRemove(List* list, int index);

Data ListGet(List* list, int index);

Data ListFind(List* list, char* nome);

int ListIsEmpty();