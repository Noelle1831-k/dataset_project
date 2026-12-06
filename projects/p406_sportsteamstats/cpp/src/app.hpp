#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

struct Game {
    int gid;
    std::string team;
    long long goals;
    long long assists;
    long long shots;
    long long possession;
    Game();
    Game(int id, const std::string& name, long long g, long long a,
         long long s, long long p);
    long long points() const;
    Game clone() const;
};

struct Store {
    std::map<int, Game> games;
    std::vector<int> order;
    std::size_t capacity;
    Store();
    Game* find(int gid);
    bool has(int gid) const;
    bool insert(const Game& game);
    bool remove(int gid, Game& out);
    bool replace(const Game& game);
    std::size_t size() const;
    std::vector<Game> all() const;
    std::vector<std::string> teams() const;
    std::vector<Game> byTeam(const std::string& team) const;
};

struct Entry {
    std::string kind;
    Game before;
    long long extra;
    Entry();
    Entry(const std::string& k, const Game& game, long long bonus);
};

struct History {
    std::vector<Entry> entries;
    std::size_t limit;
    History();
    void push(const Entry& entry);
    bool pop(Entry& out);
    std::size_t size() const;
    bool empty() const;
    void clear();
};

struct App {
    Store store;
    History history;
};

class MutationError : public std::exception {
public:
    explicit MutationError(const std::string& text);
    const char* what() const noexcept override;
private:
    std::string code;
};

std::vector<std::string> tokenize(const std::string& line);
bool parseInt(const std::string& text, long long& out);
bool parsePositive(const std::string& text, int& out);
bool parseNonNegative(const std::string& text, long long& out);
bool parsePercent(const std::string& text, long long& out);
bool parseTeam(const std::string& text, std::string& out);
bool isField(const std::string& name);
bool isMutation(const std::string& name);
bool isCommand(const std::string& name);
bool validArity(std::size_t given, std::size_t expected);

Entry addGame(App& app, const std::vector<std::string>& argv);
Entry updateGame(App& app, const std::vector<std::string>& argv);
Entry deleteGame(App& app, const std::vector<std::string>& argv);
Entry scoreGoals(App& app, const std::vector<std::string>& argv);
bool applyAdd(App& app, const Game& game);
bool applyGoal(App& app, const Game& game, long long amount);

void record(App& app, const Entry& entry);
int rollback(App& app);
std::size_t replay(App& app, const std::vector<Entry>& entries);

Game* byId(App& app, int gid);
std::vector<Game> listAll(App& app);
std::vector<Game> filterTeam(App& app, const std::string& team);
std::vector<Game> filterMinGoals(App& app, long long floor);
std::vector<Game> filterRange(App& app, int low, int high);
long long totalGoals(App& app, const std::string& team);

int compare(const Game& left, const Game& right);
std::vector<Game> sortRows(std::vector<Game> rows);
std::vector<Game> topK(const std::vector<Game>& rows, std::size_t k);
std::vector<Game> mergeSorted(const std::vector<Game>& left,
                              const std::vector<Game>& right);
std::string leader(App& app);
std::vector<std::pair<int, Game> > rankPositions(const std::vector<Game>& rows,
                                                 std::size_t limit);

long long meanOf(long long total, long long count);
long long medianOf(const std::vector<Game>& rows);
std::vector<Game> collectAll(App& app);
std::vector<Game> collectTeam(App& app, const std::string& team);
std::string bestTeam(const std::vector<Game>& rows);
std::string formatStats(const std::vector<Game>& rows, const std::string& label,
                        bool scoped);
std::string formatRank(int pos, const Game& game);
std::string formatGame(const Game& game);
long long improvement(const std::vector<Game>& rows);

#endif
