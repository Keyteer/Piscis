#include <stdio.h>
#include <SDL2/SDL.h>

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

typedef struct
{
	SDL_Rect SDL;
	int dy;
	int dx;
} SDL_Rect_dinamico;

void movimiento(SDL_Rect_dinamico *obj)
{
	obj->SDL.y += obj->dy;
	obj->SDL.x += obj->dx;
}

SDL_Rect_dinamico *init_tuberias(int tubs, int velocidad)
{
	SDL_Rect_dinamico *tuberia = malloc(sizeof(SDL_Rect_dinamico) * tubs);

	for (int i = 0; i < tubs; i++)
	{
		tuberia[i].SDL.w = 40;
		tuberia[i].SDL.h = SCREEN_HEIGHT;
		tuberia[i].SDL.y = SCREEN_HEIGHT;
		tuberia[i].dy = 0;
		tuberia[i].dx = -velocidad;
	}

	return (tuberia);
}

void spawn_tuberias(int p, int espacio, SDL_Rect_dinamico *tub)
{
	tub[0].SDL.y = p - SCREEN_HEIGHT;
	tub[1].SDL.y = p + espacio;
	tub[0].SDL.x = SCREEN_WIDTH;
	tub[1].SDL.x = SCREEN_WIDTH;
}

int main(int argc, char const *argv[])
{
	SDL_Window *window;
	SDL_Surface *surf;

	SDL_Init(SDL_INIT_EVERYTHING);

	window = SDL_CreateWindow("test", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	surf = SDL_GetWindowSurface(window);

	const int mvframe = 3;

	int turn = 0;
	int tubs = 6;
	int velocidad = -5;
	int tmrespawn = (SCREEN_WIDTH + 50) * mvframe / (tubs * (-velocidad) / 2); //(SCREEN_WIDTH + 50) / (tubs/2) / (velocidad / mvframe)
	SDL_Rect_dinamico *tuberia = init_tuberias(tubs, velocidad);
	for (int i = 0; i < tubs; i++)
	{
		tuberia[i].SDL.w = 50;
		tuberia[i].SDL.h = SCREEN_HEIGHT;
		tuberia[i].SDL.y = SCREEN_HEIGHT;
		tuberia[i].dy = 0;
		tuberia[i].dx = velocidad;
	}

	SDL_Event ev;
	const unsigned char *key = SDL_GetKeyboardState(NULL);
	_Bool quit = 0;
	int frame = 0;

	surf = SDL_GetWindowSurface(window);

	while (!quit)
	{
		SDL_PollEvent(&ev);

		if (ev.type == SDL_QUIT)
		{
			quit = 1;
		}

		if (ev.type == SDL_KEYDOWN || ev.type == SDL_KEYUP)
		{
		}

		if (frame % 10 == 0)
			printf("%d %d  down:%d  up:%d    frame:%d\n", key[SDL_SCANCODE_N], key[SDL_SCANCODE_M], (ev.type == SDL_KEYDOWN), (ev.type == SDL_KEYUP), frame);

		if (frame % tmrespawn == 0)
		{
			// printf("%d\n", frame % (tmrespawn * (tubs / 2)) / tmrespawn);
			spawn_tuberias(rand() % (SCREEN_HEIGHT - 60 - 140) + 30, 140, &tuberia[(frame % (tmrespawn * (tubs / 2)) / tmrespawn) * 2]);
		}

		if (frame % mvframe == 0)
		{
			for (int i = 0; i < tubs; i++)
			{
				movimiento(&tuberia[i]);
			}
		}

		frame++;

		SDL_FillRect(surf, NULL, 0xff7700);

		for (int i = 0; i < tubs; i++)
		{
			SDL_FillRect(surf, &tuberia[i].SDL, 0xffffff);
		}

		SDL_UpdateWindowSurface(window);
	}

	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}