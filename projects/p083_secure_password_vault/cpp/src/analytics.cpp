#include "app.hpp"

int scorePassword(const string &password) {
    int size = static_cast<int>(password.size());
    if (size == 0) {
        return 0;
    }
    bool flags[4] = {false, false, false, false};
    bool seen[128] = {false};
    int classes = 0;
    int repeats = 0;
    int unique = 0;
    char previous = 0;
    for (int index = 0; index < size; index += 1) {
        char ch = password[index];
        int cid = charClass(ch);
        if (!flags[cid]) {
            flags[cid] = true;
            classes += 1;
        }
        unsigned char code = static_cast<unsigned char>(ch);
        if (code < 128 && !seen[code]) {
            seen[code] = true;
            unique += 1;
        }
        if (index > 0 && ch == previous) {
            repeats += 1;
        }
        previous = ch;
    }
    int score = min(size, 20) * 3 + classes * 6 + min(unique, 8) - min(repeats, 8);
    if (score < 0) {
        return 0;
    }
    if (score > 100) {
        return 100;
    }
    return score;
}

string gradeOf(int score) {
    if (score >= 85) {
        return "A";
    }
    if (score >= 70) {
        return "B";
    }
    if (score >= 50) {
        return "C";
    }
    if (score >= 30) {
        return "D";
    }
    return "F";
}

vector<string> statsLine(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>(1, "ERR ARG");
    }
    const string &name = tokens[1];
    if (!validVaultName(name)) {
        return vector<string>(1, "ERR NAME");
    }
    Vault *vault = store.findVault(name);
    if (vault == NULL) {
        return vector<string>(1, "ERR NOVAULT");
    }
    vector<Entry> entries = store.vaultEntries(name);
    int count = static_cast<int>(entries.size());
    map<string, int> grades;
    grades["A"] = 0;
    grades["B"] = 0;
    grades["C"] = 0;
    grades["D"] = 0;
    grades["F"] = 0;
    vector<int> scores;
    for (int index = 0; index < count; index += 1) {
        scores.push_back(entries[index].score);
        grades[entries[index].grade] += 1;
    }
    sort(scores.begin(), scores.end());
    int avg = 0;
    int median = 0;
    int minimum = 0;
    int maximum = 0;
    int weak = 0;
    if (count > 0) {
        int total = 0;
        for (int index = 0; index < count; index += 1) {
            total += scores[index];
        }
        avg = total / count;
        median = scores[(count - 1) / 2];
        minimum = scores[0];
        maximum = scores[count - 1];
        for (int index = 0; index < count; index += 1) {
            if (scores[index] < 50) {
                weak += 1;
            }
        }
    }
    string line = "STATS " + name + " " + to_string(count) + " " + to_string(avg) + " " +
                  to_string(median) + " " + to_string(minimum) + " " + to_string(maximum) + " " +
                  to_string(weak);
    line += " " + to_string(grades["A"]) + " " + to_string(grades["B"]) + " " +
            to_string(grades["C"]) + " " + to_string(grades["D"]) + " " + to_string(grades["F"]);
    return vector<string>(1, line);
}
