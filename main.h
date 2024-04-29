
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
SDL_Texture* SDL_CreateTexture(SDL_Renderer* renderer,
                               Uint32        format,
                               int           access,
                               int           w,
                               int           h);
void SDL_DestroyTexture(SDL_Texture* texture);
int SDL_SetRenderTarget(SDL_Renderer* renderer,
                        SDL_Texture*  texture);
SDL_Texture* SDL_GetRenderTarget(SDL_Renderer* renderer);
int SDL_RenderCopy(SDL_Renderer*   renderer,
                   SDL_Texture*    texture,
                   const SDL_Rect* srcrect,
                   const SDL_Rect* dstrect);
SDL_Surface* IMG_Load(const char *file);


typedef struct {
    int x, y; // Position du mob
    SDL_Texture* texture; // Texture du mob
} Mob;



   
   
                            