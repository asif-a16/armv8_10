#include "parser.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "symbol_table.h"
#include "tokenizer.h"

//replaces ending spaces with \0
void remove_trailing_space(char *str) { 
  int length = strlen(str);
  int i;
  for (i = length - 1; i >= 0; i--) {
    if (isspace(str[i])) {
      str[i] = str_end_char;
    } else {
      break;
    }
  }
}

//detects if something is a label
char is_label(char *str) { 
  remove_trailing_space(str);
  int len = strlen(str);
  if (str[len - 1] == colon_char) {
    str[len - 1] = str_end_char;
    return 1;
  }
  return 0;
}

//detecrs immediate addressin
char is_immediate(char *str) { 
  return str[0] == hash_char;
}

//removes bracket from shifting
char remove_bracket(char *str) { 
  if (str[strlen(str) - 1] == right_squ_bra) {
    str[strlen(str) - 1] = str_end_char;
    return 1;
  }
  return 0;
}

//finds register
char get_register(char *str) { 
  // Check stack pointers xsp and sp
  if (strcmp(str, xsp) == 0 || strcmp(str, xp) == 0) {
    return thiry_one;
  }
  if (str[1] == z_char) {
    return thiry_one;
  }
  return atoi(str + 1);
}

//finds immediate addressing.
int get_imm(char *str) { 
  if (str[1] == dash) {
    return atoi(str + 1);
  }
  if (str[2] == x_char) {
    return (int)strtol(str + 3, NULL, 16);
  }
  return atoi(str + 1);
}

//detects if register is in 64 or 32 bit mode
char get_sf(char *str) { 
  return str[0] == x_char;
}


//finds the correct shifting mode
shift_t get_shift(char *str) { 
  if (strcmp(str, lsl) == 0) {
    return LSL;
  } else if (strcmp(str, lsr) == 0) {
    return LSR;
  } else if (strcmp(str, asr) == 0) {
    return ASR;
  } else if (strcmp(str, ror) == 0) {
    return ROR;
  } else {
    fprintf(stderr, "Invalid shift: %s\n", str);
    exit(EXIT_FAILURE);
  }
}

//finds the correct type of branching
condition_t get_condition(char *str) { 
  if (strcmp(str, eq) == 0) {
    return EQ;
  } else if (strcmp(str, ne) == 0) {
    return NE;
  } else if (strcmp(str, ge) == 0) {
    return GE;
  } else if (strcmp(str, lt) == 0) {
    return LT;
  } else if (strcmp(str, gt) == 0) {
    return GT;
  } else if (strcmp(str, le) == 0) {
    return LE;
  } else if (strcmp(str, al_b) == 0) {
    return AL;
  } else {
    fprintf(stderr, "Invalid condition: %s\n", str);
    exit(EXIT_FAILURE);
  }
}

// Arithmetic & Logic Instructions
void al(instr_t *builder, char *rdest, char *rsrc, char *arg2, char do_shift, int shift, int shift_amount, char **tokens) {
  builder->rdest = get_register(rdest);
  builder->rsrc = get_register(rsrc);
  builder->is_immediate = is_immediate(arg2);
  if (builder->is_immediate) {
    builder->imm = get_imm(arg2);
  } else {
    builder->rsrc2 = get_register(arg2);
  }
  if (do_shift) {
    builder->shift = get_shift(tokens[shift]);
    builder->shift_amount = get_imm(tokens[shift_amount]);
  }
  builder->sf = get_sf(rsrc);
}

// For ADD(S), SUB(S), AND(S), BIC(S), EOR, ORR, EON, ORN
void gen_al(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], tokens[2], tokens[3], num_tokens == 6, 4, 5, tokens);
}

// For CMP, CMN and TST
void cmp(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, rzr, tokens[1], tokens[2], num_tokens == 5, 3, 4, tokens);
}

// For MOV, MVN, NEG(S)
void neg(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], rzr, tokens[2], num_tokens == 5, 3, 4, tokens);
}

