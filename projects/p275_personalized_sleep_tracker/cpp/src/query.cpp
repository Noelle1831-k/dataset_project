#include "app.hpp"

using namespace std;

int compareKeys(const User &user, const Log &left, const Log &right, int key) {
    if (key == SORT_DATE) {
        if (left.date < right.date) {
            return -1;
        }
        if (left.date > right.date) {
            return 1;
        }
        return 0;
    }
    int leftValue = 0;
    int rightValue = 0;
    if (key == SORT_DUR) {
        leftValue = left.duration();
        rightValue = right.duration();
    } else if (key == SORT_QUALITY) {
        leftValue = left.quality;
        rightValue = right.quality;
    } else {
        leftValue = logScore(user, left);
        rightValue = logScore(user, right);
    }
    if (leftValue < rightValue) {
        return -1;
    }
    if (leftValue > rightValue) {
        return 1;
    }
    return 0;
}

vector<const Log *> orderedLogs(const User &user, int key, bool descending) {
    vector<const Log *> rows;
    for (size_t index = 0; index < user.logs.size(); index += 1) {
        rows.push_back(&user.logs[index]);
    }
    int direction = descending ? -1 : 1;
    sort(rows.begin(), rows.end(), [&](const Log *left, const Log *right) {
        int order = compareKeys(user, *left, *right, key);
        if (order != 0) {
            return order * direction < 0;
        }
        return left->lid < right->lid;
    });
    return rows;
}

void handleList(World &world, const vector<string> &toks) {
    if (toks.size() != 5) {
        cout << "ERR SYNTAX\n";
        return;
    }
    User *user = world.findUser(toks[1]);
    if (user == nullptr) {
        cout << "ERR NOENT\n";
        return;
    }
    int key = 0;
    int order = 0;
    if (!parseSort(toks[2], key) || !parseOrder(toks[3], order)) {
        cout << "ERR ARGS\n";
        return;
    }
    int limit = 0;
    if (!parseInt(toks[4], limit)) {
        cout << "ERR SYNTAX\n";
        return;
    }
    if (limit < 1 || limit > 1000) {
        cout << "ERR DOMAIN\n";
        return;
    }
    vector<const Log *> rows = orderedLogs(*user, key, order == 1);
    int shown = 0;
    while (shown < static_cast<int>(rows.size()) && shown < limit) {
        const Log *log = rows[shown];
        cout << "ROW " << log->lid << " " << log->date << " " << log->duration()
             << " " << log->quality << " " << logScore(*user, *log) << "\n";
        shown += 1;
    }
    cout << "END " << shown << "\n";
}
