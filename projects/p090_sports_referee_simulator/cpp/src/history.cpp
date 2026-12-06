#include "app.hpp"

using namespace std;

int historyDepth(const vector<Record> &stack) {
    return static_cast<int>(stack.size());
}

bool historyPush(vector<Record> &stack, const Record &record) {
    if (static_cast<int>(stack.size()) >= MAX_HISTORY) {
        return false;
    }
    stack.push_back(record);
    return true;
}

vector<string> historyUndo(Match &match, vector<Record> &stack) {
    if (stack.empty()) {
        return {"ERR UNDO"};
    }
    Record record = stack.back();
    stack.pop_back();
    int idx = findPlayer(match, record.player);
    if (idx < 0) {
        return {"ERR UNDO"};
    }
    Player &player = match.players[idx];
    if (record.kind == "SCORE") {
        player.pts -= record.points;
        match.score[record.team] -= record.points;
        if (!match.playLog.empty()) {
            match.playLog.pop_back();
        }
        if (match.plays > 0) {
            match.plays--;
        }
    } else {
        player.fouls--;
        int opponent = 1 - record.team;
        match.score[opponent] -= record.points;
        if (match.fouls > 0) {
            match.fouls--;
        }
        if (record.ejected) {
            player.ejected = false;
            player.yellow = record.yellowBefore;
        }
    }
    return {"OK UNDO " + record.kind + " " + record.player};
}