void mov(instr_t *builder, char **tokens, int num_tokens) {
  al(builder, tokens[1], rzr, tokens[2], num_tokens == 5, 3, 4, tokens);
  builder->sf = get_sf(tokens[1]);
  builder->shift_amount /= 16;
}

void mul(instr_t *builder, char **tokens, int num_tokens, char has_rsrc3) {
  builder->rdest = get_register(tokens[1]);
  builder->rsrc = get_register(tokens[2]);
  builder->rsrc2 = get_register(tokens[3]);
  builder->rsrc3 = get_register(has_rsrc3 ? tokens[4] : rzr);
  builder->sf = get_sf(tokens[2]);
}

void mem(instr_t *builder, char **tokens, int num_tokens) {
  builder->rdest = get_register(tokens[1]);
  builder->sf = get_sf(tokens[1]);
  int rem = remove_bracket(tokens[2]);
  builder->rsrc = get_register(tokens[2] + 1);
  if (rem) {
    if (num_tokens == 4) {
      builder->imm = get_imm(tokens[3]);
      builder->memory_access = POST;
      return;
    }
    builder->memory_access = UNS;
    return;
  }
  remove_bracket(tokens[3]);
  if (is_immediate(tokens[3])) {
    builder->imm = get_imm(tokens[3]);
    if (num_tokens == 4) {
      builder->memory_access = UNS;
      builder->imm /= (builder->sf ? eight : four);
      return;
    }
    builder->memory_access = PRE;
  } else {
    builder->rsrc2 = get_register(tokens[3]);
    builder->memory_access = REG;
  }
}

//sets up the variable that is correct for different types of instruction
instr_t parse_line(char **tokens, int num_tokens, int curr_addr, SymbolTable_t *table) {
  instr_t builder = {0};

  switch (HASH(tokens[0])) {
    case ADD_H: // add no flags
      builder.type = ADD;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ADDS_H: //add with flag
      builder.type = ADDS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case SUB_H: //sub without flag
      builder.type = SUB;
      gen_al(&builder, tokens, num_tokens);
      break;
    case SUBS_H: //sub with flag
      builder.type = SUBS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case CMP_H: //compare 
      builder.type = SUBS;
      cmp(&builder, tokens, num_tokens);
      break;
    case CMN_H: //compare negate
      builder.type = ADDS;
      cmp(&builder, tokens, num_tokens);
      break;
    case NEG_H: //negate without flag
      builder.type = SUB;
      neg(&builder, tokens, num_tokens);
      break;
    case NEGS_H://negate with flaga
      builder.type = SUBS;
      neg(&builder, tokens, num_tokens);
      break;
    case AND_H: //and without flag
      builder.type = AND;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ANDS_H: //and with flag
      builder.type = ANDS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case BIC_H: //bit clear without flag
      builder.type = BIC;
      gen_al(&builder, tokens, num_tokens);
      break;
    case BICS_H: //bit clear with flag
      builder.type = BICS;
      gen_al(&builder, tokens, num_tokens);
      break;
    case EOR_H: //XOR
      builder.type = EOR;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ORR_H: //OR
      builder.type = ORR;
      gen_al(&builder, tokens, num_tokens);
      break;
    case EON_H: //XOR NOT
      builder.type = EON;
      gen_al(&builder, tokens, num_tokens);
      break;
    case ORN_H: //OR NOT
      builder.type = ORN;
      gen_al(&builder, tokens, num_tokens);
      break;
    case TST_H: //test bits
      builder.type = ANDS;
      cmp(&builder, tokens, num_tokens);
      break;
    case MOVK_H: //move wide with keep
      builder.type = MOVK;
      mov(&builder, tokens, num_tokens);
      break;
    case MOVN_H: //move wide with not
      builder.type = MOVN;
      mov(&builder, tokens, num_tokens);
      break;
    case MOVZ_H: //move wide with zero
      builder.type = MOVZ;
      mov(&builder, tokens, num_tokens);
      break;
    case MOV_H: //move register
      builder.type = ORR;
      neg(&builder, tokens, num_tokens);
      break;
    case MVN_H: //move negate
      builder.type = ORN;
      neg(&builder, tokens, num_tokens);
      break;
    case MADD_H: //multiply add
      builder.type = MADD;
      mul(&builder, tokens, num_tokens, 1);
      break;
    case MSUB_H: //multiply sub
      builder.type = MSUB;
      mul(&builder, tokens, num_tokens, 1);
      break;
    case MUL_H: //multiple
      builder.type = MADD;
      mul(&builder, tokens, num_tokens, 0);
      break;
    case MNEG_H: //multiply negate
      builder.type = MSUB;
      mul(&builder, tokens, num_tokens, 0);
      break;
    case B_H: //unconditional branch using mem address
      builder.type = B;
      builder.imm = lookup_symbol(table, tokens[1])->address - curr_addr - 1;
      break;
    case BCOND_H: //conditional branch
      builder.type = BCOND;
      builder.imm = lookup_symbol(table, tokens[2])->address - curr_addr - 1;
      builder.cond = get_condition(tokens[1]);
      break;
    case BR_H: //unconditional branch using register 
      builder.type = BR;
      builder.rsrc = get_register(tokens[1]);
      break;
    case STR_H: //store from register
      builder.type = STR;
      mem(&builder, tokens, num_tokens);
      break;
    case LDR_H: //load into register
      builder.type = LDR;
      if (tokens[2][0] == left_squ_bra) {
        mem(&builder, tokens, num_tokens);
        break;
      }
      builder.rdest = get_register(tokens[1]);
      builder.imm = lookup_symbol(table, tokens[2])->address - curr_addr - 1;
      builder.sf = get_sf(tokens[1]);
      builder.memory_access = LIT;
      break;
    case SPECIAL_H: //label and halt
      builder.type = INT;
      if (strcmp(tokens[1], int_str) != 0) {
        break;
      }
      if (tokens[2][1] == x_char) {
        builder.special = (int)strtol(tokens[2] + 2, NULL, sixteen);
        break;
      }
      builder.special = atoi(tokens[2]);
      break;
    default: //no matches, input is wrong
      fprintf(stderr, "Invalid instruction: %s\n", tokens[0]);
      exit(EXIT_FAILURE);
  }

  return builder;
}

