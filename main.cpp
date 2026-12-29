#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
using namespace std;

// Data models: matches store team IDs, not duplicate team names.
struct Team {
    int id;
    string name;
};

struct Match {
    int id, homeTeamID, awayTeamID;
    string date;
    int homeGoals = -1, awayGoals = -1;

    bool played() const {
        return homeGoals >= 0 && awayGoals >= 0;
    }
};

// BST: smaller IDs go left, larger IDs go right.
struct Node {
    Team t;
    Node *left = nullptr, *right = nullptr;
    explicit Node(Team x) : t(x) {}
};

class TeamTree {
    Node* root = nullptr;

    static Node* insert(Node* n, Team t) {
        if (!n) return new Node(t);
        if (t.id < n->t.id)
            n->left = insert(n->left, t);
        else if (t.id > n->t.id)
            n->right = insert(n->right, t);
        return n;
    }

    // Delete a BST node. For two children, use the in-order successor.
    static Node* erase(Node* n, int id) {
        if (!n) return nullptr;
        if (id < n->t.id) {
            n->left = erase(n->left, id);
        } else if (id > n->t.id) {
            n->right = erase(n->right, id);
        } else {
            if (!n->left || !n->right) {
                Node* p = n->left ? n->left : n->right;
                delete n;
                return p;
            }
            Node* s = n->right;
            while (s->left) s = s->left;
            n->t = s->t;
            n->right = erase(n->right, s->t.id);
        }
        return n;
    }

    // In-order traversal returns teams in ascending ID order.
    static void walk(Node* n, vector<Team>& v) {
        if (!n) return;
        walk(n->left, v);
        v.push_back(n->t);
        walk(n->right, v);
    }

    // Pre-order traversal preserves BST shape when saving to CSV.
    static void walkPre(Node* n, vector<Team>& v) {
        if (!n) return;
        v.push_back(n->t);
        walkPre(n->left, v);
        walkPre(n->right, v);
    }

    static void clear(Node* n) {
        if (!n) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }

public:
    ~TeamTree() { clear(root); }

    // BST search: O(h), where h is tree height.
    Team* find(int id) {
        Node* n = root;
        while (n) {
            if (id == n->t.id) return &n->t;
            n = id < n->t.id ? n->left : n->right;
        }
        return nullptr;
    }

    bool add(Team t) {
        if (t.id <= 0 || t.name.empty() ||
            t.name.find_first_of(",\r\n") != string::npos || find(t.id))
            return false;
        root = insert(root, t);
        return true;
    }

    bool remove(int id) {
        if (!find(id)) return false;
        root = erase(root, id);
        return true;
    }

    vector<Team> all() {
        vector<Team> v;
        walk(root, v);
        return v;
    }

    vector<Team> preOrder() {
        vector<Team> v;
        walkPre(root, v);
        return v;
    }
};

struct MatchNode {
    Match m;
    MatchNode* next = nullptr;
    explicit MatchNode(Match x) : m(x) {}
};

// Validate calendar dates, including leap years.
bool validDate(const string& s) {
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (int i = 0; i < 10; i++)
        if (i != 4 && i != 7 && (s[i] < '0' || s[i] > '9'))
            return false;
    int y = stoi(s.substr(0, 4));
    int m = stoi(s.substr(5, 2));
    int d = stoi(s.substr(8, 2));
    if (y < 1 || m < 1 || m > 12) return false;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[1] = 29;
    return d >= 1 && d <= days[m - 1];
}

// Singly linked list: matches are ordered by date, then match ID.
class MatchList {
    MatchNode* head = nullptr;

public:
    ~MatchList() {
        while (head) {
            auto p = head;
            head = head->next;
            delete p;
        }
    }

    Match* find(int id) {
        for (auto p = head; p; p = p->next)
            if (p->m.id == id) return &p->m;
        return nullptr;
    }

    // Linear search: is either team already playing on m.date?
    bool hasConflict(const Match& m) {
        for (auto p = head; p; p = p->next) {
            const Match& x = p->m;
            if (x.id != m.id && x.date == m.date &&
                (x.homeTeamID == m.homeTeamID || x.homeTeamID == m.awayTeamID ||
                 x.awayTeamID == m.homeTeamID || x.awayTeamID == m.awayTeamID))
                return true;
        }
        return false;
    }

