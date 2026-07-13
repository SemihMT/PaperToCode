#include "grid.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <utility>


const int g_width{720};
const int g_height{480};
bool g_paused{true};

const int cellSize{15};
const int rows{g_height / cellSize};
const int cols{g_width / cellSize};

// Wrapping the cellstate in a struct
// because std::vector<bool> is implementation defined and does not necessarily act like a standard
// vector...
struct Cell
{
    bool alive{false};
};

// Convention used throughout this file: Grid's first index is x (column),
// second index is y (row). grid.At(x, y) / grid[x, y] follow this order.
Grid<Cell> grid{cols, rows};
Grid<Cell> newGrid{cols, rows};

void FlipCellState(int x, int y)
{
    grid[x, y].alive = !grid[x, y].alive;
}

void ApplyRules(int x, int y)
{
    bool cellState = grid.At(x, y).alive;
    int aliveNeighborCount{0};

    // Neighbor checking
    for (int ny{y - 1}; ny <= y + 1; ++ny)
    {
        for (int nx{x - 1}; nx <= x + 1; ++nx)
        {
            if (nx == x && ny == y)
                continue;
            if (!grid.Contains(nx, ny))
                continue;
            if (grid.At(nx, ny).alive)
                ++aliveNeighborCount;
        }
    }

    bool nextCellState = cellState;
    if (cellState == true)
    {
        // underpopulation
        if (aliveNeighborCount < 2)
        {
            nextCellState = false;
        }
        // overpopulation
        if (aliveNeighborCount > 3)
        {
            nextCellState = false;
        }
        // survival
        if (aliveNeighborCount == 2 || aliveNeighborCount == 3)
        {
            // cell stays alive
        }
    }
    else // cellstate == false
    {
        // reproduction
        if (aliveNeighborCount == 3)
        {
            nextCellState = true;
        }
    }
    newGrid.At(x, y).alive = nextCellState;
}

void Simulate()
{
    for (int y{}; y < rows; ++y)
    {
        for (int x{}; x < cols; ++x)
        {
            ApplyRules(x, y);
        }
    }
    std::swap(grid, newGrid);
}

void FixedUpdate()
{
    if (!g_paused)
        Simulate();
}

void Update(double dt) {}

void Render(SDL_Renderer* renderer)
{

    for (int y{}; y < rows; ++y)
    {
        for (int x{}; x < cols; ++x)
        {
            if (grid.At(x, y).alive == true)
            {
                SDL_SetRenderDrawColor(renderer, 0xff, 0x00, 0x00, 0xff);
            }
            else
            {
                SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xff);
            }
            SDL_FRect cell{static_cast<float>(x * cellSize),
                           static_cast<float>(y * cellSize),
                           cellSize,
                           cellSize};
            SDL_RenderFillRect(renderer, &cell);
        }
    }

    SDL_SetRenderDrawColor(renderer, 0x4c, 0x4c, 0x4c, 0xff);
    for (int r{}; r < rows; ++r)
    {
        SDL_FRect gridLine{0, static_cast<float>(r * cellSize), g_width, 2};
        SDL_RenderFillRect(renderer, &gridLine);
    }
    for (int c{}; c < cols; ++c)
    {
        SDL_FRect gridLine{static_cast<float>(c * cellSize), 0, 2, g_height};
        SDL_RenderFillRect(renderer, &gridLine);
    }
}

int main(int argc, char** argv)
{

    // Init
    if (!SDL_Init(SDL_INIT_VIDEO))
        return -1;

    SDL_Window* window;
    SDL_Renderer* renderer;

    SDL_CreateWindowAndRenderer("Conway's Game of Life", g_width, g_height, 0, &window, &renderer);

    // Prime the grid
    FlipCellState(3, 3);
    FlipCellState(4, 3);
    FlipCellState(5, 3);
    FlipCellState(5, 2);
    FlipCellState(4, 1);

    // Game loop
    double targetFPS = 60.0;
    double fixedTimeStep = 1.0 / targetFPS;

    auto previousCounter = SDL_GetPerformanceCounter();
    auto accumulator = 0.0;

    bool isRunning{true};
    while (isRunning)
    {
        // Calculate frametime
        auto currentCounter = SDL_GetPerformanceCounter();
        auto deltaTime = static_cast<double>(currentCounter - previousCounter) /
            static_cast<double>(SDL_GetPerformanceFrequency());
        previousCounter = currentCounter;

        if (deltaTime > 0.25)
        {
            deltaTime = 0.25;
        }
        accumulator += deltaTime;

        // Event handling
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_EVENT_QUIT)
                isRunning = false;
            if (e.type == SDL_EVENT_KEY_UP)
            {
                if (e.key.scancode == SDL_SCANCODE_ESCAPE)
                {
                    isRunning = false;
                }
                if (e.key.scancode == SDL_SCANCODE_SPACE)
                {
                    g_paused = !g_paused;
                }
                if (e.key.scancode == SDL_SCANCODE_N)
                {
                    if (g_paused)
                        Simulate();
                }
                if (e.key.scancode == SDL_SCANCODE_KP_PLUS)
                {
                    targetFPS += 10;
                    fixedTimeStep = 1.0 / targetFPS;
                    std::cout << "Current TargetFPS: " << targetFPS << "\n";
                }
                if (e.key.scancode == SDL_SCANCODE_KP_MINUS)
                {
                    targetFPS -= 10;
                    if (targetFPS < 1)
                    {
                        targetFPS = 1;
                    }
                    fixedTimeStep = 1.0 / targetFPS;
                    std::cout << "Current TargetFPS: " << targetFPS << "\n";
                }
            }
            if (e.type == SDL_EVENT_MOUSE_BUTTON_UP)
            {

                if (!g_paused)
                    continue;
                float mouseX, mouseY;
                SDL_GetMouseState(&mouseX, &mouseY);

                int gridX = mouseX / cellSize;
                int gridY = mouseY / cellSize;

                if (grid.Contains(gridX, gridY))
                    FlipCellState(gridX, gridY);
            }
        }

        // Update logic
        while (accumulator >= fixedTimeStep)
        {
            FixedUpdate();
            accumulator -= fixedTimeStep;
        }

        Update(deltaTime);

        // Clearing the screen
        SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0xff, 0xff);
        SDL_RenderClear(renderer);
        // Render logic
        Render(renderer);
        // Swap buffers
        SDL_RenderPresent(renderer);
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
