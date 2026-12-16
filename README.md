# Football League Management — Topic 06

C++17 console application. Build and run from this directory:

```
g++ -std=c++17 -Wall -Wextra main.cpp -o football
./football
```

On Windows PowerShell run `./football.exe` after compilation with `-o football.exe`.

The CSV files contain fictional data: 8 teams, 28 fixtures, 12 completed matches. -1,-1 means pending. Names cannot contain commas. Dates use YYYY-MM-DD. The program saves changes to these files on exit.

Data structures: manual BST keyed by team ID, singly linked list sorted by date, linear search by date, manual merge sort of standings. Ranking: points, goal difference, goals scored, then team ID. Standings are recalculated from results. Team deletion is blocked while matches reference it. BST operations O(h), date lookup O(M), ranking sort O(T log T), statistics calculation O(MT) in this implementation. BST is not self-balancing. The program does not enforce a single round-robin schedule when users add matches.

Smoke test: choose 11 (standings), 12 (statistics), 9 then 2026-12-01 (four matches), 0 (save). Expected: 8 teams, 28 matches, 12 played, 16 pending, 30 goals, 3 draws. Further tests should exercise invalid inputs, deletion, updates and ties.
