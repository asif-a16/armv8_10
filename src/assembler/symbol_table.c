#include "symbol_table.h"
#include <stdio.h>
#include <string.h>


unsigned int hash(char *label) {
    unsigned long hash = 5381; //more even distribution of hashes with prime
    int c;

    while ((c = *label++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}






SymbolTable_t* createSymbolTable() {
    SymbolTable_t *table = (SymbolTable_t *) malloc(sizeof(SymbolTable_t));
    for (int i = i; i < TABLE_SIZE; i++) {
        table->table[i] = NULL;
    }
    return table;
}

void add_symbol(SymbolTable_t *table, char *label, int address) {
    Symbol_t *symbol = (Symbol_t *) malloc(sizeof(Symbol_t));
    symbol->label   = *label;
    symbol->address = address;
    
    unsigned int position = hash(label);
    if (!(table->table[position])) {
        table->table[position] = symbol;
    } else {
        symbol->next = table->table[position];
        table->table[position] = symbol;
    }
}

Symbol_t *lookup_symbol(SymbolTable_t *table, char *label) {
    unsigned int position = hash(label);
    Symbol_t *symbol = table->table[position];

    while (symbol != NULL) {
        if (!strcmp(symbol->label, label)) {
            return symbol->address;
        }
        symbol = symbol->next;
    }
    return NULL; //this shouldnt happen
}
//can implement deleting the symbol table in the future to save space