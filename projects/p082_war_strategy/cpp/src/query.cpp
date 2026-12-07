#include "app.hpp"
using namespace std;

string state_text(const Game &game, int tid) {
    if (!valid_tid(game, tid)) {
        return error_line("BAD_TERRITORY");
    }
    const Territory &territory = game.terr[tid - 1];
    return "STATE " + to_string(tid) + " " + to_string(territory.owner) + " " +
           to_string(territory.garrison) + " " + to_string(territory.level) + " " +
           to_string(territory.value);
}

vector<string> owner_lines(const Game &game, int owner) {
    vector<string> lines;
    if (owner != 0 && owner != 1) {
        lines.push_back(error_line("BAD_OWNER"));
        return lines;
    }
    for (int index = 1; index <= game.n; index += 1) {
        const Territory &territory = game.terr[index - 1];
        if (territory.owner != owner) {
            continue;
        }
        lines.push_back("T " + to_string(index) + " " + to_string(territory.owner) + " " +
                        to_string(territory.garrison) + " " + to_string(territory.level) + " " +
                        to_string(territory.value));
    }
    lines.push_back("COUNT " + to_string(lines.size()));
    return lines;
}
