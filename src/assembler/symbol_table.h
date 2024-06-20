#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define hash_number 5381
#define hash_shift  5
#define scale_num   2



typedef struct _Symbol_t {
    char *label;
    int address;
    struct _Symbol_t *next;
} Symbol_t;

typedef struct {
    Symbol_t **table;
    unsigned int size; //size of the array
    unsigned int capacity; //amountof memory allocated
} SymbolTable_t;


const unsigned int hash(const char *label, unsigned int capacity);

SymbolTable_t* create_symbol_table();

void add_symbol(SymbolTable_t *table, const char *label, int address);

Symbol_t *lookup_symbol(SymbolTable_t *table, char *label);
void free_SymbolTable(SymbolTable_t *table);
#endif