
int init_SDL (void);

int init_window_renderer(SDL_Window **window, SDL_Renderer **renderer);

int img_init(void);

int boutton (int xpos,int ypos,int x1,int y1,int x2,int y2);

void print_image(SDL_Renderer *renderer, SDL_Texture *texture, SDL_Rect *dst);

int load_menu(SDL_Surface **img, SDL_Texture **texture, SDL_Renderer *renderer);

int load_choix_niveau(SDL_Surface **img, SDL_Texture **texture, SDL_Renderer *renderer);

