#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "SDL2/SDL_image.h"
#include "SDL2/SDL_ttf.h"

const int SCREEN_WIDTH = 850;
const int SCREEN_HEIGHT = 480;

typedef struct
{
	SDL_Texture *texture;
	SDL_Rect SDL;
	int dy;
	int dx;
} SDL_Rect_dinamico;

typedef struct
{
	SDL_Texture **texture;
	SDL_Rect *SDL;
} rectxt;

SDL_Color *dcolor(unsigned hexAlpha)
{
	SDL_Color *col = malloc(sizeof(SDL_Color));
	col->a = hexAlpha & 0xff;
	col->b = (hexAlpha & 0xff00) / 0x100;
	col->g = (hexAlpha & 0xff0000) / 0x10000;
	col->r = (hexAlpha & 0xff000000) / 0x1000000;

	return (col);
}

SDL_Texture *textext(SDL_Renderer *rend, char *text, TTF_Font *font, unsigned hexAlpha)
{
	SDL_Texture *t = NULL;
	SDL_Surface *temp = NULL;
	SDL_Color *color = dcolor(hexAlpha);

	temp = TTF_RenderText_Solid(font, text, *color);
	if (temp == NULL)
	{
		printf("Error al crear texto TTF_GetError:%s\n", TTF_GetError());
		return NULL;
	}

	t = SDL_CreateTextureFromSurface(rend, temp);
	if (temp == NULL)
		printf("Error al crear textura SDL_GetError:%s\n", SDL_GetError());

	SDL_FreeSurface(temp);

	free(color);

	return t;
}

void movimiento(SDL_Rect_dinamico *obj)
{
	obj->SDL.y += obj->dy;
	obj->SDL.x += obj->dx;
}

void rendRect(SDL_Renderer *rend, SDL_Rect_dinamico *rect)
{
	SDL_RenderCopy(rend, rect->texture, NULL, &rect->SDL);
}

int extractDigit(int num, int dig)
{
	if (dig <= 1)
		return (num % 10);
	else
		return (extractDigit(num / 10, dig - 1));
}

int contDigits(int num)
{
	if (num == 0)
		return 0;
	else
		return (1 + contDigits(num / 10));
}

void init_digits(SDL_Renderer *rend, rectxt *digits)
{
	digits->texture = malloc(sizeof(SDL_Texture *) * 10);
	digits->SDL = malloc(sizeof(SDL_Rect) * 20);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 28);
	if (font == NULL)
		printf("Error carga de fuente\n");

	for (char i[2] = {'0', '\0'}; i[0] <= '9'; i[0]++)
	{
		digits->texture[i[0] - '0'] = textext(rend, i, font, 0xFFFFFFFF);
	}
}

void spawn_tuberias(int p, int espacio, SDL_Rect_dinamico *tub)
{
	tub[0].SDL.y = p - SCREEN_HEIGHT;
	tub[1].SDL.y = p + espacio;
	tub[0].SDL.x = SCREEN_WIDTH;
	tub[1].SDL.x = SCREEN_WIDTH;
}

