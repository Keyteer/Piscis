#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <SDL2/SDL.h>

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

int main(int argc, char const *argv[]){
	SDL_Window* window = NULL; //ventana principal
	SDL_Surface* screenSurface = NULL;  //superficie principal.


	const unsigned char* key;
	key = SDL_GetKeyboardState(NULL);


	if( SDL_Init (SDL_INIT_VIDEO) < 0 ){
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
	}
	else{ //SDL se inicia correctamente
		//crear ventana
		window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

		if(window == NULL){
			printf("La ventana no se pudo iniciar\n");
		}
		else { //ventana inicio correctamente

			bool quit = false;

			SDL_Rect car; //crea un rectangulo
			car.x = 300; //pos inicial
			car.y = 300;
			car.w = 20; //ancho y alto
			car.h = 40;

			SDL_Rect tuberia;
			tuberia.x=600;
			tuberia.y=0;
			tuberia.w = 40;
			tuberia.h = 120;

			int count=0;

			SDL_Event e; //aqui se guyarda el "evento", un click o pulsar una tecla.
			while(!quit){
				while(SDL_PollEvent(&e)){
					if(e.type == SDL_QUIT){
						quit  = true;
					}

					if(e.type == SDL_KEYDOWN){
						printf("Se pulso una tecla\n"); //eventos teclado
						if(key[SDL_SCANCODE_W]){
							car.y -= 10;
						}
						if(key[SDL_SCANCODE_A]){
							car.x -= 10;
						}
						if(key[SDL_SCANCODE_S]){
							car.y += 10;
						}
						if(key[SDL_SCANCODE_D]){
							car.x += 10;
						}
						if(key[SDL_SCANCODE_SPACE]){
							car.y -= 80;
						}


					}
				}



				if(   car.x+car.w < tuberia.x+tuberia.w  && car.x+car.h > tuberia.x   ){ //verifica colision horizontal
					if(car.y + car.h < tuberia.y + tuberia.h && car.y+car.h > tuberia.y) //verifica colision vertical
					printf("colision\n");
				}

				count++;

				if(count%20==0){  //para que no se mueva constantemente
					tuberia.x--;
					car.y+=5;
				}
				if(tuberia.x < -40){  //vuelve a aparecer por la derecha
					tuberia.x = 680;
				}


				if(car.x > 640){
					car.x = -20;
				}

				screenSurface =	 SDL_GetWindowSurface( window ); //obtiene la superficie de la ventana
				SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 0xFF, 0xFF, 0xAA )); //asigna color blanco a la superficie
				SDL_FillRect(screenSurface, &car, SDL_MapRGB(screenSurface->format, 0xAA, 0xFF, 0xFF)); //lo agrega a la superfice y lo colorea.
				SDL_FillRect(screenSurface, &tuberia, SDL_MapRGB(screenSurface->format, 0xAA, 0xAA, 0xFF)); //lo agrega a la superfice y lo colorea.

				SDL_UpdateWindowSurface(window); //actualiza la ventana


			}




		}

	}
	SDL_DestroyWindow(window);
	SDL_Quit();


	return 0;
}
