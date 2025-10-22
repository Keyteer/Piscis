#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include <math.h>
#include "SDL2/SDL_image.h"
#include "SDL2/SDL_ttf.h"

const int SCREEN_WIDTH = 850;
const int SCREEN_HEIGHT = 480;

SDL_Renderer *rend;

typedef struct
{
	SDL_Texture *texture;
	SDL_Rect SDL;
	int dy;
	int dx;
	double O, dO;
} SDL_Rect_dinamico;

typedef struct
{
	SDL_Texture **texture;
	SDL_Rect *SDL;
} rectxt;

double radToDegr(double rad)
{
	if (isnan(rad) != 0)
		return 0;

	return ((rad / 3.14159265359) * 180);
}

SDL_Color *dcolor(unsigned hexAlpha)
{
	SDL_Color *col = malloc(sizeof(SDL_Color));
	col->a = hexAlpha & 0xff;
	col->b = (hexAlpha & 0xff00) / 0x100;
	col->g = (hexAlpha & 0xff0000) / 0x10000;
	col->r = (hexAlpha & 0xff000000) / 0x1000000;

	return (col);
}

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

SDL_Texture *textext(char *text, TTF_Font *font, unsigned hexAlpha)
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

void movimiento(SDL_Rect_dinamico *obj)
{
	obj->SDL.y += obj->dy;
	obj->SDL.x += obj->dx;
	obj->O += obj->dO;
}

void rendRect(SDL_Rect_dinamico obj)
{
	if (SDL_RenderCopyEx(rend, obj.texture, NULL, &obj.SDL, obj.O, NULL, SDL_FLIP_NONE) != 0)
		printf("render error SDL_GetError:%s", SDL_GetError());
}

void init_digits(rectxt *digits)
{
	digits->texture = malloc(sizeof(SDL_Texture *) * 10);
	digits->SDL = malloc(sizeof(SDL_Rect) * 20);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 500);
	if (font == NULL)
		printf("Error carga de fuente\n");

	for (char i[2] = {'0', '\0'}; i[0] <= '9'; i[0]++)
	{
		digits->texture[i[0] - '0'] = textext(i, font, 0xFFFFFFFF);
	}
}

SDL_Rect_dinamico *init_tuberias(int tubs, int velocidad, SDL_Texture *txtr[3])
{
	SDL_Rect_dinamico *tuberia = malloc(sizeof(SDL_Rect_dinamico) * tubs);

	SDL_Surface *temp;
	temp = IMG_Load("tuberia.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	txtr[0] = SDL_CreateTextureFromSurface(rend, temp);
	SDL_FreeSurface(temp);

	temp = IMG_Load("tuberia_rota.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	txtr[1] = SDL_CreateTextureFromSurface(rend, temp);
	SDL_FreeSurface(temp);

	temp = IMG_Load("tuberia_rota_oscura.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	txtr[2] = SDL_CreateTextureFromSurface(rend, temp);
	SDL_FreeSurface(temp);

	for (int i = 0; i < tubs; i++)
	{
		tuberia[i].texture = txtr[0];
		tuberia[i].SDL.w = 40;
		tuberia[i].SDL.h = SCREEN_HEIGHT;
		tuberia[i].SDL.y = SCREEN_HEIGHT;
		tuberia[i].SDL.x = SCREEN_WIDTH * 2;
		tuberia[i].dy = 0;
		tuberia[i].dx = -velocidad;
		tuberia[i].O = 0;
		tuberia[i].dO = 0;
	}

	return (tuberia);
}

SDL_Rect_dinamico *init_floppa()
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
	floppa->O = -20;
	floppa->dO = 0;

	SDL_FreeSurface(temp);
	return floppa;
}

void init_fondo(rectxt *fondo)
{
	fondo->SDL = malloc(sizeof(SDL_Rect));
	fondo->texture = malloc(sizeof(SDL_Texture *));

	SDL_Surface *temp;
	temp = IMG_Load("fondo_1412X768.png");
	if (!temp)
	{
		printf("Error al cargar imagen");
	}

	*fondo->texture = SDL_CreateTextureFromSurface(rend, temp);
	SDL_QueryTexture(*fondo->texture, NULL, NULL, &fondo->SDL->w, &fondo->SDL->h);
	fondo->SDL->y = SCREEN_HEIGHT - fondo->SDL->h;
	fondo->SDL->x = 0;

	SDL_FreeSurface(temp);
}

void init_rects(int tubs, int velocidad, SDL_Rect_dinamico **floppa, SDL_Rect_dinamico **tuberia, SDL_Texture *txtr[3])
{
	*floppa = init_floppa();
	*tuberia = init_tuberias(tubs, velocidad, txtr);
}

void init_main_menu(rectxt *menu)
{
	int n = 3;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	strcpy(text[0], "JUGAR");
	strcpy(text[1], "eliminar puntaje maximo");
	strcpy(text[2], "salir");

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 500);
	if (font == NULL)
		printf("Error carga de fuente\n");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(text[i], font, 0x000000FF);

	/*TTF_CloseFont(font);

	font = NULL;
	font = TTF_OpenFont("Deep Shadow Over.ttf", 500);
	if (font == NULL)
		printf("Error carga de fuente\n");

	for (int i = 0; i < n; i++)
		menu->texture[i] = txtrOver(menu->texture[i], textext(text[i], font, 0xFF7700FF));

	menu->SDL = malloc(sizeof(SDL_Rect) * n);*/

	for (int i = 0; i < n; i++)
	{
		menu->SDL[i].h = (SCREEN_HEIGHT - 200) / n;
		menu->SDL[i].w = 280;
		menu->SDL[i].y = menu->SDL[i].h * i + 200;
		menu->SDL[i].x = SCREEN_WIDTH / 2 - menu->SDL[i].w / 2;
	}

	menu->SDL[1].w = 500;
	menu->SDL[1].x = SCREEN_WIDTH / 2 - menu->SDL[1].w / 2;

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);
}

