#include "app.hpp"

using namespace std;

vector<string> addTask(State &st, vector<Entry> &stack,
                       const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 5) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (!isId(args[0])) {
        lines.push_back("ERR ID");
        return lines;
    }
    int prio = 0;
    if (!parseInteger(args[1], 1, 5, prio)) {
        lines.push_back("ERR PRIO");
        return lines;
    }
    int minutes = 0;
    if (!parseInteger(args[2], 1, 1440, minutes)) {
        lines.push_back("ERR MINUTES");
        return lines;
    }
    int deadline = 0;
    if (!parseInteger(args[3], 1, 365, deadline)) {
        lines.push_back("ERR DEADLINE");
        return lines;
    }
    if (!isTag(args[4])) {
        lines.push_back("ERR TAG");
        return lines;
    }
    if (findTask(st, args[0]) != NULL) {
        lines.push_back("ERR DUP_ID");
        return lines;
    }
    pushHistory(stack, st, "ADD");
    st.tasks.push_back(makeTask(args[0], prio, minutes, deadline, args[4]));
    lines.push_back("OK ADD " + args[0]);
    return lines;
}

vector<string> updateTask(State &st, vector<Entry> &stack,
                          const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 4) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (!isId(args[0])) {
        lines.push_back("ERR ID");
        return lines;
    }
    int prio = 0;
    if (!parseInteger(args[1], 1, 5, prio)) {
        lines.push_back("ERR PRIO");
        return lines;
    }
    int minutes = 0;
    if (!parseInteger(args[2], 1, 1440, minutes)) {
        lines.push_back("ERR MINUTES");
        return lines;
    }
    int deadline = 0;
    if (!parseInteger(args[3], 1, 365, deadline)) {
        lines.push_back("ERR DEADLINE");
        return lines;
    }
    Task *task = findTask(st, args[0]);
    if (task == NULL) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    pushHistory(stack, st, "UPDATE");
    task->prio = prio;
    task->minutes = minutes;
    task->deadline = deadline;
    task->spent = 0;
    task->rem = minutes;
    task->state = "ACTIVE";
    lines.push_back("OK UPDATE " + args[0]);
    return lines;
}

vector<string> deleteTask(State &st, vector<Entry> &stack,
                          const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    if (!isId(args[0])) {
        lines.push_back("ERR ID");
        return lines;
    }
    int index = -1;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        if (st.tasks[i].id == args[0]) {
            index = (int)i;
            break;
        }
    }
    if (index < 0) {
        lines.push_back("ERR NO_ID");
        return lines;
    }
    pushHistory(stack, st, "DEL");
    st.tasks.erase(st.tasks.begin() + index);
    lines.push_back("OK DEL " + args[0]);
    return lines;
}

static void simulateDay(State &st, int &alloc, int &done, int &gain) {
    vector<Task *> cands = orderActive(st);
    int avail = st.capacity;
    alloc = 0;
    done = 0;
    gain = 0;
    size_t head = 0;
    while (avail > 0 && head < cands.size()) {
        Task *task = cands[head];
        int take = task->rem < avail ? task->rem : avail;
        task->rem -= take;
        task->spent += take;
        gain += take * task->prio;
        avail -= take;
        alloc += take;
        if (task->rem == 0) {
            task->state = "DONE";
            done++;
            gain += 200;
            head++;
        }
    }
}

vector<string> stepDays(State &st, vector<Entry> &stack,
                        const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    int days = 0;
    if (!parseInteger(args[0], 1, 365, days)) {
        lines.push_back("ERR DAYS");
        return lines;
    }
    pushHistory(stack, st, "STEP");
    int totalAlloc = 0;
    int totalDone = 0;
    int totalLate = 0;
    for (int d = 0; d < days; d++) {
        int alloc = 0;
        int done = 0;
        int gain = 0;
        simulateDay(st, alloc, done, gain);
        totalAlloc += alloc;
        totalDone += done;
        for (size_t i = 0; i < st.tasks.size(); i++) {
            if (st.tasks[i].state == "ACTIVE" && st.tasks[i].deadline <= st.day) {
                st.tasks[i].state = "MISSED";
                totalLate++;
                gain -= 300;
            }
        }
        st.score += gain;
        st.used = alloc;
        st.day++;
    }
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "OK STEP %d %d %d %d %d", days, totalAlloc,
             totalDone, totalLate, st.score);
    lines.push_back(string(buffer));
    return lines;
}
