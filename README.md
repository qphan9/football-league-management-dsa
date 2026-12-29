# Football League Management — Topic 06

HUST Data Structures and Algorithms (ET2101E) mini project.
A C++17 console application for managing teams, schedules, match results and league standings.

## Features

| No. | Action | No. | Action |
| --- | --- | --- | --- |
| 1 | Add team | 11 | Standings |
| 2 | Delete team | 12 | Statistics |
| 3 | Rename team and coach | 13 | Save CSV |
| 4 | Search team by ID | 14 | Reschedule match |
| 5 | Display teams | 15 | Search match by ID |
| 6 | Add match | 16 | Team schedule |
| 7 | Delete match | 17 | Top-scoring team |
| 8 | Update match result | 18 | Check schedule conflict |
| 9 | Search matches by date | 19 | Errors and conflicts |
| 10 | Display schedule | 0 | Save and exit |

## Data structures and algorithms

| Operation | Method | Time |
| --- | --- | --- |
| Add, find, delete team | BST | O(h) |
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
- Dates use YYYY-MM-DD; team names cannot contain commas.

Select 11 (standings), 12 (statistics), 9 then 2026-12-01 (four matches), and 0 (save and exit).
Expected starting totals: 8 teams, 28 matches, 12 played, 16 pending, 30 goals and 3 draws.

## Data safety and limitations

The program refuses to start if either CSV is missing or contains invalid rows, avoiding accidental overwrites after a failed load. Save with option 13 or 0; make a backup before testing edits. A team with associated matches cannot be deleted. Saving two files is not transactional.

The BST is not self-balancing (worst case O(T)); a sorted CSV can produce a skewed tree. Additional fixtures are not restricted to a single round robin.

## Version 1.1

Readable formatting, DSA comments, improved CSV load validation and clearer documentation. Core algorithms and sample data are unchanged.

## Version 1.2

Added the coach field, schedule conflict detection, team schedule, top-scoring team, match search by ID and the error list.