void init_dificulty_menu(rectxt *menu)
{

	int n = 4;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 500);
	if (font == NULL)
		printf("Error carga de fuente\n");

	strcpy(text[0], "iniciado");
	strcpy(text[1], "avanzado");
	strcpy(text[2], "experto");
	strcpy(text[3], "volver");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(text[i], font, 0x0000FFFF);

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);

	menu->SDL = malloc(sizeof(SDL_Rect) * n);

	for (int i = 0; i < n; i++)
	{
		menu->SDL[i].h = (SCREEN_HEIGHT - 20) / n - 10;
		menu->SDL[i].w = SCREEN_WIDTH / 2 - 60;
		menu->SDL[i].y = (SCREEN_HEIGHT - 20) / n * i + 10 + 5 * i;
		menu->SDL[i].x = SCREEN_WIDTH / 4 + 30;
	}
}

void init_deth_menu(rectxt *menu)
{

	int n = 2;
	menu->texture = malloc(sizeof(SDL_Texture *) * n);
	char **text = malloc(sizeof(char *) * n);
	for (int i = 0; i < n; i++)
		text[i] = malloc(sizeof(char) * 69);

	TTF_Font *font = NULL;
	font = TTF_OpenFont("tf2build.ttf", 500);
	if (font == NULL)
		printf("Error carga de fuente\n");

	strcpy(text[0], "reiniciar");
	strcpy(text[1], "menu");

	for (int i = 0; i < n; i++)
		menu->texture[i] = textext(text[i], font, 0x0000FFFF);

	TTF_CloseFont(font);
	for (int i = 0; i < n; i++)
		free(text[i]);
	free(text);

	menu->SDL = malloc(sizeof(SDL_Rect) * n);

	for (int i = 0; i < n; i++)
	{
		menu->SDL[i].h = (SCREEN_HEIGHT - 20) / (n + 1) - 10;
		menu->SDL[i].w = SCREEN_WIDTH / 2 - 60;
		menu->SDL[i].y = (SCREEN_HEIGHT - 20) / (n + 1) * (i + 1) + 10 + 5 * i;
		menu->SDL[i].x = SCREEN_WIDTH / 4 + 30;
	}
}

void close_menu(rectxt menu, int n)
{
	for (int i = 0; i < n; i++)
		SDL_DestroyTexture(menu.texture[i]);
	free(menu.texture);
	free(menu.SDL);
}

int selectSwitch(int a, int d)
{
	if (a >= 0)
		return (a % d);
	if (a < 0 && a % d == 0)
		return 0;
	else
		return (d + a % d);
}

