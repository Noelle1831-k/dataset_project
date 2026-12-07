#include "app.hpp"

using namespace std;

State newState(int capacity) {
    State st;
    st.capacity = capacity;
    st.day = 1;
    st.score = 0;
    st.used = 0;
    st.tasks.clear();
    return st;
}

Task *findTask(State &st, const string &id) {
    for (size_t i = 0; i < st.tasks.size(); i++) {
        if (st.tasks[i].id == id) {
            return &st.tasks[i];
        }
    }
    return NULL;
}

Task makeTask(const string &id, int prio, int minutes, int deadline,
              const string &tag) {
    Task task;
    task.id = id;
    task.prio = prio;
    task.minutes = minutes;
    task.deadline = deadline;
    task.tag = tag;
    task.spent = 0;
    task.rem = minutes;
    task.state = "ACTIVE";
    return task;
}

Snapshot snapshot(const State &st) {
    Snapshot saved;
    saved.capacity = st.capacity;
    saved.day = st.day;
    saved.score = st.score;
    saved.used = st.used;
    saved.tasks = st.tasks;
    return saved;
}

void restore(State &st, const Snapshot &saved) {
    st.capacity = saved.capacity;
    st.day = saved.day;
    st.score = saved.score;
    st.used = saved.used;
    st.tasks = saved.tasks;
}

vector<Task *> activeTasks(State &st) {
    vector<Task *> out;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        if (st.tasks[i].state == "ACTIVE") {
            out.push_back(&st.tasks[i]);
        }
    }
    return out;
}

int countState(const State &st, const string &wanted) {
    int total = 0;
    for (size_t i = 0; i < st.tasks.size(); i++) {
        if (st.tasks[i].state == wanted) {
            total++;
        }
    }
    return total;
}
