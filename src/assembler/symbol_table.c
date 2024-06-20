#include "symbol_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

//DJB2 hash function
const unsigned int hash(const char *label, unsigned int capacity) {
  unsigned long hash = hash_number;
  int c;

  while ((c = *label++)) {
    hash = ((hash << hash_shift) + hash) + c;
  }
  return hash % capacity;
}

//creates symbol table
SymbolTable_t *create_symbol_table() {
  SymbolTable_t *table = (SymbolTable_t *)malloc(sizeof(SymbolTable_t));
  if (table) {
    table->capacity = 1;
    table->size = 0;
    table->table = (Symbol_t **)malloc(table->capacity * sizeof(Symbol_t *));
    assert(table->table != NULL);
    for (unsigned int i = 0; i < table->capacity; i++) {
      table->table[i] = NULL;
    }
  }
  return table;
}

//increases the size of symbol table 
//currently will double the size
void resize_table(SymbolTable_t *table) {
  unsigned int new_capacity = table->capacity * scale_num;
  long new_size = new_capacity * sizeof(Symbol_t *) + scale_num * sizeof(unsigned int);//unsigned int referrs to the space for capacity and size
  Symbol_t **new_table = (Symbol_t **)malloc(new_size);
  assert(new_table != NULL);
  memset(new_table, 0, new_size);

  // Rehash existing symbols into the new table
  for (unsigned int i = 0; i < table->capacity; i++) {
    Symbol_t *current = table->table[i];
    while (current) {
      Symbol_t *next = current->next;
      unsigned int index = hash(current->label, new_capacity);
      current->next = new_table[index];
      new_table[index] = current;
      current = next;
    }
  }
  //frees the old table
  free(table->table);
  table->table = new_table;
  table->capacity = new_capacity;
}

//add new item to the table
void add_symbol(SymbolTable_t *table, const char *label, int address) {
  if (table->size >= table->capacity) {
    resize_table(table);
  }

  Symbol_t *symbol = (Symbol_t *)malloc(sizeof(Symbol_t));
  assert(symbol != NULL);
  symbol->label = strdup(label);
  assert(symbol->label != NULL);

  symbol->address = address;
  symbol->next = NULL;

  unsigned int position = hash(label, table->capacity);
  if (!(table->table[position])) {
    table->table[position] = symbol;
  } else {
    symbol->next = table->table[position];
    table->table[position] = symbol;
  }
  table->size++;
}

//lookup in the table
Symbol_t *lookup_symbol(SymbolTable_t *table, char *label) {
    unsigned int position = hash(label, table->capacity);
    Symbol_t *symbol = table->table[position];

    while (symbol != NULL) {
        if (!strcmp(symbol->label, label)) {
            return symbol;
        }
        symbol = symbol->next;
    }
    return NULL; //this shouldnt happen
}

//frees an item in talbe
void free_symbol(Symbol_t *symbol) {
  if (symbol->next != NULL) {
    free_symbol(symbol->next); //frees collided symbols
  }
  free(symbol->label); //malloc used in strdup()
  free(symbol);
}

//frees the table
void free_SymbolTable(SymbolTable_t *table) {
  for (int i = 0; i<table->size; i++){
    if (table->table[i] != NULL) {
      free_symbol(table->table[i]);
    }
  }
  free(table);
}
//in lecture it is said freeing the smae thing twice causes undefined effect (basically it is bad)