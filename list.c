#include "list.h"
#include <stdio.h>
#include <stdlib.h>

List ListCreate(){
    List list;
    list.start = NULL;
    return list;
}

void ListDelete();

void ListAppend(List* list, Data data){

    //detecta se a lista esta vazia e aloca o primeiro elemento no start
    if(ListIsEmpty(list) == 1){
        list->start = (Node*) malloc(sizeof(Node)); 
        list->start->data = data; //inicio alocado recebe os dados
        list->start->next = NULL; //o proximo apontando pra null

        return; //sai da funcao
    }

    //caso a lista nao esteja vazia, procuro o ultimo elemento e aloco memória pro próximo depois dele
    Node* current = list->start; //pega o inicio

    while(current->next != NULL){ //while que encontra o ultimo elemento da lista
        current = current->next; //viaja atraves dos elementos até que o proximo elemento seja null
    }

    current->next = (Node*) malloc(sizeof(Node)); 
    current->next->data = data; 
    current->next->next = NULL;
}


int ListRemove(List* list, int index){
    if(ListIsEmpty(list) == 1 || index < 0){
        return 0;
    }

    //caso o index seja o primeiro
    if(index == 0){
        //ponteiro auxiliar para o delete
        Node* varDelete = list->start;
        list->start = list->start->next;
        free(varDelete);
        return 1; 
    }
    //caso seja do meio ou o ultimo
    else if(index > 0){
        Node* current = list->start;
        int count = 0;

        while(current != NULL && count < index - 1){
            current = current->next;
            count++;
        }

        if(current == NULL || current->next == NULL){//o index nao existe na lista
            return 0;
        }

        //criar um nó alvo, o anterior pula o alvo, liberar a memoria 
        Node* varDelete = current->next;
        current->next = varDelete->next;
        free(varDelete);
        return 1;
    }
    return 0;
}

Data ListGet(List* list, int index){
    Data empty = {0};

    if(ListIsEmpty(list) == 1 || index < 0){
        return empty;
    }

    Node* current = list->start;
    int count = 0;

    while(current != NULL && count < index){
        current = current->next;
        count++;
    }

    if(current == NULL){
        return empty;
    }
    
    //elemento encontrado
    return current->data;
}

Data ListFind(List* list, char* nome){
    
}

int ListIsEmpty(List* list){
    if(list->start == NULL){
        return 1; 
    }

    return 0;
}