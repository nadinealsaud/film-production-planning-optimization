# Film Production Planning and Optimization

COS Senior Project at the American University in Bulgaria.
Author: Nadin Nezar Alsaud. Supervisor: Kalin Dimitrov.

## What the program does

The Film Production Scheduler assigns every scene of a film to a shooting day and a location so that:

- every actor in the scene is available on that day,
- the location is available on that day,
- no day has more than 8 hours of filming.

Among all valid schedules, it tries to use as few **location rental days** as possible (one location used on one day = one rental day).

The project implements and compares four algorithms:

| Algorithm | What it does | Finds the minimum? |
|---|---|---|
| Backtracking | Builds a schedule scene by scene and stops at the first valid one (optional most-constrained-scene-first heuristic) | No |
| Exhaustive Search | Examines every valid schedule | Yes, but slow |
| Branch and Bound | Like Exhaustive Search, but skips branches that cannot beat the best schedule, using the lower bound max(rental days used, ceil(total hours / 8)) | Yes |
| Simulated Annealing | Improves an existing schedule with small random changes | No |

## Requirements

- Windows with Visual Studio 2019 or later and the "Desktop development with C++" workload
- No external libraries (C++17 standard library only)

## How to build and run

1. Clone the repository or download it as a ZIP file.
2. Open `FilmProductionPlanning.sln` in Visual Studio.
3. Select the **Release** configuration in the toolbar.
4. Build with **Ctrl+Shift+B**.
5. Run with **Ctrl+F5**.

## Using the program

The program opens a menu:

```
1. Show the current film
2. Run Backtracking
3. Run Branch and Bound
4. Run Simulated Annealing
5. Compare all four algorithms
6. Choose a different film
7. Run unit tests
8. Run all thesis experiments
0. Exit
```

Option 6 lets you choose the 15-scene example film, a 5-scene example film, a random film, or type in your own film. Invalid input is rejected and asked again.

Example output (Branch and Bound on the 15-scene example film):

```
  Day | Location        | Scenes              | Hours
  ----+-----------------+---------------------+------
  1   | Palace          | 1, 2, 3, 9          | 8
  2   | Studio          | 4, 5, 8, 15         | 8
  3   | Palace          | 7, 10, 12, 14       | 6
  4   | Palace          | 6, 11, 13           | 8
  Rental days (proven minimum): 4
  Lower bound (total hours / 8, rounded up): 4
```

## Main results (Release build)

- **15-scene example film:** 4 rental days is optimal, proven by the lower bound (30 hours / 8 = 4).
- **250 random films (4-7 scenes):** Branch and Bound found the optimum in 250/250, Simulated Annealing in 247/250, Backtracking in 205/250.
- **Search work:** Branch and Bound checked 3,258 candidate assignments, compared with 5,352,210 for Exhaustive Search (99.94% less).

All experiments use fixed random seeds (12345, and 1 to 5 for the random batches) and can be repeated with menu option 8.

## Source files

| File | Contents |
|---|---|
| `Actor.h`, `Location.h`, `Scene.h` | Film data |
| `Schedule.h` | A schedule and its validity check `isValid()` |
| `Scheduler.h` | Backtracking, Exhaustive Search, Branch and Bound |
| `SimulatedAnnealing.cpp` | Simulated Annealing |
| `ConsoleUI.h` | Console input validation and result tables |
| `FilmProductionPlanning.cpp` | Example and random films, unit tests, experiments, menu |

## Known limitations

- Any scene may be filmed at any location; scenes tied to one location are not modelled.
- The random film generator does not handle a rare case where no day has enough free hours for the next scene.
- `SimulatedAnnealing.cpp` is included like a header; renaming it to `.h` would be cleaner.
