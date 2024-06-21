char *my_strcat(char *dest, const char *src) {
  char *rdest = dest;

  while (*dest)
    dest++;
  while ((*dest++ = *src++));
  return rdest;
}

int my_strcmp(char *s1, const char *s2) {
  const unsigned char *p1 = (const unsigned char *)s1;
  const unsigned char *p2 = (const unsigned char *)s2;

  while (*p1 && *p1 == *p2) ++p1, ++p2;
  return (*p1 > *p2) - (*p2 > *p1);
}

char *my_strncpy(char *dst, char *src, int n) {
  char *temp = dst;
  while ((*dst++ = *src++) && (--n));
  return temp;
}

char *my_strcpy(char *dest, const char *src) {
  char *temp = dest;
  while ((*dest++ = *src++));
  return temp;
}