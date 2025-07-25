# CS246 Chess Project

This repository will eventually contain the code for our **CS246 Spring 2025** final project: a command‑line and graphical chess game written in modern C++.


## Roadmap (very high‑level)

1. Design basic architecture (Board, Game, Player).
2. Implement text‑based engine & move validation.
3. Support human vs human, human vs computer(level 1 - 4)
4. Bolt on a minimal graphical view.

## Building & Running

Instructions will be added once the first CMake build script is created.



## How to run graphic display by Docker & VcXsrv on Window11

### Setup X Server (for Windows)
1. Download VcXsrv from: https://sourceforge.net/projects/vcxsrv/
2. Install and run XLaunch
3. Configure with following options:
   - Select "Multiple windows" mode
   - Set "Display number" to 0
   - Check "Disable access control" in Extra settings
4. Start the X server

### build the chessgraphic image

`docker build -t chessgraphic .`

### run the image in powershell7 

`docker run -it --rm -e DISPLAY=host.docker.internal:0.0 -v ${PWD}:/workspace chessgraphic`

### After entering the container, compile and run the game with the following command
make && ./chess

### Note: Windows users need to install and run an X server (VcXsrv or Xming) and ensure the "Disable access control" option is checked
