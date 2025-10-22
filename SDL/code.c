//compilar con gcc code.c -lSDL2 -lSDL2_image

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
//#include "SDL2/SDL_image.h"

const int SCREEN_WIDTH = 1280;	
const int SCREEN_HEIGHT = 720;

int main(int argc, char const *argv[]){
	IMG_Init(IMG_INIT_PNG);
	SDL_Window* window = NULL; //ventana principal 
	SDL_Surface* screenSurface = NULL;  //superficie principal.
	

	const unsigned char* key; 
	key = SDL_GetKeyboardState(NULL);


	if( SDL_Init (SDL_INIT_EVERYTHING) < 0 ){
		printf("Error de SDL\n");
	}
	else{ //SDL se inicia correctamente
		//crear ventana
		window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN); 
		screenSurface =	 SDL_GetWindowSurface( window ); //obtiene la superficie de la ventana
		SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0xFF, 0xFF, 0xAA ));
		SDL_UpdateWindowSurface(window);

		if(window == NULL){
			printf("La ventana no se pudo iniciar\n");
		}

		else { //ventana inicio correctamente

			
			SDL_Renderer* rend = SDL_CreateRenderer(window,-1,0);
			bool quit = false;
			

		    SDL_Texture* spriteCar = NULL;
		    SDL_Surface* temp = IMG_Load("car.png");
		    spriteCar = SDL_CreateTextureFromSurface(rend, temp);
			SDL_FreeSurface(temp);


			SDL_Rect windowRect; //hitbox
			windowRect.x = 50; 
			windowRect.y = 50;
			windowRect.w = 50;
			windowRect.h = 50;

			SDL_Rect rectangulo;
			rectangulo.x = 0;       //coordenada x del rectangulo
			rectangulo.y = 0;       //coordenada y del rectangulo
			rectangulo.w = 50;     //ancho del rectangulo
			rectangulo.h = 50;     //alto del rectangulo

			SDL_Rect textureRect; 
			textureRect.x = 0;
			textureRect.y = 0;

			SDL_QueryTexture(spriteCar, NULL, NULL, &textureRect.w, &textureRect.h);
			
			int count=0;

			SDL_Event evt; //aqui se guyarda el "evento", un click o pulsar una tecla.
			while(!quit){
				while(SDL_PollEvent(&evt)){
					if(evt.type == SDL_KEYDOWN){
						if(key[SDL_SCANCODE_W]){
							// codigo a ejecutar cuando
							// se presiona la tecla W
						}
						if(key[SDL_SCANCODE_A]){
							// codigo a ejecutar cuando
							// se presiona la tecla A 
						}
						if(key[SDL_SCANCODE_S]){
							// codigo a ejecutar cuando
							// se presiona la tecla S
						}
						if(key[SDL_SCANCODE_D]){
							// codigo a ejecutar cuando
							// se presiona la tecla D
						}
						if(key[SDL_SCANCODE_SPACE]){
							// codigo a ejecutar cuando
							// se presiona la tecla ESPACIO
						}
					}
				}
				
				if(count%10==0){
					SDL_SetRenderDrawColor(rend, 255,255,255,255);
					SDL_RenderClear(rend);
					SDL_RenderCopy(rend, spriteCar, &textureRect, &windowRect);
					SDL_RenderPresent(rend);
				}		
			}
		}

	}

	SDL_DestroyWindow(window);
	SDL_Quit();


	return 0;
}