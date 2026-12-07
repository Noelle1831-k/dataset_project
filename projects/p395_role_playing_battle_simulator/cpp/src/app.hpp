#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

const int MAX_CHARS = 64;
const int MAX_HISTORY = 128;

struct ParseError {
    std::string code;
    explicit ParseError(std::string value) : code(std::move(value)) {}
};

struct Character {
    std::string id;
    char team;
    int hp;
    int atk;
    int def;
    int spd;
    int power() const;
    bool alive() const;
};

struct Battle {
    std::vector<Character> chars;
    int turn;
    int find(const std::string &id) const;
    Character *at(int index);
    std::vector<Character *> living(const std::string &team = "");
    Battle clone() const;
    void restore(const Battle &snapshot);
};

struct Snapshot {
    Battle battle;
    std::string label;
};

struct History {
    std::vector<Snapshot> entries;
    void record(const Battle &battle, const std::string &label);
    Snapshot pop();
};

struct AddArgs {
    std::string id;
    char team;
    int hp;
    int atk;
    int def;
    int spd;
};

struct UpdateArgs {
    std::string id;
    std::string field;
    bool is_team;
    int number;
    char team;
};

struct QueryArgs {
    std::string team;
    std::string status;
};

std::vector<std::string> tokenizeLine(const std::string &line);
bool isValidId(const std::string &text);
int parseIntStrict(const std::string &text, int low, int high);
std::string parseTeam(const std::string &text, bool allow_all);
std::string parseStatus(const std::string &text);
AddArgs parseAdd(const std::vector<std::string> &args);
UpdateArgs parseUpdate(const std::vector<std::string> &args);
QueryArgs parseQuery(const std::vector<std::string> &args);
int parseRank(const std::vector<std::string> &args);
std::string parseStats(const std::vector<std::string> &args);

std::string addCharacter(Battle &battle, History &history,
                         const std::vector<std::string> &args);
std::string updateCharacter(Battle &battle, History &history,
                            const std::vector<std::string> &args);
std::string deleteCharacter(Battle &battle, History &history,
                            const std::vector<std::string> &args);
std::string stepBattle(Battle &battle, History &history,
                       const std::vector<std::string> &args);
std::string undoCommand(Battle &battle, History &history,
                        const std::vector<std::string> &args);
std::string runQuery(const Battle &battle,
                     const std::vector<std::string> &args);
std::string runRank(const Battle &battle,
                    const std::vector<std::string> &args);
std::string runStats(const Battle &battle,
                     const std::vector<std::string> &args);

#endif