    // Linear search: every match of one team.
    vector<Match> listSchedule(int teamID) {
        vector<Match> v;
        for (auto p = head; p; p = p->next)
            if (p->m.homeTeamID == teamID || p->m.awayTeamID == teamID)
                v.push_back(p->m);
        return v;
    }

    bool add(Match m, TeamTree& t) {
        if (m.id <= 0 || find(m.id) || m.homeTeamID == m.awayTeamID ||
            !t.find(m.homeTeamID) || !t.find(m.awayTeamID) ||
            !validDate(m.date) || hasConflict(m) ||
            !(m.played() || (m.homeGoals == -1 && m.awayGoals == -1)))
            return false;

        // Find insertion position and reconnect the next pointers.
        auto n = new MatchNode(m);
        MatchNode** p = &head;
        while (*p && ((*p)->m.date < m.date ||
               ((*p)->m.date == m.date && (*p)->m.id < m.id)))
            p = &(*p)->next;
        n->next = *p;
        *p = n;
        return true;
    }

    bool remove(int id) {
        MatchNode** p = &head;
        while (*p && (*p)->m.id != id) p = &(*p)->next;
        if (!*p) return false;
        auto old = *p;
        *p = old->next;
        delete old;
        return true;
    }

    bool uses(int id) {
        for (auto p = head; p; p = p->next)
            if (p->m.homeTeamID == id || p->m.awayTeamID == id) return true;
        return false;
    }

    vector<Match> all() {
        vector<Match> v;
        for (auto p = head; p; p = p->next) v.push_back(p->m);
        return v;
    }

    // Linear search: collect every match on the requested date.
    vector<Match> byDate(string d) {
        vector<Match> v;
        for (auto p = head; p; p = p->next)
            if (p->m.date == d) v.push_back(p->m);
        return v;
    }
};

struct Standing {
    Team t;
    int p = 0, w = 0, d = 0, l = 0;
    long long gf = 0, ga = 0;
    int points() const { return 3 * w + d; }
    long long gd() const { return gf - ga; }
};

// Ranking rules: points, goal difference, goals scored, then ID.
bool before(const Standing& a, const Standing& b) {
    if (a.points() != b.points()) return a.points() > b.points();
    if (a.gd() != b.gd()) return a.gd() > b.gd();
    if (a.gf != b.gf) return a.gf > b.gf;
    return a.t.id < b.t.id;
}

// Merge sort: divide, recursively sort, then merge two sorted halves.
void mergeSort(vector<Standing>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    vector<Standing> tmp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (before(a[j], a[i])) tmp.push_back(a[j++]);
        else tmp.push_back(a[i++]);
    }
    while (i <= m) tmp.push_back(a[i++]);
    while (j <= r) tmp.push_back(a[j++]);
    for (int k = 0; k < (int)tmp.size(); k++) a[l + k] = tmp[k];
}

// Recalculate from completed matches, so editing results never double-counts.
vector<Standing> standings(TeamTree& t, MatchList& ms) {
    vector<Standing> a;
    for (auto x : t.all()) a.push_back({x});
    for (auto m : ms.all()) {
        if (!m.played()) continue;
        for (auto& s : a) {
            bool home = s.t.id == m.homeTeamID;
            if (!home && s.t.id != m.awayTeamID) continue;
            int f = home ? m.homeGoals : m.awayGoals;
            int g = home ? m.awayGoals : m.homeGoals;
            s.p++;
            s.gf += f;
            s.ga += g;
            if (f > g) s.w++;
            else if (f == g) s.d++;
            else s.l++;
        }
    }
    if (!a.empty()) mergeSort(a, 0, (int)a.size() - 1);
    return a;
}

int number(string prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) exit(0);
        istringstream in(s);
        int x;
        char c;
        if (in >> x && !(in >> c)) return x;
        cout << "Invalid integer.\n";
    }
}

