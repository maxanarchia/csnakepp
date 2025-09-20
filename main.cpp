#include "game.hpp"
#include "render.hpp"
#include <iostream>
#include <exception>
#include <SDL3/SDL.h>

int main() {
    try {
        Game game;
        game.init();

        Render render(500, 500, 20, 20);

        // Variabile per controllare il loop principale
        bool quit = false;
        
        while (!game.isOver() && !quit) {
            // Gestione degli eventi SDL
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    quit = true;
                }
                // Gestione input tastiera
                else if (event.type == SDL_EVENT_KEY_DOWN) {
                    switch (event.key.key) {
                        case SDLK_UP:
                            game.getSnake().setDirection(Direction::UP);
                            break;
                        case SDLK_DOWN:
                            game.getSnake().setDirection(Direction::DOWN);
                            break;
                        case SDLK_LEFT:
                            game.getSnake().setDirection(Direction::LEFT);
                            break;
                        case SDLK_RIGHT:
                            game.getSnake().setDirection(Direction::RIGHT);
                            break;
                        case SDLK_ESCAPE:
                            quit = true;
                            break;
                    }
                }
            }

            // Rendering e aggiornamento del gioco
            render.clear();

            render.drawSnake(game.getSnake());
            if (auto* n = game.getNormal()) render.drawFood(*n);
            if (auto* p = game.getPoison()) render.drawFood(*p);
            for (auto& r : game.getRottens()) render.drawFood(*r);

            render.present();

            // Aggiornamento dello stato del gioco
            game.update();
            
            // Piccola pausa per controllare la velocità del gioco
            SDL_Delay(100);
        }
    }
    catch (const std::exception& ex) {
        std::cerr << "Unhandled exception: " << ex.what() << "\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}