#ifndef FANTASY_PET_APP_HPP
#define FANTASY_PET_APP_HPP

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

constexpr int MAX_PETS = 100;
constexpr int MAX_HISTORY = 100;

struct Pet {
    std::string petId;
    std::string species;
    int power;
    int speed;
    int wisdom;
    int fly;
    int race;
    int battle;
    int energy;
    int wins;
    int losses;
};

struct Snapshot {
    std::vector<Pet> pets;
};

struct Game {
    std::vector<Pet> pets;
    std::vector<Snapshot> history;

    Pet *find(const std::string &petId);
    const Pet *find(const std::string &petId) const;
    bool hasRoom() const;
    void insert(const Pet &pet);
    std::vector<Pet *> mutablePets();
    std::vector<const Pet *> view() const;
    Snapshot capture() const;
    void restore(const Snapshot &snapshot);
};

std::vector<std::string> tokenize(const std::string &line);
bool parseId(const std::string &token, std::string &value);
bool parseInteger(const std::string &token, int low, int high, int &value);
bool parseSpecies(const std::string &token, bool allowAll, std::string &value);
bool parseSkill(const std::string &token, std::string &value);
std::string commandName(const std::string &token);

int overallScore(const Pet &pet);
int contestScore(const Pet &pet, const std::string &mode);
std::vector<const Pet *> rankPets(const std::vector<const Pet *> &pets);
std::vector<Pet *> rankPets(const std::vector<Pet *> &pets);
bool contestWinner(const Pet &first, const Pet &second, const std::string &mode,
                   std::string &winnerId, std::string &loserId,
                   int &firstScore, int &secondScore);

int historyAvailable(const Game &game);
int historyTrim(Game &game);
int historyRecord(Game &game);
bool historyCanUndo(const Game &game, int steps);
bool historyUndo(Game &game, int steps);

std::string formatPet(const Pet &pet);
std::vector<const Pet *> selectPets(const std::vector<const Pet *> &pets,
                                    const std::string &species, int minimum,
                                    bool useMinimum);
std::vector<std::string> runQuery(Game &game, const std::vector<std::string> &args);

std::string addPet(Game &game, const std::vector<std::string> &args);
std::string trainPet(Game &game, const std::vector<std::string> &args);
std::string runContest(Game &game, const std::vector<std::string> &args);
std::string runTournament(Game &game, const std::vector<std::string> &args);

int medianValue(const std::vector<int> &values);
std::string summarize(const std::vector<const Pet *> &pets);
std::vector<std::string> runStats(Game &game, const std::vector<std::string> &args);

#endif
