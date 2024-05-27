char **split_to_tokens(const char *str, int *num_tokens, const char *delims, char split_dots);
void free_tokens(char **tokens, int num_tokens);