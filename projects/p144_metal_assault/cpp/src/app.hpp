#pragma once

#include <string>
#include <vector>

struct Soldier {
    int id = 0;
    int hp = 100;
    int ammo = 30;
    int tier = 1;
    int score = 0;
    int shots = 0;
    int kills = 0;
};

struct Enemy {
    int id = 0;
    int hp = 0;
    int maxhp = 0;
    int threat = 0;
    int armor = 0;
    bool alive = true;
};

struct World {
    bool inited = false;
    int funds = 0;
    std::vector<Soldier> soldiers;
    std::vector<Enemy> enemies;
};

struct Snapshot {
    int funds = 0;
    std::vector<Soldier> soldiers;
    std::vector<Enemy> enemies;
};

namespace app {

const int AMMO_MAX = 30;
const int MAX_TIER = 5;

std::vector<std::string> tokenize(const std::string &line);
std::string cmdName(const std::vector<std::string> &tokens);
bool parseInt(const std::string &tok, int &out);
bool argInt(const std::vector<std::string> &tokens, int idx, int &out);
bool inRange(int value, int low, int high);
bool hasArgs(const std::vector<std::string> &tokens, int count);
std::string err(const std::string &code);

Soldier newSoldier(int sid);
Enemy newEnemy(int eid, int hp, int threat, int armor);
World makeWorld(int n, int funds);
World emptyWorld();
Soldier *findSoldier(World &world, int sid);
Enemy *findEnemy(World &world, int eid);
Snapshot snapshot(const World &world);
void restore(World &world, const Snapshot &snap);
std::vector<Enemy> livingEnemies(const World &world);
int squadKills(const World &world);
int squadScore(const World &world);

std::string spawnEnemy(World &world, const std::vector<std::string> &tokens);
std::string engage(World &world, const std::vector<std::string> &tokens);
std::string reloadWeapon(World &world, const std::vector<std::string> &tokens);
std::string upgradeWeapon(World &world, const std::vector<std::string> &tokens);

void pushHistory(std::vector<Snapshot> &stack, const World &world);
bool popHistory(std::vector<Snapshot> &stack, Snapshot &out);
std::string undoAction(World &world, std::vector<Snapshot> &stack);
void clearHistory(std::vector<Snapshot> &stack);

std::vector<Soldier> rankSoldiers(const World &world, int k);
std::vector<Enemy> sortContacts(const std::vector<Enemy> &enemies);
std::string rankReport(const World &world, int k);

std::string soldierReport(World &world, int sid);
std::string enemyReport(World &world, int eid);
std::string listReport(World &world);
std::string stateReport(World &world);
std::string queryDispatch(World &world, const std::vector<std::string> &tokens);

std::vector<int> scoreValues(const World &world);
int meanOf(const std::vector<int> &values);
int medianOf(std::vector<int> values);
int maxOf(const std::vector<int> &values);
int ammoTotal(const World &world);
std::string statsReport(const World &world);

std::string handleInit(World &world, std::vector<Snapshot> &stack,
                       const std::vector<std::string> &tokens);
std::string handleMutation(World &world, std::vector<Snapshot> &stack,
                           const std::vector<std::string> &tokens);
std::string processTokens(World &world, std::vector<Snapshot> &stack,
                          const std::vector<std::string> &tokens);

}  // namespace app
