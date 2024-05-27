
#define TABLE_SIZE 200

typedef struct {
    char *label;
    int address;
    struct Symbol_t *next;
} Symbol_t;

typedef struct {
    Symbol_t *table[TABLE_SIZE];
} SymbolTable_t;


unsigned int hash(char *label);

SymbolTable_t* createSymbolTable();

void add_symbol(SymbolTable_t *table, char *label, int address);

Symbol_t *lookup_symbol(SymbolTable_t *table, char *label);

