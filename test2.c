#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "SDL2/SDL_image.h"
#include "SDL2/SDL_ttf.h"
#include <math.h>

typedef struct
{
	SDL_Texture *texture;
	SDL_Rect SDL;
	int dy;
	int dx;
	double O, dO;
} SDL_Rect_dinamico;

int main(int argc, char const *argv[])
{
	SDL_Rect_dinamico *floppa = malloc(sizeof(SDL_Rect_dinamico));
	int velocidad = 4;

	floppa->dx = -4;
	floppa->dy = 1;

	printf("%f %d\n", (double)floppa->dy / (velocidad + floppa->dx), isnan((double)floppa->dy / (velocidad + floppa->dx)));
	return 0;
}