//parser
void parse(char *assembly, instr_t **instrs, int *instrs_count) {
  int num_lines;
  char **lines = split_to_tokens(assembly, &num_lines, new_line_char, 0);

  // Pass 1 : Build symbol table.
  // finds all labels and store them and their line numbers into the symbol table
  char labels[num_lines];
  SymbolTable_t *table = create_symbol_table();
  int pos = 0;
  for (int i = 0; i < num_lines; i++) {
    if ((labels[i] = is_label(lines[i]))) { 
      add_symbol(table, lines[i], pos + 1);
    } else {
      pos++;
    }
  }

  // Pass 2 : Parse instructions.
  int alloc_size = 1;
  *instrs = malloc(alloc_size * sizeof(instr_t));
  assert(instrs != NULL);

  *instrs_count = 0;
  int curr_addr;
  for (int i = 0; i < num_lines; i++) {
    if (!labels[i]) {
      int num_tokens;
      // printf("%s\n", lines[i]);
      char **tokens = split_to_tokens(lines[i], &num_tokens, split_tokens, 1);

      instr_t instr = parse_line(tokens, num_tokens, curr_addr++, table);

      //increase sizeof memory that stores instructions if necessary.
      if (*instrs_count >= alloc_size) {
        alloc_size *= 2;
        *instrs = realloc(*instrs, alloc_size * sizeof(instr_t));
        assert(instrs != NULL);
      }
      (*instrs)[(*instrs_count)++] = instr;

      free_tokens(tokens, num_tokens);
    }
  }
  //free memory
  free_SymbolTable(table);
  free_tokens(lines, num_lines);
}