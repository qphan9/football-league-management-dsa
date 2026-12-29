// Football League Management (ET2101E, Topic 06), version 1.4
// Part 1: data types          Part 2: binary search tree (teams)
// Part 3: linked list         Part 4: array, searching and merge sort
// Part 5: CSV files           Part 6: menu, input and output
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX_TEAMS = 100;
const int MAX_ERRORS = 100;

/* ===================== PART 1: DATA TYPES ===================== */
struct Team {
    int id;
    string name;
    string coach;
};

struct Match {
    int id, homeTeamID, awayTeamID;
    string date;                 // YYYY-MM-DD
    int homeGoals, awayGoals;    // -1 -1: not played
};

bool played(const Match& m) { return m.homeGoals >= 0 && m.awayGoals >= 0; }

// Text stored in CSV must be non-empty and contain no commas.
bool validText(const string& s) {
    return !s.empty() && s.find(',') == string::npos;
}

/* ============ PART 2: BINARY SEARCH TREE (TEAMS) ============== */
struct TeamNode {
    Team info;                   // key: info.id
    TeamNode *LP, *RP;
};
typedef TeamNode* PTeam;
typedef PTeam BSearchTree;

PTeam findTeam(BSearchTree T, int x) {
    if (T == NULL) return NULL;
    if (x == T->info.id) return T;
    if (x < T->info.id) return findTeam(T->LP, x);
    return findTeam(T->RP, x);
}

// The caller has already checked that the ID is not in the tree.
void InsertT(BSearchTree& Root, const Team& x) {
    if (Root == NULL) {
        Root = new TeamNode;
        Root->info = x;
        Root->LP = Root->RP = NULL;
    } else if (x.id < Root->info.id) InsertT(Root->LP, x);
    else InsertT(Root->RP, x);
}

// Remove all nodes from the BST.
void DestroyTree(BSearchTree& T) {
    if (T == NULL) return;
    DestroyTree(T->LP);
    DestroyTree(T->RP);
    delete T;
    T = NULL;
}

int CountNodes(BSearchTree T) {
    if (T == NULL) return 0;
    return 1 + CountNodes(T->LP) + CountNodes(T->RP);
}

// Returns "" on success, otherwise the reason for rejection.
string addTeam(BSearchTree& T, const Team& x) {
    if (x.id <= 0) return "Team ID must be positive";
    if (findTeam(T, x.id)) return "Duplicate team ID " + to_string(x.id);
    if (!validText(x.name) || !validText(x.coach))
        return "Name or coach is empty or contains a comma";
    if (CountNodes(T) == MAX_TEAMS) return "The league is full";
    InsertT(T, x);
    return "";
}

/* ============ PART 3: SINGLY LINKED LIST (MATCHES) ============ */
struct MatchNode {
    Match info;
    MatchNode* next;
};
typedef MatchNode* PMatch;
typedef PMatch MatchList;        // ordered by date, then match ID

void DestroyList(MatchList& H) {
    while (H != NULL) {
        PMatch P = H;
        H = H->next;
        delete P;
    }
}

// Sequential search by match ID.
PMatch findMatchByID(MatchList H, int id) {
    PMatch P = H;
    while (P != NULL && P->info.id != id) P = P->next;
    return P;
}

bool involves(const Match& m, int teamID) {
    return m.homeTeamID == teamID || m.awayTeamID == teamID;
}

// Sequential search.
PMatch checkScheduleConflict(MatchList H, int teamID, const string& date) {
    for (PMatch P = H; P != NULL; P = P->next)
        if (P->info.date == date && involves(P->info, teamID))
            return P;
    return NULL;
}

bool validDate(const string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9')) return false;
    int y = stoi(s.substr(0, 4)), m = stoi(s.substr(5, 2)), d = stoi(s.substr(8));
    if (y < 1 || m < 1 || m > 12) return false;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[1] = 29;
    return d >= 1 && d <= days[m - 1];
}

