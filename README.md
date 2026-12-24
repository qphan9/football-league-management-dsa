# Football League Management — Topic 06

HUST Data Structures and Algorithms (ET2101E) mini project.
A C++17 console application for managing teams, schedules, match results and league standings.

## Features

- Add, delete, rename and search teams by ID.
- Add, delete, reschedule and search matches by date.
- Update or reset scores; calculate standings and league statistics.
- Save and reload teams and matches from CSV.

## Data structures and algorithms

| Component | Application | Time complexity |
| --- | --- | --- |
| Binary search tree | Team management by ID | O(h) search/insert/delete |
| In-order traversal | List teams by ID | O(T) |
| Singly linked list | Matches ordered by date and ID | O(M + h) insert, O(M) delete |
| Linear search | Find matches by ID or date | O(M) |
| Merge sort | Rank teams | O(T log T) |
| Standings calculation | Recalculate from played matches | O(MT + M + T), before sorting |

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
- `matches.csv`: 28 fixtures, 12 completed and 16 pending.
- Fictional scores; `-1,-1` means pending.
- Dates use YYYY-MM-DD; team names cannot contain commas.

Select 11 (standings), 12 (statistics), 9 then 2026-12-01 (four matches), and 0 (save and exit).
Expected starting totals: 8 teams, 28 matches, 12 played, 16 pending, 30 goals and 3 draws.

## Data safety and limitations

The program refuses to start if either CSV is missing or contains invalid rows, avoiding accidental overwrites after a failed load. Save with option 13 or 0; make a backup before testing edits. A team with associated matches cannot be deleted. Saving two files is not transactional.

The BST is not self-balancing (worst case O(T)); a sorted CSV can produce a skewed tree. Additional fixtures are not restricted to a single round robin.

## Version 1.1

Readable formatting, DSA comments, improved CSV load validation and clearer documentation. Core algorithms and sample data are unchanged.
