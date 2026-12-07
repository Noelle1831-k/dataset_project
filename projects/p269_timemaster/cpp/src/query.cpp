#include "app.hpp"

using namespace std;

vector<string> listReport(State &st, const string &filter) {
    vector<Task *> picked;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        if (filter == "*" || st.tasks[i].tag == filter) {
            picked.push_back(&st.tasks[i]);
        }
    }
    vector<Task *> rows = sortTasks(picked);
    vector<string> lines;
    char buffer[192];
    snprintf(buffer, sizeof(buffer), "OK LIST %d", (int)rows.size());
    lines.push_back(string(buffer));
    for (size_t i = 0; i < rows.size(); i++) {
        snprintf(buffer, sizeof(buffer), "TASK %s %d %d %d %s %s",
                 rows[i]->id.c_str(), rows[i]->prio, rows[i]->rem,
                 rows[i]->deadline, rows[i]->tag.c_str(), rows[i]->state.c_str());
        lines.push_back(string(buffer));
    }
    return lines;
}

string summarizeState(State &st, int depth) {
    int active = (int)activeTasks(st).size();
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "OK STATE %d %d %d %d %d %d", st.day,
             st.capacity, st.score, st.used, active, depth);
    return string(buffer);
}
