#include <SDL3/SDL.h>
#include <curses.h>

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>

struct Player
{
    float x = 400.0f;
    float y = 300.0f;
    float speed = 500.0f;
};

struct Coin
{
    float x = 100.0f;
    float y = 200.0f;
};

int main(int argc, char* argv[])
{
    srand((unsigned int)time(NULL));
    // Initialize PDCurses
    if (!initscr())
        return 1;

    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    printw("SDL3 + PDCurses test game\n");
    printw("Initializing...\n");
    refresh();

    // Initialize SDL3
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        endwin();
        std::cerr << "SDL initialization failed: "
            << SDL_GetError() << '\n';
        return 1;
    }

    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "String - Software Renderer",
        800,
        600,
        SDL_WINDOW_RESIZABLE
    );

    if (!window)
    {
        endwin();
        std::cerr << "Window creation failed: "
            << SDL_GetError() << '\n';

        SDL_Quit();
        return 1;
    }

    // Explicitly request the software renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        "software"
    );

    if (!renderer)
    {
        endwin();
        std::cerr << "Software renderer creation failed: "
            << SDL_GetError() << '\n';

        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Renderer check
    const char* rendererName = SDL_GetRendererName(renderer);

    if (rendererName == nullptr)
    {
        endwin();
        std::cerr << "Could not identify renderer.\n";

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    if (strcmp(rendererName, "software") != 0)
    {
        endwin();
        std::cerr << "WARNING: Software renderer was not selected!\n";
        std::cerr << "Current renderer: " << rendererName << '\n';

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Renderer information
    erase();
    mvprintw(0, 0, "Renderer successfully initialized!");
    mvprintw(1, 0, "Renderer: %s", rendererName);
    mvprintw(2, 0, "Software rendering confirmed.");
    refresh();

    SDL_Delay(1500);

    Player player;
    Coin coin;

    bool running = true;
    int score = 0;

    Uint64 previous = SDL_GetTicks();

    while (running)
    {
        Uint64 current = SDL_GetTicks();

        float deltaTime =
            (current - previous) / 1000.0f;

        previous = current;

        if (deltaTime > 0.05f)
            deltaTime = 0.05f;

        // Events
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.key == SDLK_ESCAPE)
            {
                running = false;
            }
        }

        // Keyboard input
        const bool* keys = SDL_GetKeyboardState(nullptr);

        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])
            player.y -= player.speed * deltaTime;

        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
            player.y += player.speed * deltaTime;

        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])
            player.x -= player.speed * deltaTime;

        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT])
            player.x += player.speed * deltaTime;

        // Screen boundaries
        player.x = SDL_clamp(player.x, 15.0f, 785.0f);
        player.y = SDL_clamp(player.y, 15.0f, 585.0f);

        // Coin collision
        float dx = player.x - coin.x;
        float dy = player.y - coin.y;

        if (dx * dx + dy * dy < 35.0f * 35.0f)
        {
            score++;

            coin.x = 10 + rand()%781;
            coin.y = 10 + rand()%581;
        }

        // Rendering
        SDL_SetRenderDrawColor(renderer, 25, 30, 42, 255);
        SDL_RenderClear(renderer);

        // Coin
        SDL_SetRenderDrawColor(renderer, 255, 195, 50, 255);

        SDL_FRect coinRect = {
            coin.x - 10,
            coin.y - 10,
            20,
            20
        };

        SDL_RenderFillRect(renderer, &coinRect);

        // Player
        SDL_SetRenderDrawColor(renderer, 80, 180, 255, 255);

        SDL_FRect playerRect = {
            player.x - 15,
            player.y - 15,
            30,
            30
        };

        SDL_RenderFillRect(renderer, &playerRect);

        SDL_RenderPresent(renderer);

        // PDCurses status
        erase();

        mvprintw(0, 0, "SDL3 + PDCurses Test Game");
        mvprintw(1, 0, "Renderer: %s", rendererName);
        mvprintw(2, 0, "Score: %d", score);

        mvprintw(3, 0, "Player: %.0f, %.0f",
            player.x, player.y);

        mvprintw(5, 0, "WASD / Arrow Keys: Move");
        mvprintw(6, 0, "ESC: Quit");

        refresh();
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    endwin();

    return 0;
}