// All business rules for a match. Returns "" if the match is allowed.
string validateMatch(MatchList H, BSearchTree T, const Match& m) {
    if (m.homeTeamID == m.awayTeamID) return "A team cannot play against itself";
    int ids[2] = {m.homeTeamID, m.awayTeamID};
    for (int i = 0; i < 2; i++)
        if (!findTeam(T, ids[i])) return "Team " + to_string(ids[i]) + " does not exist";
    if (!validDate(m.date)) return "Invalid date (use YYYY-MM-DD)";
    for (int i = 0; i < 2; i++) {
        PMatch C = checkScheduleConflict(H, ids[i], m.date);
        if (C) return "Schedule conflict: team " + to_string(ids[i]) +
                      " already plays match " + to_string(C->info.id) + " on " + m.date;
    }
    bool notPlayed = m.homeGoals == -1 && m.awayGoals == -1;
    if (!played(m) && !notPlayed) return "Invalid score";
    return "";
}

// Insert the match so the list stays ordered by date, then match ID.
void InsertOrdered(MatchList& H, const Match& m) {
    PMatch before = NULL, P = H;
    while (P != NULL && (P->info.date < m.date ||
                         (P->info.date == m.date && P->info.id < m.id))) {
        before = P;
        P = P->next;
    }
    PMatch Q = new MatchNode;
    Q->info = m;
    if (before == NULL) {
        Q->next = H;
        H = Q;
    } else {
        Q->next = before->next;
        before->next = Q;
    }
}

string addMatch(MatchList& H, BSearchTree T, const Match& m) {
    if (m.id <= 0) return "Match ID must be positive";
    if (findMatchByID(H, m.id)) return "Duplicate match ID " + to_string(m.id);
    string error = validateMatch(H, T, m);
    if (error.empty()) InsertOrdered(H, m);
    return error;
}

string updateResult(MatchList H, int matchID, int homeGoals, int awayGoals) {
    PMatch P = findMatchByID(H, matchID);
    if (!P) return "Match not found";
    bool reset = homeGoals == -1 && awayGoals == -1;
    if (!reset && (homeGoals < 0 || awayGoals < 0)) return "Invalid score";
    P->info.homeGoals = homeGoals;
    P->info.awayGoals = awayGoals;
    return "";
}

/* ========== PART 4: ARRAY, SEARCHING AND MERGE SORT =========== */
struct Standing {
    Team team;
    int p, w, d, l;
    long long gf, ga;
};

struct StandingList {            // array list
    int n;
    Standing E[MAX_TEAMS];
};

int points(const Standing& s) { return 3 * s.w + s.d; }
long long goalDiff(const Standing& s) { return s.gf - s.ga; }

// In-order traversal, so the array is filled in increasing team ID.
void FillInOrder(BSearchTree T, StandingList& L) {
    if (T == NULL) return;
    FillInOrder(T->LP, L);
    Standing s = {T->info, 0, 0, 0, 0, 0, 0};
    L.E[L.n++] = s;
    FillInOrder(T->RP, L);
}

// Binary search on the array while it is ordered by team ID.
int BinarySearch(const StandingList& L, int id) {
    int b = 0, e = L.n - 1;
    while (b <= e) {
        int m = (b + e) / 2;
        if (L.E[m].team.id == id) return m;
        if (L.E[m].team.id < id) b = m + 1;
        else e = m - 1;
    }
    return -1;
}

void addResult(Standing& s, int scored, int conceded) {
    s.p++;
    s.gf += scored;
    s.ga += conceded;
    if (scored > conceded) s.w++;
    else if (scored == conceded) s.d++;
    else s.l++;
}

// Ranking order: points, goal difference, goals scored, then team ID.
bool ranksBefore(const Standing& a, const Standing& b) {
    if (points(a) != points(b)) return points(a) > points(b);
    if (goalDiff(a) != goalDiff(b)) return goalDiff(a) > goalDiff(b);
    if (a.gf != b.gf) return a.gf > b.gf;
    return a.team.id < b.team.id;
}