SDL_Rect_dinamico *init_tuberias(SDL_Renderer *rend, int tubs, int velocidad)
{
	SDL_Rect_dinamico *tuberia = malloc(sizeof(SDL_Rect_dinamico) * tubs);

	SDL_Surface *temp = IMG_Load("tuberia.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	SDL_Texture *txtr = SDL_CreateTextureFromSurface(rend, temp);

	for (int i = 0; i < tubs; i++)
	{
		tuberia[i].texture = txtr;
		tuberia[i].SDL.w = 40;
		tuberia[i].SDL.h = SCREEN_HEIGHT;
		tuberia[i].SDL.y = SCREEN_HEIGHT;
		tuberia[i].SDL.x = SCREEN_WIDTH * 2;
		tuberia[i].dy = 0;
		tuberia[i].dx = -velocidad;
	}

	SDL_FreeSurface(temp);
	return (tuberia);
}

SDL_Rect_dinamico *init_floppa(SDL_Renderer *rend)
{

	SDL_Rect_dinamico *floppa = malloc(sizeof(SDL_Rect_dinamico));

	SDL_Surface *temp = IMG_Load("bird.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}
	floppa->texture = SDL_CreateTextureFromSurface(rend, temp);

	floppa->SDL.w = 30;
	floppa->SDL.h = 30;
	floppa->SDL.y = 100;
	floppa->SDL.x = 100;
	floppa->dy = 0;
	floppa->dx = 0;

	SDL_FreeSurface(temp);
	return floppa;
}

SDL_Rect_dinamico *init_fondo(SDL_Renderer *rend)
{
	SDL_Rect_dinamico *fondo = malloc(sizeof(SDL_Rect_dinamico));

	SDL_Surface *temp;
	temp = IMG_Load("fondo_1024X768.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	fondo->texture = SDL_CreateTextureFromSurface(rend, temp);
	SDL_QueryTexture(fondo->texture, NULL, NULL, &fondo->SDL.w, &fondo->SDL.h);
	fondo->SDL.y = SCREEN_HEIGHT - fondo->SDL.h;
	fondo->SDL.x = 0;
	fondo->dy = 0;
	fondo->dx = -1;

	SDL_FreeSurface(temp);
	return fondo;
}

void init_rects(SDL_Renderer *rend, int tubs, int velocidad, SDL_Rect_dinamico **floppa, SDL_Rect_dinamico **tuberia, SDL_Rect_dinamico **fondo)
{
	*floppa = init_floppa(rend);
	*fondo = init_fondo(rend);
	*tuberia = init_tuberias(rend, tubs, velocidad);
}

void init_main_menu(SDL_Renderer *rend, rectxt *menu)
{
	int n = 2;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 28);
	if (font == NULL)
		printf("Error carga de fuente\n");

	strcpy(text[0], "estart");
	strcpy(text[1], "salirse");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(rend, text[i], font, 0x0000FFFF);

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);

	menu->SDL = malloc(sizeof(SDL_Rect) * n);
}

void init_dificulty_menu(SDL_Renderer *rend, rectxt *menu)
{

	int n = 4;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 28);
	if (font == NULL)
		printf("Error carga de fuente\n");

	strcpy(text[0], "iniciado");
	strcpy(text[1], "avanzado");
	strcpy(text[2], "experto");
	strcpy(text[3], "volver");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(rend, text[i], font, 0x0000FFFF);

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);

	menu->SDL = malloc(sizeof(SDL_Rect) * n);
}

void init_deth_menu(SDL_Renderer *rend, rectxt *menu)
{

	int n = 2;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 28);
	if (font == NULL)
		printf("Error carga de fuente\n");

	strcpy(text[0], "reiniciar");
	strcpy(text[1], "menu");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(rend, text[i], font, 0x0000FFFF);

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);

	menu->SDL = malloc(sizeof(SDL_Rect) * n);
}

void close_main_menu(rectxt menu, int n)
{
	for (int i = 0; i < n; i++)
		SDL_DestroyTexture(menu.texture[i]);
	free(menu.texture);
	free(menu.SDL);
}

int selectSwitch(int a, int d)
{
	return ((a % d) * (a >= 0) + (d - 1 + a % d) * (a < 0));
}

int selection(SDL_Renderer *rend, rectxt menu, int n, int select, _Bool *press)
{
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 150);

	for (int i = 0; i < n; i++)
	{
		menu.SDL[i].h = (SCREEN_HEIGHT - 20) / n - 10;
		menu.SDL[i].w = SCREEN_WIDTH / 2 - 60;
		menu.SDL[i].y = (SCREEN_HEIGHT - 20) / n * i + 10 + 5 * i;
		menu.SDL[i].x = SCREEN_WIDTH / 4 + 30;

		if (selectSwitch(select, n) == i)
		{
			SDL_RenderFillRect(rend, menu.SDL + i);
		}

		SDL_RenderCopy(rend, menu.texture[i], NULL, menu.SDL + i);
	}

	if (*press)
	{
		*press = 0;
		close_main_menu(menu, n);
		return selectSwitch(select, n);
	}

	return -1;
}

