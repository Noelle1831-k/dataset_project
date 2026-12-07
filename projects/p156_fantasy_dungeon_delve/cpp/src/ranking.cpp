#include "app.hpp"

using namespace std;

long long efficiency(const Room &room) {
    return static_cast<long long>(room.reward) * 10000LL / room.threat;
}

vector<string> rank_rooms(Game &game, int limit) {
    if (!game.ready) {
        return {"ERR STATE"};
    }
    if (limit < 1 || limit > 1000) {
        return {"ERR DOMAIN"};
    }
    vector<Room> candidates;
    for (const Room &room : game.rooms) {
        if (room.status == STATUS_CLEARED) {
            candidates.push_back(room);
        }
    }
    sort(candidates.begin(), candidates.end(), [](const Room &left, const Room &right) {
        long long left_eff = efficiency(left);
        long long right_eff = efficiency(right);
        if (left_eff != right_eff) {
            return left_eff > right_eff;
        }
        if (left.reward != right.reward) {
            return left.reward > right.reward;
        }
        if (left.threat != right.threat) {
            return left.threat < right.threat;
        }
        return left.id < right.id;
    });
    size_t picked = min(static_cast<size_t>(limit), candidates.size());
    vector<string> lines;
    for (size_t index = 0; index < picked; index += 1) {
        const Room &room = candidates[index];
        lines.push_back("RANK " + to_string(index + 1) + " " + room.id + " "
            + to_string(efficiency(room)) + " " + to_string(room.reward) + " "
            + to_string(room.threat));
    }
    lines.push_back("COUNT " + to_string(picked));
    return lines;
}
