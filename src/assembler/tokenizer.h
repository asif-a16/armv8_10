
#define exclamation_mark '!'
#define space ' '
#define split_char ".!"
#define temp_size 256
#define end_str_char '\0'
#define capacity_scale 2


char **split_to_tokens(char *str, int *num_tokens, const char *delims, char split_dots);
void free_tokens(char **tokens, int num_tokens);