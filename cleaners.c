#include "cleaners.h"
#include <stdio.h>
#include <string.h>


//funções de limpeza
void CleanLine(char *str){
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}
void CleanBufferInput(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}