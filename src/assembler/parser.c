#include "parser.h"
#include "symbol_table.h"
#include <string.h>
#define MAX_LINE_LENGTH 35 //please let this be the max :'(


void parse(char *assembly, SymbolTable_t table, instr_t *instrs, int *instrs_count, int *labels) {
    //loop 1
    const char outer_delimiters[] = "\n";
    const char inner_delimiters[] = ":";
 
    char* token;
    char* outer_saveptr = NULL;
    char* inner_saveptr = NULL;
    
    token = strtok_r(assembly, outer_delimiters, &outer_saveptr);

    int location = -1;

    while (token = strtok_r(assembly, outer_delimiters, &outer_delimiters)) {
        location++;
        
        while (token != NULL) {
            char *inner_token = strtok_r(
                token, inner_delimiters, &inner_token);
            char *label_name = (char *) malloc(sizeof(char) * strlen(inner_token));
            strcpy(label_name,inner_token); //may cause size problem??
            add_symbol(&table,label_name,location*sizeof(int));
        }
    }

    //loop 2
    const char outer_delimiters[] = "\n";
    const char inner_delimiters[] = " ,";

    int instrucion_counter = 0;
 
    char* token;
    char* outer_saveptr = NULL;
    char* inner_saveptr = NULL;
    
    token = strtok_r(assembly, outer_delimiters, &outer_saveptr);

    int location = -1;

    while (token = strtok_r(assembly, outer_delimiters, &outer_delimiters)) {
        location++;
        if (token != NULL) {
            instrs_count++;
        }
        char **instruction_words[5];
        int pos = -1;
        while (token != NULL) {
            pos++;
            char *inner_token = strtok_r(
                token, inner_delimiters, &inner_token);
            instruction_words[pos] = inner_token;
        }

        switch (hash(instruction_words[0])) {
            // case hash("add"):
            // case hash("sub"):
            // case hash("cmp"):
            // case hash("cmn"):
            // case hash("neg"):
            // case hash("negs"):
            // case hash("and")://hlt
            // case hash("ands"):
            // case hash("bic"):
            // case hash("bics"):
            // case hash("eor"):
            // case hash("eon"):
            // case hash("orn"):
            // case hash("tst"):
            // case hash("nvm"):
            // case hash("mov"):
            // case hash("movn"):
            // case hash("movk"):
            // case hash("movz"):
            // case hash("madd"):
            // case hash("msub"):
            // case hash("mul"):
            // case hash("mneg"):
            // case hash("b"):
            // case hash("br"):
            // case hash("b.")://looks wrong
            // case hash("ldr"):
            // case hash("str"):
            // //handle .int elsewhere
        }


        }
    }
//free the label_names afterwards to save space?