// Merge A[first..m] and A[m+1..last] using a temporary array.
void MergeArrays(Standing A[], int first, int m, int last) {
    Standing* tmp = new Standing[last - first + 1];
    int i = first, j = m + 1, k = 0;
    while (i <= m && j <= last)
        tmp[k++] = ranksBefore(A[j], A[i]) ? A[j++] : A[i++];
    while (i <= m) tmp[k++] = A[i++];
    while (j <= last) tmp[k++] = A[j++];
    for (k = 0; k < last - first + 1; k++) A[first + k] = tmp[k];
    delete[] tmp;
}

void Merge(Standing A[], int first, int last) {
    if (first >= last) return;
    int m = (first + last) / 2;
    Merge(A, first, m);
    Merge(A, m + 1, last);
    MergeArrays(A, first, m, last);
}

void MergeSort(Standing A[], int n) {
    if (n > 1) Merge(A, 0, n - 1);
}

// Ranking table, sorted with merge sort.
void sortStandings(StandingList& L) { MergeSort(L.E, L.n); }

// Recalculate from all played matches, then sort.
void updateStandings(BSearchTree T, MatchList H, StandingList& L) {
    L.n = 0;
    FillInOrder(T, L);
    for (PMatch P = H; P != NULL; P = P->next) {
        const Match& m = P->info;
        if (!played(m)) continue;
        addResult(L.E[BinarySearch(L, m.homeTeamID)], m.homeGoals, m.awayGoals);
        addResult(L.E[BinarySearch(L, m.awayTeamID)], m.awayGoals, m.homeGoals);
    }
    sortStandings(L);
}

// Linear search for the most goals. Fills best with every tied team.
void findTopScoringTeam(const StandingList& L, StandingList& best) {
    best.n = 0;
    for (int i = 0; i < L.n; i++) {
        if (L.E[i].p == 0) continue;
        if (best.n > 0 && L.E[i].gf > best.E[0].gf) best.n = 0;
        if (best.n == 0 || L.E[i].gf == best.E[0].gf) best.E[best.n++] = L.E[i];
    }
}

/* ===================== PART 5: CSV FILES ====================== */
struct ErrorLog {
    int n;
    string E[MAX_ERRORS];
};

void addError(ErrorLog& log, const string& message) {
    if (log.n == MAX_ERRORS) {   // drop the oldest message
        for (int i = 1; i < log.n; i++) log.E[i - 1] = log.E[i];
        log.n--;
    }
    log.E[log.n++] = message;
}

// Pre-order: inserting in this order keeps the same tree shape.
void SaveTeams(BSearchTree T, ofstream& out) {
    if (T == NULL) return;
    out << T->info.id << ',' << T->info.name << ',' << T->info.coach << '\n';
    SaveTeams(T->LP, out);
    SaveTeams(T->RP, out);
}

bool save(BSearchTree T, MatchList H) {
    ofstream a("teams.csv"), b("matches.csv");
    if (!a || !b) return false;
    a << "id,name,coach\n";
    SaveTeams(T, a);
    b << "id,home,away,date,home_goals,away_goals\n";
    for (PMatch P = H; P != NULL; P = P->next) {
        const Match& m = P->info;
        b << m.id << ',' << m.homeTeamID << ',' << m.awayTeamID << ','
          << m.date << ',' << m.homeGoals << ',' << m.awayGoals << '\n';
    }
    a.close();
    b.close();
    return a && b;
}

int toInt(const string& s) {
    size_t n;
    int x = stoi(s, &n);
    if (n != s.size()) throw invalid_argument("number");
    return x;
}

// Split a row into exactly count fields.
bool split(const string& row, string field[], int count) {
    istringstream in(row);
    string v;
    int n = 0;
    while (getline(in, v, ',')) {
        if (n == count) return false;
        field[n++] = v;
    }
    return n == count && row.back() != ',';
}

bool readRow(ifstream& in, string& s) {
    if (!getline(in, s)) return false;
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return true;
}

