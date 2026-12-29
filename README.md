# Football League Management — Topic 06

HUST Data Structures and Algorithms (ET2101E) mini project.
A C++17 console application for managing teams, schedules, match results and league standings.

## Features

| No. | Action | No. | Action |
| --- | --- | --- | --- |
| 1 | Add team | 8 | Team schedule |
| 2 | Search team by ID | 9 | Matches by date |
| 3 | Display teams | 10 | Standings |
| 4 | Add match | 11 | Top-scoring team |
| 5 | Search match by ID | 12 | Check schedule conflict |
| 6 | Update match result | 13 | Errors and conflicts |
| 7 | Display all matches | 0 | Save and exit |

## Data structures and algorithms

| Operation | Method | Time |
| --- | --- | --- |
| Add, find team | Binary search tree (BST) | O(h) |
| List teams | In-order traversal | O(T) |
| Find match by ID or date, team schedule | Linear search | O(M) |
| Check schedule conflict | Linear search | O(M) |
| Add match | Validation and ordered insertion | O(M + h) |
| Calculate standings | BST traversal and binary search | O(T + M log T), before sorting |
| Sort standings | Merge sort | O(T log T), O(T) extra space |
| Top-scoring team | Linear maximum | O(T) |

T = teams, M = matches, h = BST height. BST and linked list are implemented manually, as is merge sort. Rank by points, goal difference, goals scored, then ascending team ID. Win = 3, draw = 1, loss = 0.

## Build and run

Open a terminal **in the project directory**, where both CSV files are located.

Windows (PowerShell, with g++ installed):

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o football.exe
.\football.exe
```

Linux/macOS:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o football
./football
```

## Test data

- `teams.csv`: 8 teams.
- `matches.csv`: 28 matches, 12 played, 16 pending.
- Fictional scores; `-1,-1` means pending.
- Dates use `YYYY-MM-DD`; team and coach names cannot contain commas.

Quick test: select `10` (standings), `8` then `1` (Barcelona's schedule), `9` then `2026-12-01` (four matches), `11` (Valencia, 7 goals), `12` then `1` and `2026-12-01` (schedule conflict), and `0` (save and exit).

## Data safety and limitations

The program refuses to start if either CSV is missing or contains invalid rows, avoiding accidental overwrites after a failed load. Changes are saved to CSV on exit (`0`); make a backup before testing edits. Saving two files is not transactional.

The BST is not self-balancing (worst case O(T)); a sorted CSV can produce a skewed tree. Teams are saved in pre-order so reloading preserves the tree shape. The league holds up to 100 teams.

## Version 1.1

Readable formatting, DSA comments, improved CSV load validation and clearer documentation. Core algorithms and sample data are unchanged.

## Version 1.2

Added the coach field, schedule conflict detection, team schedule, top-scoring team, match search by ID and the error list.
