#include "Main.h"
#include "Chip8.h"

const int SCALE = 10;
const int SCREEN_WIDTH = 64 * SCALE;
const int SCREEN_HEIGHT = 32 * SCALE;
Chip8 chip8;

// THE ROM TO BE LOADED
const std::string ROM_PATH = "test_opcode.ch8";

int main(int argc, char *argv[])
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        printf("SDL Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    if (!SDL_CreateWindowAndRenderer("CHIP-8", SCREEN_WIDTH, SCREEN_HEIGHT, 0, &window, &renderer))
    {
        printf("Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        64, 32);

    chip8.Initialise();
    chip8.LoadROM(ROM_PATH.c_str());

    // Main Game Loop
    bool running = true;
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
            HandleKeyEvent(event);
        }

        chip8.EmulateCycle();

        if (chip8.drawFlag)
        {
            uint32_t pixels[64 * 32]{};
            for (int i = 0; i < 64 * 32; i++)
                pixels[i] = chip8.gfx[i] ? 0xFFFFFFFF : 0x000000FF;

            SDL_UpdateTexture(texture, nullptr, pixels, 64 * sizeof(uint32_t));
            chip8.drawFlag = false;
        }

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);

        // 500Hz rough approximation
        SDL_Delay(2);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

void HandleKeyEvent(const SDL_Event &event)
{
    // Keys down
    if (event.type == SDL_EVENT_KEY_DOWN)
    {
        printf("Key down: %s\n", SDL_GetKeyName(event.key.key));
        switch (event.key.key)
        {
        case SDLK_1:
            chip8.key[0x1] = 1;
            break;
        case SDLK_2:
            chip8.key[0x2] = 1;
            break;
        case SDLK_3:
            chip8.key[0x3] = 1;
            break;
        case SDLK_4:
            chip8.key[0xC] = 1;
            break;
        case SDLK_Q:
            chip8.key[0x4] = 1;
            break;
        case SDLK_W:
            chip8.key[0x5] = 1;
            break;
        case SDLK_E:
            chip8.key[0x6] = 1;
            break;
        case SDLK_R:
            chip8.key[0xD] = 1;
            break;
        case SDLK_A:
            chip8.key[0x7] = 1;
            break;
        case SDLK_S:
            chip8.key[0x8] = 1;
            break;
        case SDLK_D:
            chip8.key[0x9] = 1;
            break;
        case SDLK_F:
            chip8.key[0xE] = 1;
            break;
        case SDLK_Z:
            chip8.key[0xA] = 1;
            break;
        case SDLK_X:
            chip8.key[0x0] = 1;
            break;
        case SDLK_C:
            chip8.key[0xB] = 1;
            break;
        case SDLK_V:
            chip8.key[0xF] = 1;
            break;
        }
    }
    // Keys up
    else if (event.type == SDL_EVENT_KEY_UP)
    {
        switch (event.key.key)
        {
        case SDLK_1:
            chip8.key[0x1] = 0;
            break;
        case SDLK_2:
            chip8.key[0x2] = 0;
            break;
        case SDLK_3:
            chip8.key[0x3] = 0;
            break;
        case SDLK_4:
            chip8.key[0xC] = 0;
            break;
        case SDLK_Q:
            chip8.key[0x4] = 0;
            break;
        case SDLK_W:
            chip8.key[0x5] = 0;
            break;
        case SDLK_E:
            chip8.key[0x6] = 0;
            break;
        case SDLK_R:
            chip8.key[0xD] = 0;
            break;
        case SDLK_A:
            chip8.key[0x7] = 0;
            break;
        case SDLK_S:
            chip8.key[0x8] = 0;
            break;
        case SDLK_D:
            chip8.key[0x9] = 0;
            break;
        case SDLK_F:
            chip8.key[0xE] = 0;
            break;
        case SDLK_Z:
            chip8.key[0xA] = 0;
            break;
        case SDLK_X:
            chip8.key[0x0] = 0;
            break;
        case SDLK_C:
            chip8.key[0xB] = 0;
            break;
        case SDLK_V:
            chip8.key[0xF] = 0;
            break;
        }
    }
}