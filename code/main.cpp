    #include <stdio.h>
    #include <stdlib.h>
    #include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
    #include <SDL3/SDL.h>
#include "sdl3_window_compat.h"
#include "sdl3_render_compat.h"
    #include "cube.h"
    #include "font.h"
    #include "soundDev.h"
    #include "controller.h"
    #include "view.h"
    #include "mainmenuView.h"
    #include "mainmenuController.h"
    #include "flipflopView.h"
    #include "flipflop.h"
    #include "flipflopController.h"
    #include "bombView.h"
    #include "bomb.h"
    #include "bombController.h"
    #include "mazeView.h"
    #include "maze.h"
    #include "mazeController.h"
    #include "pegView.h"
    #include "peg.h"
    #include "pegController.h"
    #include "tileView.h"
    #include "tile.h"
    #include "tileController.h"
    #include "lifeView.h"
    #include "life.h"
    #include "lifeController.h"
        extern "C" int
        main( int argc, char** argv )
        {
                unsigned int initFlags = 0;
                initFlags |= SDL_INIT_VIDEO;
                initFlags |= SDL_INIT_AUDIO;
                if ( ! ::SDL_Init( initFlags ) ) {
                    fprintf( stdout, "Failed to init SDL: %s\n", ::SDL_GetError() );
                    return __LINE__;
                }
                SDL_Window* window = CompatCreateWindow(
                        "54321 v1.0.2001.11.16", 800, 600, argc <= 1, 0
                    );
                SDL_Renderer* renderer = 0;
                if ( window != 0 ) {
                    renderer = CompatCreateRenderer( window );
                }
                if ( renderer != 0 ) {
                    ::SDL_SetRenderLogicalPresentation( renderer, 800, 600, SDL_LOGICAL_PRESENTATION_LETTERBOX );
                }
                SDL_Surface* screen = ::SDL_CreateSurface(
                        800, 600, SDL_PIXELFORMAT_RGB24
                    );

                if ( window == 0 || renderer == 0 || screen == 0 ) {
                    fprintf( stdout, "Failed to set video mode: %s\n",
                            ::SDL_GetError()
                        );
                    return __LINE__;
                }
                SDL2_SetRenderer( renderer );
                NKlein_54321::SoundDev* soundDev = new NKlein_54321::SoundDev;

                if ( ! soundDev->isOpened() ) {
                    delete soundDev;
                    soundDev = 0;
                }

                ::srandom( getpid() ^ ::SDL_GetTicks() );

            NKlein_54321::Cube cube;
            NKlein_54321::Controller* controller = 0;

            SDL_Event change;
            change.type = SDL_EVENT_USER;
            change.user.code = -1;
            ::SDL_PushEvent( &change );

                bool done = false;

                SDL_Event event;

                while ( ! done && ::SDL_WaitEvent( &event ) ) {
                    // Alt+Enter toggles full screen
                    if ( event.type == SDL_EVENT_KEY_DOWN && ( event.key.mod & SDL_KMOD_ALT )
                        && ( event.key.key == SDLK_RETURN || event.key.key == SDLK_KP_ENTER ) )
                    {
                        if ( ! event.key.repeat )
                        {
                            SDL_SetWindowFullscreen( window,
                                !( SDL_GetWindowFlags( window ) & SDL_WINDOW_FULLSCREEN ) );
                            SDL_SyncWindow( window );
                        }
                        continue;
                    }
                    ::SDL_ConvertEventToRenderCoordinates( renderer, &event );
                    switch ( event.type ) {
                    case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    case SDL_EVENT_MOUSE_BUTTON_UP:
                            if ( controller != 0 ) {
                                bool isMouseUp = ( event.type == SDL_EVENT_MOUSE_BUTTON_UP );
                                unsigned int xx = event.button.x;
                                unsigned int yy = event.button.y;
                                unsigned int buttonNumber = event.button.button;
                                unsigned int mask = SDL_KMOD_GUI | SDL_KMOD_SHIFT;

                                if ( ( ::SDL_GetModState() & mask ) != 0 ) {
                                    ++buttonNumber;
                                }

                                controller->handleMouseClick(
                                        isMouseUp, xx, yy, buttonNumber
                                    );
                            }
                        break;
                    case SDL_EVENT_USER:
                        delete controller;
                        switch ( event.user.code ) {
                                case NKlein_54321::MainMenuView::MAX_GAME:
                                    controller = new NKlein_54321::LifeController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                case NKlein_54321::MainMenuView::FLIPFLOP:
                                    controller = new NKlein_54321::FlipFlopController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                case NKlein_54321::MainMenuView::BOMBSQUAD:
                                    controller = new NKlein_54321::BombSquadController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                case NKlein_54321::MainMenuView::MAZERUNNER:
                                    controller = new NKlein_54321::MazeController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                case NKlein_54321::MainMenuView::PEGJUMPER:
                                    controller = new NKlein_54321::PegController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                case NKlein_54321::MainMenuView::TILESLIDER:
                                    controller = new NKlein_54321::TileController(
                                                screen, soundDev, &cube
                                            );
                                    break;
                                default:
                                    controller = new NKlein_54321::MainMenuController(
                                                screen, &cube
                                            );
                                    break;
                        }
                        break;
                #ifndef NDEBUG
                    case SDL_EVENT_KEY_UP:
                            if ( event.key.key == SDLK_COMMA ) {
                                SDL_SaveBMP( screen, "../../screengrab.bmp" );
                            }
                        break;
                #endif
                    case SDL_EVENT_QUIT:
                        done = true;
                        break;
                    }
                }

            delete controller;
            delete soundDev;

                ::SDL_DestroySurface( screen );
                ::SDL_DestroyRenderer( renderer );
                ::SDL_DestroyWindow( window );
                ::SDL_Quit();
            return 0;
        }