bool load(BSearchTree& T, MatchList& H, ErrorLog& log) {
    ifstream a("teams.csv"), b("matches.csv");
    string s, f[6];
    if (!readRow(a, s) || s != "id,name,coach") return false;
    if (!readRow(b, s) || s != "id,home,away,date,home_goals,away_goals") return false;
    for (int row = 2; readRow(a, s); row++) {
        string error = "Malformed row";
        try {
            if (split(s, f, 3)) {
                Team x = {toInt(f[0]), f[1], f[2]};
                error = addTeam(T, x);
            }
        } catch (...) {
        }
        if (!error.empty())
            addError(log, "teams.csv row " + to_string(row) + ": " + error);
    }
    for (int row = 2; readRow(b, s); row++) {
        string error = "Malformed row";
        try {
            if (split(s, f, 6)) {
                Match m = {toInt(f[0]), toInt(f[1]), toInt(f[2]), f[3],
                           toInt(f[4]), toInt(f[5])};
                error = addMatch(H, T, m);
            }
        } catch (...) {
        }
        if (!error.empty())
            addError(log, "matches.csv row " + to_string(row) + ": " + error);
    }
    return log.n == 0;
}

/* ================ PART 6: INPUT, OUTPUT, MENU ================= */
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << "\nInput closed. Unsaved changes discarded.\n";
        exit(0);
    }
    return s;
}

int readNumber(const string& prompt) {
    while (true) {
        try {
            return toInt(readLine(prompt));
        } catch (...) {
            cout << "Invalid number.\n";
        }
    }
}

void printTeam(const Team& t) {
    cout << t.id << " " << t.name << " | Coach: " << t.coach << '\n';
}

void printTeams(BSearchTree T) {      // in-order: increasing ID
    if (T == NULL) return;
    printTeams(T->LP);
    printTeam(T->info);
    printTeams(T->RP);
}

void printMatch(const Match& m, BSearchTree T) {
    cout << m.id << " | " << m.date << " | " << findTeam(T, m.homeTeamID)->info.name
         << " vs " << findTeam(T, m.awayTeamID)->info.name << " | ";
    if (played(m)) cout << m.homeGoals << "-" << m.awayGoals << '\n';
    else cout << "Not played\n";
}

// Output only: print every match of a list.
void printMatches(MatchList H, BSearchTree T) {
    if (H == NULL) cout << "No matches.\n";
    for (PMatch P = H; P != NULL; P = P->next) printMatch(P->info, T);
}

// Linear search: all matches of one team, in date order.
void listSchedule(MatchList H, BSearchTree T, int teamID) {
    bool found = false;
    for (PMatch P = H; P != NULL; P = P->next) {
        if (involves(P->info, teamID)) {
            printMatch(P->info, T);
            found = true;
        }
    }
    if (!found) cout << "No matches.\n";
}

// Linear search by date.
void listMatchesByDate(MatchList H, BSearchTree T, const string& date) {
    bool found = false;
    for (PMatch P = H; P != NULL; P = P->next) {
        if (P->info.date == date) {
            printMatch(P->info, T);
            found = true;
        }
    }
    if (!found) cout << "No matches.\n";
}

void displayStandings(const StandingList& L) {
    cout << left << setw(5) << "Rank" << setw(22) << "Team" << right;
    const char* head[] = {"P", "W", "D", "L", "GF", "GA", "GD", "Pts"};
    for (int i = 0; i < 8; i++) cout << setw(5) << head[i];
    cout << '\n';
    for (int i = 0; i < L.n; i++) {
        const Standing& s = L.E[i];
        cout << left << setw(5) << i + 1 << setw(22) << s.team.name << right
             << setw(5) << s.p << setw(5) << s.w << setw(5) << s.d << setw(5) << s.l
             << setw(5) << s.gf << setw(5) << s.ga << setw(5) << goalDiff(s)
             << setw(5) << points(s) << '\n';
    }
}

void report(ErrorLog& log, const string& error, const string& ok) {
    if (error.empty()) cout << ok << '\n';
    else {
        cout << "Error: " << error << '\n';
        addError(log, error);
    }
}

