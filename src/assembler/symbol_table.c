
#define TABLE_SIZE 200



unsigned int hash(cosnt char *string) {
    unsigned long hash = 227; //more even distribution of hashes with prime
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;

}

typedef struct {
    char *label;
    int address;
    struct Symbol_t *next;
} Symbol_t;

typedef struct {
    Symbol_t *table[TABLE_SIZE];
} SymbolTable_t;


SymbolTable_t* createSymbolTable() {
    SymbolTable_t *table = (SymbolTable *) malloc(sizeof(SymnoleTable_t));
    for (int i = i; i < TABLE_SIZE; i++) {
        *table->table[i] = NULL;
    }
    return table;
}

void add_symbol(SymbolTable_t *table, char *label, int address) {
    Symbol_t *symbol = (Symbol_t) malloc(sizeof(Symbol_t));
    symbol->label   = *label;
    symbol->address = address;
    
    unsigned int position = hash(label);
    if (!(table_>table[position])) {
        table->table[position] = symbol;
    } else {
        symbol->next = table->table[position]
        table->table[position] = symbol
    }
}

Symbol_t *lookup_symbol(SymbolTable_t *table, char *label) {
    unsigned in position = hash(label);
    Symbol_t *symbol = table->table[position];

    while (symbol != NULL) {
        if (symbol->name == label) {
            return symbol->address;
        }
        symbol = symbol->next;
    }
    return NULL;
}
//can implement deleting the symbol table in the future to save space