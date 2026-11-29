# City Management Simulator

A text-based city-building game written in C. Manage a 10-by-10 city grid over a ten-day mayoral term: invest in buildings, collect income, respond to random events, and try to finish with the highest city value and cash balance.

## Gameplay

- Start a new game with a player name and password. Each game begins on day 1 with $200 and an empty 10-by-10 map.
- Build houses, farms, shops, and parks on empty tiles. Building costs are deducted from your balance.
- Upgrade level-one buildings to level two for a higher daily income.
- Demolish buildings, advance the day to collect income, or save and exit.
- Adjacent buildings of the same type affect income. Random events can change a day's income, adjust your balance, or destroy a building.
- At the end of day 10, view a final score based on remaining money and the value of buildings. The game also tracks achievements and maintains a leaderboard.

The map uses lowercase letters for level-one buildings and uppercase letters for upgraded buildings:

| Symbol | Building |
| --- | --- |
| `h` / `H` | House |
| `f` / `F` | Farm |
| `s` / `S` | Shop |
| `p` / `P` | Park |
| `.` | Empty tile |

## Build and run

You need a C compiler such as GCC or Clang.

### GCC

```sh
gcc -std=c99 -Wall -Wextra Project.c -o city-management
./city-management
```

On Windows with MinGW GCC:

```powershell
gcc -std=c99 -Wall -Wextra Project.c -o city-management.exe
.\city-management.exe
```

The game is interactive and runs in a terminal. When entering a map coordinate, provide one digit from `0` to `9` for the row and column.

## In-game commands

| Command | Action |
| --- | --- |
| `b` | Build a house, farm, shop, or park |
| `u` | Upgrade a level-one building |
| `d` | Demolish a building |
| `n` | Advance to the next day and collect income |
| `s` | Save the current game |
| `e` | Exit the current game |

The main menu also offers **New Game**, **Continue Game**, **Delete Username**, and **Exit**.

## Save data

The program creates and updates its game data in the current working directory:

- `database` stores player and game state used by the continue-game flow.
- `<player-name>.txt` is a readable snapshot written when a game is saved.
- `leaderboard.txt` stores completed-game scores.

Keep these files in the directory from which you run the game if you want to continue existing games. They are generated at runtime and are not included in the repository.

## Project files

- `Project.c` - game implementation and entry point.
- `.gitignore` - ignores IDE metadata and common compiler outputs.

This project was created as a programming fundamentals assignment. The accompanying assignment brief is not included in the repository.