void printMenu() {
    cout << "\n=== FOOTBALL LEAGUE (TOPIC 06) ===\n"
         << "1 Add team\n2 Search team by ID\n3 Display teams\n"
         << "4 Add match\n5 Search match by ID\n6 Update match result\n"
         << "7 Display all matches\n8 Team schedule\n9 Matches by date\n"
         << "10 Standings\n11 Top-scoring team\n12 Check schedule conflict\n"
         << "13 Errors and conflicts\n0 Save and exit\n";
}

int main() {
    BSearchTree teams = NULL;
    MatchList matches = NULL;
    static ErrorLog log;
    static StandingList table;
    if (!load(teams, matches, log)) {
        for (int i = 0; i < log.n; i++) cerr << log.E[i] << '\n';
        cerr << "CSV missing or invalid. Run inside the project folder.\n";
        return 1;
    }
    while (true) {
        printMenu();
        switch (readNumber("Choice: ")) {
        case 1: {
            Team x;
            x.id = readNumber("Team ID: ");
            x.name = readLine("Name: ");
            x.coach = readLine("Coach: ");
            report(log, addTeam(teams, x), "Added");
            break;
        }
        case 2: {
            PTeam P = findTeam(teams, readNumber("Team ID: "));
            if (P) printTeam(P->info);
            else cout << "Not found\n";
            break;
        }
        case 3:
            printTeams(teams);
            break;
        case 4: {
            Match m;
            m.id = readNumber("Match ID: ");
            m.homeTeamID = readNumber("Home team ID: ");
            m.awayTeamID = readNumber("Away team ID: ");
            m.date = readLine("Date YYYY-MM-DD: ");
            m.homeGoals = m.awayGoals = -1;
            report(log, addMatch(matches, teams, m), "Added");
            break;
        }
        case 5: {
            PMatch P = findMatchByID(matches, readNumber("Match ID: "));
            if (P) printMatch(P->info, teams);
            else cout << "Not found\n";
            break;
        }
        case 6: {
            int id = readNumber("Match ID: ");
            if (!findMatchByID(matches, id)) { cout << "Not found\n"; break; }
            int a = readNumber("Home goals (-1 to reset): ");
            int b = readNumber("Away goals (-1 to reset): ");
            report(log, updateResult(matches, id, a, b), "Updated");
            break;
        }
        case 7:
            printMatches(matches, teams);
            break;
        case 8: {
            int id = readNumber("Team ID: ");
            if (!findTeam(teams, id)) { cout << "Not found\n"; break; }
            listSchedule(matches, teams, id);
            break;
        }
        case 9: {
            string d = readLine("Date YYYY-MM-DD: ");
            if (!validDate(d)) { cout << "Invalid date\n"; break; }
            listMatchesByDate(matches, teams, d);
            break;
        }
        case 10:
            updateStandings(teams, matches, table);
            displayStandings(table);
            break;
        case 11: {
            updateStandings(teams, matches, table);
            static StandingList best;
            findTopScoringTeam(table, best);
            if (best.n == 0) cout << "No played matches.\n";
            for (int i = 0; i < best.n; i++)
                cout << best.E[i].team.name << " | Goals: " << best.E[i].gf << '\n';
            break;
        }
        case 12: {
            int id = readNumber("Team ID: ");
            if (!findTeam(teams, id)) { cout << "Not found\n"; break; }
            string d = readLine("Date YYYY-MM-DD: ");
            if (!validDate(d)) { cout << "Invalid date\n"; break; }
            PMatch C = checkScheduleConflict(matches, id, d);
            if (C) printMatch(C->info, teams);
            else cout << "No conflict: the team is free.\n";
            break;
        }
        case 13:
            if (log.n == 0) cout << "No errors or conflicts.\n";
            for (int i = 0; i < log.n; i++) cout << "- " << log.E[i] << '\n';
            break;
        case 0:
            if (!save(teams, matches)) { cout << "Save failed\n"; break; }
            DestroyList(matches);
            DestroyTree(teams);
            return 0;
        default:
            cout << "Invalid choice\n";
        }
    }
}
