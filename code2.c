// compilar con gcc code.c -lSDL2 -lSDL2_image

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include "SDL2/SDL_image.h"

const int SCREEN_WIDTH = 1024;
const int SCREEN_HEIGHT = 768;
SDL_Renderer *rend;

SDL_Texture *txtrOver(SDL_Texture *txtr1, SDL_Texture *txtr2)
{
	Uint32 pixelFormat;
	int access, w, h;
	SDL_QueryTexture(txtr1, &pixelFormat, &access, &w, &h);

	SDL_Texture *txtrFnl = SDL_CreateTexture(rend, pixelFormat, SDL_TEXTUREACCESS_TARGET, w, h);

	SDL_SetRenderTarget(rend, txtrFnl);

	SDL_RenderCopy(rend, txtr1, NULL, NULL);
	SDL_RenderCopy(rend, txtr2, NULL, NULL);

	SDL_SetRenderTarget(rend, NULL);
	SDL_RenderPresent(rend);

	SDL_DestroyTexture(txtr1);
	SDL_DestroyTexture(txtr2);

	return txtrFnl;
}

int main(int argc, char const *argv[])
{
	IMG_Init(IMG_INIT_PNG);
	SDL_Window *window = NULL;			  // ventana principal
	SDL_Surface *screenSurface = NULL; // superficie principal.

	const unsigned char *key;
	key = SDL_GetKeyboardState(NULL);

	if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
	{
		printf("Error de SDL\n");
	}
	else
	{ // SDL se inicia correctamente
		// crear ventana
		window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
		screenSurface = SDL_GetWindowSurface(window); // obtiene la superficie de la ventana
		SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0xFF, 0xFF, 0xAA));
		SDL_UpdateWindowSurface(window);

		if (window == NULL)
		{
			printf("La ventana no se pudo iniciar\n");
		}

		else
		{ // ventana inicio correctamente

			rend = SDL_CreateRenderer(window, -1, 0);
			bool quit = false;

			SDL_Texture *spriteCar = NULL;
			SDL_Surface *temp = IMG_Load("fondo_850X480.png");
			spriteCar = SDL_CreateTextureFromSurface(rend, temp);
			SDL_FreeSurface(temp);

			temp = IMG_Load("tuberia.png");
			spriteCar = txtrOver(spriteCar, SDL_CreateTextureFromSurface(rend, temp));
			SDL_FreeSurface(temp);

			Uint32 pixelFormat;
			int access, w, h;

			SDL_QueryTexture(spriteCar, &pixelFormat, &access, &w, &h);

			printf("%s %d %d %d\n", SDL_GetPixelFormatName(pixelFormat), access, w, h);

			SDL_Rect windowRect; // hitbox
			windowRect.x = 50;
			windowRect.y = 50;
			windowRect.w = 850;
			windowRect.h = 480;

			/*SDL_Rect textureRect;
			textureRect.x = 0;
			textureRect.y = 0;

			SDL_QueryTexture(spriteCar, NULL, NULL, &textureRect.w, &textureRect.h);*/

			int count = 0;

			SDL_BlitSurface(IMG_Load("fondo_1024X768.png"), NULL, screenSurface, NULL);
			SDL_UpdateWindowSurface(window);

			SDL_Event e; // aqui se guyarda el "evento", un click o pulsar una tecla.
			while (!quit)
			{
				SDL_PollEvent(&e);

				if (e.type == SDL_QUIT)
				{
					quit = true;
				}

				if (key[SDL_SCANCODE_W])
				{
					windowRect.y -= 10;
				}
				if (key[SDL_SCANCODE_A])
				{
					windowRect.x -= 10;
				}
				if (key[SDL_SCANCODE_S])
				{
					windowRect.y += 10;
				}
				if (key[SDL_SCANCODE_D])
				{
					windowRect.x += 10;
				}
				if (key[SDL_SCANCODE_SPACE])
				{
					windowRect.y -= 80;
				}

				if (count % 10 == 0)
				{
					SDL_SetRenderDrawColor(rend, 43, 213, 1, 0);
					SDL_RenderClear(rend);
					SDL_RenderCopy(rend, spriteCar, NULL, &windowRect);
					SDL_RenderPresent(rend);
				}
			}
		}
	}

	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}