void score(SDL_Renderer *rend, rectxt dig, int pts, int ptsMax)
{
	int size = contDigits(pts);
	for (int i = 0; i < (size + (!size)); i++)
	{
		dig.SDL[i].h = 30;
		dig.SDL[i].w = 20;
		dig.SDL[i].y = 10;
		dig.SDL[i].x = SCREEN_WIDTH / 2 - dig.SDL[0].w * (size + (!size)) / 2 + i * dig.SDL[0].w;

		SDL_RenderCopy(rend, dig.texture[extractDigit(pts, size - i)], NULL, dig.SDL + i);
	}

	size = contDigits(ptsMax);
	for (int i = 0; i < (size + (!size)); i++)
	{
		dig.SDL[i + 10].h = 24;
		dig.SDL[i + 10].w = 16;
		dig.SDL[i + 10].y = 10 + dig.SDL[0].h;
		dig.SDL[i + 10].x = SCREEN_WIDTH / 2 - dig.SDL[10].w * (size + (!size)) / 2 + i * dig.SDL[10].w;

		SDL_RenderCopy(rend, dig.texture[extractDigit(ptsMax, size - i)], NULL, dig.SDL + i + 10);
	}
}

int checkcollision(SDL_Rect a, SDL_Rect b, int flag)
{
	int leftA, leftB;
	int rightA, rightB;
	int topA, topB;
	int bottomA, bottomB;

	leftA = a.x;
	rightA = a.x + a.w;
	topA = a.y;
	bottomA = a.y + a.h;

	leftB = b.x;
	rightB = b.x + b.w;
	topB = b.y;
	bottomB = b.y + b.h;

	if (bottomA <= topB && flag != 1)
		return 0;

	if (topA >= bottomB && flag != 2)
		return 0;

	if (rightA <= leftB && flag != 3)
		return 0;

	if (leftA >= rightB && flag != 4)
		return 0;

	return 1;
}