int selection(rectxt menu, int n, int *select, _Bool *press)
{
	SDL_SetRenderDrawColor(rend, 0, 0, 0, 180);

	for (int i = 0; i < n; i++)
	{
		if (selectSwitch(*select, n) == i)
		{
			SDL_RenderFillRect(rend, menu.SDL + i);
		}

		SDL_RenderCopy(rend, menu.texture[i], NULL, menu.SDL + i);
	}

	if (*press)
	{
		int retrn = selectSwitch(*select, n);
		*press = 0;
		*select = 0;
		close_menu(menu, n);
		return retrn;
	}

	return -1;
}

void score(rectxt dig, int pts, int ptsMax, int letraTmno, int yPos)
{
	int size = contDigits(pts);
	for (int i = 0; i < (size + (!size)); i++)
	{
		dig.SDL[i].h = letraTmno;
		dig.SDL[i].w = letraTmno / 2;
		dig.SDL[i].y = yPos;
		dig.SDL[i].x = SCREEN_WIDTH / 2 - dig.SDL[0].w * (size + (!size)) / 2 + i * dig.SDL[0].w;

		SDL_RenderCopy(rend, dig.texture[extractDigit(pts, size - i)], NULL, dig.SDL + i);
	}

	size = contDigits(ptsMax);
	for (int i = 0; i < (size + (!size)); i++)
	{
		dig.SDL[i + 10].h = letraTmno / 2;
		dig.SDL[i + 10].w = letraTmno / 4;
		dig.SDL[i + 10].y = yPos + dig.SDL[0].h;
		dig.SDL[i + 10].x = SCREEN_WIDTH / 2 - dig.SDL[10].w * (size + (!size)) / 2 + i * dig.SDL[10].w;

		SDL_RenderCopy(rend, dig.texture[extractDigit(ptsMax, size - i)], NULL, dig.SDL + i + 10);
	}
}

void spawn_tuberias(int p, int espacio, SDL_Rect_dinamico *tub)
{
	tub[0].SDL.y = p - SCREEN_HEIGHT;
	tub[1].SDL.y = p + espacio;
	tub[0].SDL.x = SCREEN_WIDTH;
	tub[1].SDL.x = SCREEN_WIDTH;
}

_Bool checkcollision(SDL_Rect a, SDL_Rect b, int flag)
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

_Bool roptura(SDL_Rect_dinamico floppa, SDL_Rect_dinamico tubSup, int espacio)
{
	tubSup.SDL.y += tubSup.SDL.h - espacio / 2 + 18;
	tubSup.SDL.h = espacio;

	if ((floppa.dx - tubSup.dx > 14) && checkcollision(floppa.SDL, tubSup.SDL, 0))
	{
		return 1;
	}
	return 0;
}

void agrietarTubs(SDL_Rect_dinamico *tuberia, SDL_Texture *tubTxtr[3], int espacio)
{
	tuberia[0].texture = tubTxtr[1];
	tuberia[1].texture = tubTxtr[1];

	tuberia[0].SDL.y += espacio / 2 + 18;
	tuberia[1].SDL.y -= espacio / 2 + 19;
}

void romperTubs(SDL_Rect_dinamico *floppa, SDL_Rect_dinamico *tuberia, SDL_Texture *tubTxtr[3])
{
	tuberia[0].texture = tubTxtr[2];
	tuberia[1].texture = tubTxtr[2];

	tuberia[0].dx = floppa->dx / 2;
	tuberia[1].dx = floppa->dx / 2;
	tuberia[0].dy = -rand() % 8;
	tuberia[1].dy = -rand() % 8;
	tuberia[0].dO = -(double)rand() / RAND_MAX * 15;
	tuberia[1].dO = (double)rand() / RAND_MAX * 15;
}

void revertirTubs(SDL_Rect_dinamico *tuberia, SDL_Texture *tubTxtr[3], int velocidad)
{
	tuberia[0].texture = tubTxtr[0];
	tuberia[1].texture = tubTxtr[0];

	tuberia[0].dx = -velocidad;
	tuberia[1].dx = -velocidad;
	tuberia[0].dy = 0;
	tuberia[1].dy = 0;
	tuberia[0].dO = 0;
	tuberia[1].dO = 0;
	tuberia[0].O = 0;
	tuberia[1].O = 0;
}