string line(string prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

void printMatches(vector<Match> v, TeamTree& t) {
    if (v.empty()) cout << "No matches.\n";
    for (auto m : v) {
        cout << m.id << " | " << m.date << " | "
             << t.find(m.homeTeamID)->name << " vs "
             << t.find(m.awayTeamID)->name << " | ";
        if (m.played()) cout << m.homeGoals << ":" << m.awayGoals;
        else cout << "Scheduled";
        cout << '\n';
    }
}

bool save(TeamTree& t, MatchList& ms) {
    ofstream a("teams.csv"), b("matches.csv");
    if (!a || !b) return false;
    a << "id,name\n";
    b << "id,home,away,date,home_goals,away_goals\n";
    for (auto x : t.preOrder()) a << x.id << ',' << x.name << '\n';
    for (auto x : ms.all())
        b << x.id << ',' << x.homeTeamID << ',' << x.awayTeamID << ','
          << x.date << ',' << x.homeGoals << ',' << x.awayGoals << '\n';
    a.flush();
    b.flush();
    return bool(a) && bool(b);
}

// Check numeric CSV fields completely, rather than accepting prefixes like 1abc.
int csvInt(const string& field) {
    size_t pos = 0;
    int value = stoi(field, &pos);
    if (pos != field.size()) throw 0;
    return value;
}

// Fail closed on missing or malformed CSV files to protect existing data.
bool load(TeamTree& t, MatchList& ms) {
    ifstream a("teams.csv"), b("matches.csv");
    if (!a || !b) {
        cerr << "Cannot open teams.csv or matches.csv. Run from the project folder.\n";
        return false;
    }
    string s;
    auto stripCR = [](string& row) {
        if (!row.empty() && row.back() == '\r') row.pop_back();
    };
    if (!getline(a, s)) return false;
    stripCR(s);
    if (s != "id,name") return false;
    int bad = 0;
    while (getline(a, s)) {
        stripCR(s);
        try {
            auto p = s.find(',');
            if (p == string::npos) throw 0;
            if (!t.add({csvInt(s.substr(0, p)), s.substr(p + 1)})) bad++;
        } catch (...) {
            bad++;
        }
    }
    if (a.bad()) return false;
    if (!getline(b, s)) return false;
    stripCR(s);
    if (s != "id,home,away,date,home_goals,away_goals") return false;
    while (getline(b, s)) {
        stripCR(s);
        try {
            istringstream in(s);
            vector<string> f;
            string v;
            while (getline(in, v, ',')) f.push_back(v);
            if (f.size() != 6 || (!s.empty() && s.back() == ',')) throw 0;
            if (!ms.add({csvInt(f[0]), csvInt(f[1]), csvInt(f[2]),
                         f[3], csvInt(f[4]), csvInt(f[5])}, t)) bad++;
        } catch (...) {
            bad++;
        }
    }
    if (bad) cerr << "Invalid CSV rows: " << bad << '\n';
    return bad == 0 && !b.bad();
}

int main() {
    TeamTree t;
    MatchList ms;
    if (!load(t, ms)) {
        cerr << "Data load failed. No CSV files were changed.\n";
        return 1;
    }
    while (true) {
        cout << "\n=== FOOTBALL LEAGUE MANAGEMENT ===\n"
             << "1 Add team\n2 Delete team\n3 Rename team\n"
             << "4 Search team by ID\n5 Display teams\n6 Add match\n"
             << "7 Delete match\n8 Update match result\n"
             << "9 Search matches by date\n10 Display schedule\n"
             << "11 Standings\n12 Statistics\n13 Save CSV\n"
             << "14 Reschedule match\n15 Team schedule\n"
             << "16 Top-scoring team\n0 Save and exit\n";
        int c = number("Choice: ");
        if (c == 0) {
            if (save(t, ms)) {
                cout << "Saved.\n";
                return 0;
            }
            cout << "Save failed. Check files and try again.\n";
            continue;
        }
        switch (c) {
        case 1: {
            int id = number("Team ID: ");
            cout << (t.add({id, line("Name: ")}) ? "Added\n" :
                     "Invalid or duplicate team\n");
            break;
        }
        case 2: {
            int id = number("Team ID: ");
            if (ms.uses(id)) cout << "Delete associated matches first.\n";
            else cout << (t.remove(id) ? "Deleted\n" : "Not found\n");
            break;
        }
        case 3: {
            auto p = t.find(number("Team ID: "));
            if (!p) { cout << "Not found\n"; break; }
            string s = line("New name: ");
            if (s.empty() || s.find_first_of(",\r\n") != string::npos)
                cout << "Invalid name\n";
            else {
                p->name = s;
                cout << "Updated\n";
            }
            break;
        }
        case 4: {
            auto p = t.find(number("Team ID: "));
            if (p) cout << p->id << " " << p->name << '\n';
            else cout << "Not found\n";
            break;
        }
        case 5:
            for (auto x : t.all()) cout << x.id << " " << x.name << '\n';
            break;
        case 6: {
            Match m;
            m.id = number("Match ID: ");
            m.homeTeamID = number("Home ID: ");
            m.awayTeamID = number("Away ID: ");
            m.date = line("Date YYYY-MM-DD: ");
            cout << (ms.add(m, t) ? "Added\n" : "Invalid, duplicate or schedule conflict\n");
            break;
        }
        case 7:
            cout << (ms.remove(number("Match ID: ")) ? "Deleted\n" : "Not found\n");
            break;
        case 8: {
            auto p = ms.find(number("Match ID: "));
            if (!p) { cout << "Not found\n"; break; }
            int a = number("Home goals (-1 to reset): ");
            int b = number("Away goals (-1 to reset): ");
            if ((a >= 0 && b >= 0) || (a == -1 && b == -1)) {
                p->homeGoals = a;
                p->awayGoals = b;
                cout << "Updated\n";
            } else cout << "Invalid score\n";
            break;
        }
        case 9:
            printMatches(ms.byDate(line("Date YYYY-MM-DD: ")), t);
            break;
        case 10:
            printMatches(ms.all(), t);
            break;
        case 11: {
            auto a = standings(t, ms);
            cout << left << setw(5) << "Rank" << setw(22) << "Team"
                 << right << setw(4) << "P" << setw(4) << "W"
                 << setw(4) << "D" << setw(4) << "L" << setw(5) << "GF"
                 << setw(5) << "GA" << setw(5) << "GD" << setw(5) << "Pts" << '\n';
            int i = 0;
            for (auto s : a)
                cout << left << setw(5) << ++i << setw(22) << s.t.name
                     << right << setw(4) << s.p << setw(4) << s.w
                     << setw(4) << s.d << setw(4) << s.l << setw(5) << s.gf
                     << setw(5) << s.ga << setw(5) << s.gd()
                     << setw(5) << s.points() << '\n';
            break;
        }
        case 12: {
            int played = 0, draws = 0;
            long long goals = 0;
            auto v = ms.all();
            for (auto m : v) {
                if (!m.played()) continue;
                played++;
                goals += (long long)m.homeGoals + m.awayGoals;
                draws += m.homeGoals == m.awayGoals;
            }
            cout << "Teams: " << t.all().size() << " | Matches: " << v.size()
                 << " | Played: " << played << " | Pending: " << v.size() - played
                 << " | Goals: " << goals << " | Draws: " << draws << '\n';
            break;
        }
        case 13:
            cout << (save(t, ms) ? "Saved\n" : "Save failed\n");
            break;
        case 14: {
            int id = number("Match ID: ");
            auto p = ms.find(id);
            if (!p) { cout << "Not found\n"; break; }
            string d = line("New date YYYY-MM-DD: ");
            if (!validDate(d)) { cout << "Invalid date\n"; break; }
            Match m = *p;
            m.date = d;
            if (ms.hasConflict(m)) {  // check BEFORE removing the match
                cout << "Schedule conflict\n";
                break;
            }
            ms.remove(id);
            ms.add(m, t);
            cout << "Updated\n";
            break;
        }
        case 15:
            printMatches(ms.listSchedule(number("Team ID: ")), t);
            break;
        case 16: {
            auto a = standings(t, ms);
            long long best = 0;  // linear maximum
            for (auto s : a)
                if (s.gf > best) best = s.gf;
            for (auto s : a)
                if (s.gf == best) cout << s.t.name << " | Goals: " << best << '\n';
            break;
        }
        default:
            cout << "Invalid choice\n";
        }
    }
}
