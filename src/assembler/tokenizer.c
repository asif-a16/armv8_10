#include "tokenizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void preprocess(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] == '!') {
            memmove(&str[i + 1], &str[i], (len++) - i); 
            str[i++] = ' ';
        }
    }
}

char **split_to_tokens(char *str, int *num_tokens, const char *delims, char split_dots) {
  preprocess(str);
  
  int capacity = 1;
  int count = 0;
  char **tokens = (char **)malloc(sizeof(char *));

  if (tokens == NULL) {
    fprintf(stderr, "Memory allocation failed\n");
    exit(EXIT_FAILURE);
  }

  char *token = strtok((char *)str, delims);
  while (token != NULL) {
    if (split_dots) {
      char *dot_ptr = token;
      while ((dot_ptr = strpbrk(dot_ptr, ".!")) != NULL) {
        char temp[256];
        strncpy(temp, token, dot_ptr - token + 1);
        temp[dot_ptr - token + 1] = '\0';
        tokens[count] = strdup(temp);
        count++;
        token = dot_ptr + 1;
        dot_ptr++;
      }
    }

    if (*token != '\0') {
      free(tokens[count]); //i hope count is always less than the size of tokens bro...
      tokens[count] = strdup(token);
      count++;
    }

    if (count >= capacity) {
      capacity *= 2;
      tokens = realloc(tokens, capacity * sizeof(char *));
      if (tokens == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        exit(EXIT_FAILURE);
      }
    }
    token = strtok(NULL, delims);
  }

  *num_tokens = count;
  return tokens;
}

void free_tokens(char **tokens, int num_tokens) {
  for (int i = 0; i < num_tokens; i++) {
    free(tokens[i]);
  }
  free(tokens);
}