int main()
{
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

	rend = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

	SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);

	SDL_Event ev;
	int frame = 0;

	const unsigned char *key;
	key = SDL_GetKeyboardState(NULL);
	surf = SDL_GetWindowSurface(window);

	// inicializar fondo
	rectxt fondo;
	init_fondo(&fondo);

	// inicializar pajaro
	SDL_Rect_dinamico *floppa;

	// cada cuantos frames se mueven las cosas
	int mvframe = 4;

	int velocidad = 4;		  // velocidad de las tuberias respecto a la pantalla
	int tubs = 6;				  // cantidad de tuberias(tiene que ser par)
	int espacio = 170;		  // espacio entre tuberias
	int probilidadGrieta = 8; // probabilidad de tuberias agrietadas (100%/probilidadGrieta)

	// frames que pasan entre el spawneo de cada tuberia
	int tmrespawn = 2000;

	// inicializar tuberias
	SDL_Rect_dinamico *tuberia;
	SDL_Texture *tubTxtr[3];

	int select = 0, estado = 0, pts, ptsMax[3], dificultad;
	_Bool press = 0;

	FILE *ptrPtsMax = fopen("score.txt", "r+");
	if (ptrPtsMax == NULL)
	{
		ptsMax[0] = 0;
		ptsMax[1] = 0;
		ptsMax[2] = 0;
	}
	else if (fscanf(ptrPtsMax, "%d %d %d", ptsMax, ptsMax + 1, ptsMax + 2) != 3)
	{
		ptsMax[0] = 0;
		ptsMax[1] = 0;
		ptsMax[2] = 0;
	}

	rectxt menu;
	init_main_menu(&menu);

	rectxt digit;
	init_digits(&digit);

	while (!quit)
	{
		while (SDL_PollEvent(&ev))
		{
			if (ev.type == SDL_QUIT)
				quit = 1;

			if (ev.type == SDL_KEYDOWN)
			{
				if (key[SDL_SCANCODE_UP] || key[SDL_SCANCODE_W])
					select--;
				if (key[SDL_SCANCODE_DOWN] || key[SDL_SCANCODE_S])
					select++;
				if ((key[SDL_SCANCODE_SPACE] || key[SDL_SCANCODE_RETURN]) && estado != 3)
					press = 1;
			}
		}

		if (estado == 0)
		{
			SDL_RenderCopy(rend, *fondo.texture, NULL, fondo.SDL);
			switch (selection(menu, 3, &select, &press))
			{
			case 0:
				init_dificulty_menu(&menu);
				estado = 1;
				break;

			case 1:
				init_main_menu(&menu);
				ptsMax[0] = 0;
				ptsMax[1] = 0;
				ptsMax[2] = 0;
				break;

			case 2:
				quit = 1;
				break;
			}
		}

		if (estado == 1)
		{
			SDL_RenderCopy(rend, *fondo.texture, NULL, fondo.SDL);

			switch (selection(menu, 4, &select, &press))
			{
			case 0:
				velocidad = 4;
				tubs = 6;
				espacio = 170;
				probilidadGrieta = 8;
				dificultad = 0;
				init_rects(tubs, velocidad, &floppa, &tuberia, tubTxtr);
				tmrespawn = (SCREEN_WIDTH + tuberia[0].SDL.w + 200) * mvframe / (tubs * velocidad / 2);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 1:
				velocidad = 5;
				tubs = 6;
				espacio = 140;
				probilidadGrieta = 5;
				dificultad = 1;
				init_rects(tubs, velocidad, &floppa, &tuberia, tubTxtr);
				tmrespawn = (SCREEN_WIDTH + tuberia[0].SDL.w) * mvframe / (tubs * velocidad / 2);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 2:
				velocidad = 7;
				tubs = 8;
				espacio = 100;
				probilidadGrieta = 4;
				dificultad = 2;
				init_rects(tubs, velocidad, &floppa, &tuberia, tubTxtr);
				tmrespawn = (SCREEN_WIDTH + tuberia[0].SDL.w + 100) * mvframe / (tubs * velocidad / 2);
				pts = 0;
				frame = 0;
				estado = 3;
				break;
			case 3:
				init_main_menu(&menu);
				estado = 0;
				break;
			}
		}

		if (estado == 3)
		{

			if (frame % mvframe == 0)
			{
				int flagdx = 0;

				if (key[SDL_SCANCODE_LEFT] || key[SDL_SCANCODE_A])
					flagdx = -1;

				if (key[SDL_SCANCODE_RIGHT] || key[SDL_SCANCODE_D])
					flagdx = +1;

				if (key[SDL_SCANCODE_SPACE])
					floppa->dy = -13;

				floppa->dx = (100 - floppa->SDL.x) / 6; // movimiento lateral floppa

				floppa->dx += 15 * flagdx;

				floppa->dO = (radToDegr(atan((double)floppa->dy / (velocidad + floppa->dx))) - floppa->O - 20) / 3; // movimiento rotacional floppa

				if (floppa->dO > 13) // limitacion velocidad rotacional
					floppa->dO = 13;
				if (floppa->dO < -13)
					floppa->dO = -13;

				// Floating point exception
				movimiento(floppa); // movimiento floppa

				for (int i = 0; i < tubs; i++)
				{
					movimiento(tuberia + i); // aplicar movimiento a todas la tuberias

					if (i % 2 == 0 && tuberia[i].texture == tubTxtr[1]) // roptura
						if (roptura(*floppa, tuberia[i], espacio))
						{
							pts++;
							if (pts > ptsMax[dificultad])
								ptsMax[dificultad] = pts;

							romperTubs(floppa, tuberia + i, tubTxtr);
						}

					if (checkcollision(tuberia[i].SDL, floppa->SDL, 2 - i % 2) && tuberia[i].texture != tubTxtr[2]) // colisiones
					{
						init_deth_menu(&menu);
						estado = 2;
					}

					if (tuberia[i].texture == tubTxtr[2] && tuberia[i].dy < 13) // gravead con limite 13 tuberias rotas
						tuberia[i].dy += 1;
				}

				if (floppa->SDL.x > tuberia[pts * 2 % tubs].SDL.x + tuberia[0].SDL.w)
				{
					pts++;
					if (pts > ptsMax[dificultad])
						ptsMax[dificultad] = pts;
				}

				fondo.SDL->x--; // movimiento fondo

				if (fondo.SDL->x <= -388) // reinicio fondo
				{
					fondo.SDL->x = 0;
				}

				if (floppa->dy < 13)
					floppa->dy += 1; // gravead con limite 13 floppa
			}

			if (frame % tmrespawn == 0)
			{
				int tub = (frame % (tmrespawn * (tubs / 2)) / tmrespawn) * 2;

				if (tuberia[tub].texture == tubTxtr[2] || tuberia[tub].texture == tubTxtr[1])
				{
					revertirTubs(tuberia + tub, tubTxtr, velocidad);
				}

				spawn_tuberias(rand() % (SCREEN_HEIGHT - 60 - espacio) + 30, espacio, &tuberia[tub]);

				if (rand() % probilidadGrieta == 0)
				{
					agrietarTubs(tuberia + tub, tubTxtr, espacio);
				}
			}

			if (frame % mvframe == 0)
			{
				SDL_RenderCopy(rend, *fondo.texture, NULL, fondo.SDL);
				for (int i = 0; i < tubs; i++)
					rendRect(tuberia[i]);
				rendRect(*floppa);

				score(digit, pts, ptsMax[dificultad], 60, 10);
			}

			frame++;
		}

		if (estado == 2)
		{
			SDL_RenderCopy(rend, *fondo.texture, NULL, fondo.SDL);
			for (int i = 0; i < tubs; i++)
				rendRect(tuberia[i]);
			rendRect(*floppa);

			SDL_SetRenderDrawColor(rend, 0, 0, 0, 100);
			SDL_RenderFillRect(rend, fondo.SDL);

			score(digit, pts, ptsMax[dificultad], 100, 5);

			switch (selection(menu, 2, &select, &press))
			{
			case 0:

				free(floppa);
				free(tuberia);

				init_rects(tubs, velocidad, &floppa, &tuberia, tubTxtr);

				pts = 0;
				frame = 0;

				estado = 3;
				break;

			case 1:
				free(floppa);
				free(tuberia);

				init_main_menu(&menu);

				estado = 0;
				break;
			}
		}

		SDL_RenderPresent(rend);
	}

	freopen("score.txt", "w", ptrPtsMax);
	fprintf(ptrPtsMax, "%d %d %d", ptsMax[0], ptsMax[1], ptsMax[2]);

	SDL_DestroyWindow(window);
	IMG_Quit();
	SDL_Quit();
	return 0;
}
