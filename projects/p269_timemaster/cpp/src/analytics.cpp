#include "app.hpp"

using namespace std;

static string topTag(const State &st) {
    map<string, int> counts;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        counts[st.tasks[i].tag] += 1;
    }
    string best = "-";
    int bestCount = 0;
    for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > bestCount) {
            bestCount = it->second;
            best = it->first;
        }
    }
    return best;
}

string statsReport(State &st) {
    int total = (int)st.tasks.size();
    int active = countState(st, "ACTIVE");
    int done = countState(st, "DONE");
    int missed = countState(st, "MISSED");
    int sumRem = 0;
    int sumSpent = 0;
    int sumPrio = 0;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        sumRem += st.tasks[i].rem;
        sumSpent += st.tasks[i].spent;
        sumPrio += st.tasks[i].prio;
    }
    int avg = total == 0 ? 0 : (sumPrio * 100) / total;
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK STATS %d %d %d %d %d %d %d %s", total,
             active, done, missed, sumRem, sumSpent, avg, topTag(st).c_str());
    return string(buffer);
}

vector<string> tagsReport(State &st) {
    map<string, int> counts;
    map<string, int> minutes;
    map<string, int> spent;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        const Task &task = st.tasks[i];
        counts[task.tag] += 1;
        minutes[task.tag] += task.minutes;
        spent[task.tag] += task.spent;
    }
    vector<string> names;
    for (map<string, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        names.push_back(it->first);
    }
    sort(names.begin(), names.end(), [&counts](const string &a, const string &b) {
        if (counts[a] != counts[b]) {
            return counts[a] > counts[b];
        }
        return a < b;
    });
    vector<string> lines;
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK TAGS %d", (int)names.size());
    lines.push_back(string(buffer));
    for (size_t i = 0; i < names.size(); i++) {
        const string &tag = names[i];
        snprintf(buffer, sizeof(buffer), "TAG %s %d %d %d", tag.c_str(), counts[tag],
                 minutes[tag], spent[tag]);
        lines.push_back(string(buffer));
    }
    return lines;
}
