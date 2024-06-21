#include "tokenizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

//replaces ! with a space
void preprocess(char *str) {
  int len = strlen(str);
  for (int i = 0; i < len; i++) {
    if (str[i] == exclamation_mark) {
      memmove(&str[i + 1], &str[i], (len++) - i);
      str[i++] = space;
    }
  }
}

//splits each line into its individual components
char **split_to_tokens(char *str, int *num_tokens, const char *delims, char split_dots) {
  preprocess(str);
  printf("CALL split_to_tokens()\n");

  int capacity = 1;
  int count = 0;
  char **tokens = (char **)malloc(sizeof(char *));

  assert(tokens != NULL);

  char *token = strtok((char *)str, delims);
  //while there is still another line
  while (token != NULL) {
    if (split_dots) {
      char *dot_ptr = token;
      //while still splitable
      while ((dot_ptr = strpbrk(dot_ptr, split_char)) != NULL) {
        char temp[temp_size];
        strncpy(temp, token, dot_ptr - token + 1);
        assert(temp != NULL);
        temp[dot_ptr - token + 1] = end_str_char;
        tokens[count] = strdup(temp);

        assert(tokens[count] != NULL);

        count++;
        token = dot_ptr + 1;
        dot_ptr++;
      }
    }

    //if there is still a nextline
    if (*token != end_str_char) {
      tokens[count] = strdup(token);
      assert(tokens[count] != NULL);
      count++;
    }

    //check malloced space still sufficient
    if (count >= capacity) {
      capacity *= capacity_scale;
      printf(" capacity: %d\n", capacity);
      tokens = realloc(tokens, capacity * sizeof(char *));
      assert(tokens != NULL);
    }
    token = strtok(NULL, delims);
  }

  *num_tokens = count;
  return tokens;
}

//freeing
void free_tokens(char **tokens, int num_tokens) {
  for (int i = 0; i < num_tokens; i++) {
    free(tokens[i]);
  }
  free(tokens);
}
