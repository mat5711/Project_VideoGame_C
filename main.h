
int SDL_Init(Uint32 flags);
void SDL_Quit(void);
const char* SDL_GetError(void);
SDL_Window* SDL_CreateWindow(const char* title,
                             int         x,
                             int         y,
                             int         w,
                             int         h,
                             Uint32      flags);
void SDL_Delay(Uint32 ms);
void SDL_DestroyWindow(SDL_Window* window);
void SDL_SetWindowPosition(SDL_Window* window,
                           int         x,
                           int         y);
SDL_Renderer* SDL_CreateRenderer(SDL_Window* window,
                                 int         index,
                                 Uint32      flags);
void SDL_DestroyRenderer(SDL_Renderer* renderer);
