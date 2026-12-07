#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

static const int MAX_GAMES = 200;
static const int MAX_HISTORY = 512;
static const int MAX_ID_LEN = 20;
static const int MAX_NAME_LEN = 31;
static const int MAX_THEME_LEN = 20;
static const int MAX_INT_MAGNITUDE = 1000000000;

static const int MIN_PLAYERS = 1;
static const int MAX_PLAYERS = 20;
static const int MIN_DURATION = 5;
static const int MAX_DURATION = 600;
static const int MIN_COMPLEXITY = 1;
static const int MAX_COMPLEXITY = 5;
static const int MAX_RATING = 100;

static const int F_NAME = 1;
static const int F_MINP = 2;
static const int F_MAXP = 3;
static const int F_DUR = 4;
static const int F_CX = 5;
static const int F_RATING = 6;
static const int F_THEME = 7;

static const int K_ADD = 1;
static const int K_DEL = 2;
static const int K_UPDATE = 3;
static const int K_PREF = 4;

static const int MIN_LIMIT = 1;
static const int MAX_LIMIT = 100;
static const int DURATION_WINDOW = 90;
static const int COMPLEXITY_WINDOW = 2;

struct Game {
    std::string id;
    std::string name;
    int minp;
    int maxp;
    int dur;
    int cx;
    int rating;
    std::string theme;
};

struct HistRecord {
    int kind;
    std::string id;
    Game snapshot;
    int field;
    int old_int;
    std::string old_str;
    int old_prefs[3];
    std::string old_theme;
};

struct Store {
    std::vector<Game> games;
    int pref_players;
    int pref_dur;
    int pref_cx;
    std::string pref_theme;
    std::vector<HistRecord> hist;
    int adds;
    int undos;
};

/* parser.cpp */
bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool is_ident(const std::string &text);
bool is_word(const std::string &text, std::size_t limit);
bool parse_int_strict(const std::string &text, int &out);
int field_id(const std::string &token);
int abs_int(int value);

/* store.cpp */
Store new_store();
Game clone_game(const Game &game);
int index_of(const Store &store, const std::string &game_id);
const Game *find_game(const Store &store, const std::string &game_id);
Game *find_game_mut(Store &store, const std::string &game_id);
bool insert_game(Store &store, const Game &game);
bool remove_game(Store &store, const std::string &game_id);
int game_count(const Store &store);

/* mutations.cpp */
std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_pref(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_update(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_del(Store &store, const std::vector<std::string> &tokens);
bool numeric_ok(int field, int value, const Game &game);

/* history.cpp */
void push_record(Store &store, const HistRecord &record);
std::vector<std::string> cmd_undo(Store &store);

/* query.cpp */
bool search_matches(const Game &game, int mode, const std::string &needle, int bound);
std::vector<std::string> cmd_search(Store &store, const std::vector<std::string> &tokens);

/* ranking.cpp */
int score_game(const Game &game, const Store &store);
bool eligible(const Game &game, const Store &store);
std::vector<std::string> cmd_rec(Store &store, const std::vector<std::string> &tokens);

/* analytics.cpp */
std::vector<std::string> cmd_stats(const Store &store);

/* main.cpp */
std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens);
int run(std::istream &input);

#endif
