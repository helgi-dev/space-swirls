# Space Swirls

Space Swirls is an interactive multiplayer space shooter game designed for the MZAPO educational board. Players navigate spaceships through space and battle each other by firing projectiles and utilizing randomly generated power-ups.

## User Manual

[📄 Click here to see User Manual](space_swirls_user_manual.pdf)

## Compilation, Installation, and Execution

This project is built to run directly on the physical MZAPO board or locally via an emulator.

### Running on the MZAPO Board
To compile the game for the physical hardware, open your terminal in the project directory and run:
`make`

This generates the `game` executable. Transfer this file to the MZAPO board (e.g., via SSH/SCP) and execute it.

### Running via Local Emulator (macOS/Linux)
To compile the game with the SDL-based emulator, use:
`make EMUL=1`

Once compiled, you must first start the emulator backend in the background, followed by the game executable:
`./emulator/emul &`
`./game`

### Cleaning the Project
To remove all compiled object files and executables, run:
`make clean`

## Application Architecture

The application is modularized into several key components to separate game logic from hardware interactions and visual rendering:

* **`main.c` / `main.h`:** The core engine. Contains the primary game loop (`while(1)`), context initialization, and state machine transitions (Menus vs. Playing state).
* **`main_phys.c` / `main_phys.h`:** The physics and collision engine. Handles vector mathematics.
* **`main_visuals.c` / `main_visuals.h`:** The rendering engine. Maps game objects to the PARLCD display buffer. Responsible for drawing 2D sprites, applying hit-effect color filters, and rendering text fonts.
* **`menus_handling.c` / `menus_handling.h`:** The UI layer. Manages the rendering and logic of the Main Menu, Pause Menu, and Game Over screens.
* **`led_handling.c` / `led_handling.h`:** The peripheral controller. Translates the players' remaining lives to the 32-bit LED strip and assigns power-up statuses to the side RGB LEDs.
* **`bounds_check.c` / `bounds_check.h`:** Checking player, projectile and ship angle bounds.
* **`input_processing.c` / `input_processing.h`:** Fetching and processing hardware input.
* **`collision_logic.c` / `collision_logic.h`:** Handles circular collision detection between ships and projectiles.