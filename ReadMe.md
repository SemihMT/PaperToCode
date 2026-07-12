# Papers To Code
A series about learning and implementing interesting stuff from research/articles

Progress is streamed live on https://www.youtube.com/@axiomium

## Ep1: Conway's Game of Life
For Ep1 I wanted to tackle Conway's Game of Life, I have never programmed a cellular automaton before.

The concept of a cellular automaton was coined by the likes of John von Neumann (von Neumann architecture) and Stanislaw Ulam (Monte Carlo method) all the way back in the 1940s!

Cellular automata consist of a regular grid of cells, wherein each cell can have a finite number of states. In Conway's Game of Life cells have two states, "on" or "off". The simulation also has an initial state where the generation (t) is 0 (t=0).

![alt text](Resources/ReadmeImages/image.png)

Each step of the simulation we check and apply a set of rules to each cell in our grid. After all cells are handled, we increase the generation (t) and repeat the process.

The rules to apply to achieve Conway's game of life are as follows:

1. Underpopulation: Any alive cell with less than 2 neighbors dies
  ![alt text](Resources/ReadmeImages/image-1.png)
2. Overpopulation: Any alive cell with more than 3 neighbors dies
  ![alt text](Resources/ReadmeImages/image-2.png)
3. Survival: Any alive cell with 2 or 3 neighbors stays alive for the next generation
  ![alt text](Resources/ReadmeImages/image-3.png)
4. Reproduction: Any dead cell with exactly 3 neighbors becomes alive
  ![alt text](Resources/ReadmeImages/image-4.png)

### Todo

- [x] Setup
- [x] Create grid (2D array)
- [x] Render grid & cell states
- [x] Apply rules to cells



## Ep2: CGoL: Next steps

Last stream we implemented a basic SDL3 app that runs Conway's Game of Life. But our code is leaving a lot to be desired. Some things I would like to improve before continuing:
1. Our simulation is tied to the framerate, which we tried to slow down with a hard coded delay
2. We can't step through the simulation one generation at a time

We'll fix these issues by following a popular game programming pattern called the "game loop". The game loop pattern, in its simplest form, will allow us to designate specific functions that will:

    - Update every frame
    - Update every tick (we define what a tick is)
    - Render the frame

For our purposes, we can make our tick length a variable that can be controlled at runtime. This way we can speed up or slow down the simulation with a key press.


3. The initial state of the grid is hard coded
4. The grid logic can be abstracted and cleaned up

These last two points we'll try to fix by adding mouse handling and creating an abstraction for our grid.

I want the Grid to become a C++ container-like class. Something that can be reused for other grid based algorithms I want to learn about later.
