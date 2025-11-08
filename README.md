# gol-tui

Game of Life as a [rawterm](https://github.com/ttibsi/rawterm) terminal UI application
NOTE: As of v1.1, the build system has changed from zig to cmake.

![](https://github.com/user-attachments/assets/a42d161f-19d8-4a62-80e2-d9c3ca53acdf)

### To Use
To build: `cmake -S . -B build && cmake --build build`
To run: `./build/gol_tui`
Press `q` to quit and `space` to pause the application. Press any key to continue.

Enter your initial board layout as XY coordinates in `config.json` file.

### Dependancies
* nolhmann/JSON for json parsing
* ttibsi/rawterm for TUI management
