# Space Swirls

Space Swirls is an interactive multiplayer space shooter game designed for the MZAPO educational board. Players navigate spaceships through space and battle each other by firing projectiles and utilizing randomly generated power-ups.

## Compilation, Installation, and Execution

This project is built to run directly on the physical MZAPO board or locally via an emulator.

### Prerequisites for MZAPO Board
Before running the game on the physical board, you must add the required SSH private key to your SSH agent for password-less authentication:
`ssh-add ~/.ssh/mzapo-root-key`

*(Note: The exact path to the key may vary depending on your local setup. On lab computers, the key is typically located at `/opt/zynq/ssh-connect/mzapo-root-key`)*.

### Running on the MZAPO Board (Local Lab Network)
To cross-compile the game for the ARM architecture, transfer it to the board, and execute it automatically in one step, run:
`make TARGET_IP=192.168.223.xxx run`

*(Replace `xxx` with the actual IP address of your MZAPO board).*

### Running on the MZAPO Board (Remote Access / Eduroam)
If you are connecting from outside the lab network (e.g., from home or via Eduroam), you must route the connection through the university's gateway using `ProxyJump`:
`make TARGET_IP=192.168.223.xxx SSH_OPTIONS="-o ProxyJump=harvaane@postel.felk.cvut.cz" run`

### Running via Local Emulator (macOS/Linux)
To compile the game for your local machine using the SDL-based emulator, use the `EMUL=1` flag:
`make EMUL=1`

Once compiled, you must first start the emulator backend in the background, followed by the game executable:
`./emulator/emul &`
`./game`

### Cleaning the Project
To remove all compiled object files, dependencies, and executables, run:
`make clean`

## Application Architecture

The application is modularized into several key components to separate game logic from hardware interactions and visual rendering.