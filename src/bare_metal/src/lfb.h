
typedef struct {
  int width, height, pitch, rgb;
  unsigned char *lfb;
} lfb_t;

lfb_t lfb_init();
void lfb_showpicture(lfb_t *lfb,  int col);