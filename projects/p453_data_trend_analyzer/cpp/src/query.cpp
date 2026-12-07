#include "app.hpp"

using namespace std;

namespace app {

Direction classify_score(long long score) {
    if (score >= 100) {
        return DIR_UP;
    }
    if (score <= -100) {
        return DIR_DOWN;
    }
    return DIR_FLAT;
}

int direction_from_text(const string &text) {
    if (text == "UP") {
        return DIR_UP;
    }
    if (text == "DOWN") {
        return DIR_DOWN;
    }
    if (text == "FLAT") {
        return DIR_FLAT;
    }
    if (text == "ALL") {
        return DIR_ALL;
    }
    return -1;
}

bool query_accepts(long long score, Direction direction) {
    if (direction == DIR_ALL) {
        return true;
    }
    return classify_score(score) == direction;
}

}  // namespace app
