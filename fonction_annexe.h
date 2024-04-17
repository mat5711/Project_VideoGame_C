int init_SDL (void);
int init_window_renderer(SDL_Window **window, SDL_Renderer **renderer);
int img_init(void);
int boutton (int xpos,int ypos,int x1,int y1,int x2,int y2);SDL_Texture* load_texture(SDL_Renderer *renderer, const char *path);
SDL_Texture* load_texture(SDL_Renderer *renderer, const char *path);
void Quit_SDL(SDL_Window *window, SDL_Renderer *renderer, SDL_Texture *texture);