int main()
{
	printf("a\n");
	_Bool quit = 0;

	SDL_Window *window = NULL;
	SDL_Surface *surf;

	IMG_Init(IMG_INIT_PNG);
	TTF_Init();

	if (SDL_Init(SDL_INIT_EVERYTHING) < 0)
	{
		quit = 1;
		printf("Error de SDL");
	}

	window = SDL_CreateWindow("piscis: <|°floppa_bird°|>", 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
	// window = SDL_CreateWindow("piscis: <|°floppa_bird°|>", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

	if (window == NULL)
		quit = 1;

	SDL_Renderer *rend = SDL_CreateRenderer(window, -1, 0);

	SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

	SDL_Event ev;
	int frame = 0;

	const unsigned char *key;
	key = SDL_GetKeyboardState(NULL);
	surf = SDL_GetWindowSurface(window);

	SDL_Surface *temp;

	// inicializar fondo
	SDL_Rect_dinamico *fondo;

	int flagdx = 0;

	// inicializar pajaro
	SDL_Rect_dinamico *floppa;

	// cada cuantos frames se mueven las cosas
	int mvframe = 2;

	// velocidad y cantidad de tuberias (iniciales)
	int velocidad = 4;
	int tubs = 6;

	// frames que pasan entre el spawneo de cada tuberia
	int tmrespawn = (SCREEN_WIDTH + 40) * mvframe / (tubs * velocidad / 2);

	// inicializar tuberias

	SDL_Rect_dinamico *tuberia;

	int select = 0, estado = 0, pts, ptsMax;
	_Bool press = 0;

	FILE *ptrPtsMax = fopen("score.txt", "r+");
	if (ptrPtsMax == NULL)
		ptsMax = 0;
	else if (fscanf(ptrPtsMax, "%d", &ptsMax) != 1)
		ptsMax = 0;

	printf("ptsMax:%d\n", ptsMax);

	rectxt menu;
	init_main_menu(rend, &menu);

	rectxt digit;
	init_digits(rend, &digit);

	while (!quit)
	{
		while (SDL_PollEvent(&ev))
		{
			if (ev.type == SDL_QUIT)
				quit = 1;
			if (key[SDL_SCANCODE_UP])
				select--;
			if (key[SDL_SCANCODE_DOWN])
				select++;
			if ((key[SDL_SCANCODE_SPACE] || key[SDL_SCANCODE_RETURN]) && estado != 3)
				press = 1;
		}

		if (estado == 0)
		{
			SDL_SetRenderDrawColor(rend, 255, 255, 255, 0);
			SDL_RenderClear(rend);
			switch (selection(rend, menu, 2, select, &press))
			{
			case 0:
				printf("flagestarto\n");
				init_dificulty_menu(rend, &menu);
				estado = 1;
				break;

			case 1:
				quit = 1;
				break;
			}
		}

		if (estado == 1)
		{
			SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 0);
			SDL_RenderClear(rend);

			switch (selection(rend, menu, 4, select, &press))
			{
			case 0:
				init_rects(rend, tubs, velocidad, &floppa, &tuberia, &fondo);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 1:
				// velocidad=
				init_rects(rend, tubs, velocidad, &floppa, &tuberia, &fondo);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 2:
				// velocidad=
				init_rects(rend, tubs, velocidad, &floppa, &tuberia, &fondo);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 3:
				init_main_menu(rend, &menu);
				estado = 0;
				break;
			}
		}

		if (estado == 3)
		{
			if (key[SDL_SCANCODE_SPACE])
				floppa->dy = -10;

			if (key[SDL_SCANCODE_P])
			{
				estado = 0;
			}

			if (key[SDL_SCANCODE_LEFT] || key[SDL_SCANCODE_A])
				flagdx = -1;

			if (key[SDL_SCANCODE_RIGHT] || key[SDL_SCANCODE_D])
				flagdx = +1;

			if (frame % mvframe == 0)
			{
				for (int i = 0; i < tubs; i++) // aplicar movimiento a todas la tuberias
					movimiento(tuberia + i);

				floppa->dx = (100 - floppa->SDL.x) / 6;

				floppa->dx += flagdx * 15;

				flagdx = 0;

				movimiento(floppa);

				movimiento(fondo);

				for (int i = 0; i < tubs; i++)
				{
					if (checkcollision(tuberia[i].SDL, floppa->SDL, 2 - i % 2))
					{
						printf("colllitionFlag %d\n", i);
						estado = 2;
					}
				}

				if (floppa->SDL.x > tuberia[pts * 2 % tubs].SDL.x + tuberia[0].SDL.w)
				{
					pts++;

					if (pts > ptsMax)
						ptsMax = pts;
				}

				if (fondo->SDL.x <= SCREEN_WIDTH - fondo->SDL.w)
				{
					fondo->SDL.x = 0;
				}

				if (floppa->dy < 13)
					floppa->dy += 1; // gravead con limite 13
			}

			if (frame % tmrespawn == 0)
			{
				spawn_tuberias(rand() % (SCREEN_HEIGHT - 60 - 140) + 30, 140, &tuberia[(frame % (tmrespawn * (tubs / 2)) / tmrespawn) * 2]);
			}

			if (frame % mvframe == 0)
			{
				rendRect(rend, fondo);

				rendRect(rend, floppa);
				for (int i = 0; i < tubs; i++)
					rendRect(rend, tuberia + i);

				score(rend, digit, pts, ptsMax);
			}

			frame++;
		}

		if (estado == 2)
		{
			rendRect(rend, fondo);
			rendRect(rend, floppa);
			for (int i = 0; i < tubs; i++)
				rendRect(rend, tuberia + i);

			SDL_SetRenderDrawColor(rend, 0, 0, 0, 100);
			SDL_RenderFillRect(rend, &fondo->SDL);

			switch (selection(rend, menu, 2, select, &press))
			{
			case 0:

				free(fondo);
				free(floppa);
				free(tuberia);

				init_rects(rend, tubs, velocidad, &floppa, &tuberia, &fondo);

				frame = 0;

				estado = 3;

				press = 0;
				break;

			case 1:
				free(fondo);
				free(floppa);
				free(tuberia);

				init_main_menu(rend, &menu);

				estado = 0;

				press = 0;
				break;
			}
		}

		SDL_RenderPresent(rend);
	}

	freopen("score.txt", "w", ptrPtsMax);
	fprintf(ptrPtsMax, "%d", ptsMax);

	printf("b\n");
	SDL_DestroyWindow(window);
	IMG_Quit();
	SDL_Quit();
	return 0;
}
