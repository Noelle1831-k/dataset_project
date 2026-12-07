#include "app.hpp"

using namespace std;

int Character::power() const {
    return hp * 2 + atk * 3 + def * 2 + spd * 4;
}

bool Character::alive() const {
    return hp > 0;
}

int Battle::find(const string &id) const {
    for (int index = 0; index < static_cast<int>(chars.size()); index += 1) {
        if (chars[index].id == id) {
            return index;
        }
    }
    return -1;
}

Character *Battle::at(int index) {
    return &chars[index];
}

vector<Character *> Battle::living(const string &team) {
    vector<Character *> result;
    for (Character &unit : chars) {
        if (unit.hp > 0 && (team.empty() || unit.team == team[0])) {
            result.push_back(&unit);
        }
    }
    return result;
}

Battle Battle::clone() const {
    Battle copy;
    copy.chars = chars;
    copy.turn = turn;
    return copy;
}

void Battle::restore(const Battle &snapshot) {
    chars = snapshot.chars;
    turn = snapshot.turn;
}
