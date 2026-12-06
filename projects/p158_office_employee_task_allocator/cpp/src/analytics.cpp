#include "app.hpp"

std::string formatTask(const Task &task) {
    std::string holder = "-";
    if (task.emp >= 0) {
        holder = std::to_string(task.emp);
    }
    return "TASK " + std::to_string(task.id) + " " + task.title + " " + task.skill +
        " h=" + std::to_string(task.hours) + " p=" + std::to_string(task.priority) +
        " d=" + std::to_string(task.deadline) + " emp=" + holder +
        " pct=" + std::to_string(task.pct) + " state=" + taskState(task);
}

int prioritySum(Store &st) {
    int total = 0;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.emp >= 0 && task.pct < 100) {
            total += task.priority;
        }
    }
    return total;
}

int avgPriorityBp(Store &st) {
    int activeAssigned = 0;
    int total = 0;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.emp >= 0 && task.pct < 100) {
            activeAssigned += 1;
            total += task.priority;
        }
    }
    if (activeAssigned == 0) {
        return 0;
    }
    long long scaled = (long long)total * 100LL;
    return (int)(scaled / (long long)activeAssigned);
}

std::vector<std::string> statsLines(Store &st, int day) {
    std::vector<Employee *> emps = sortedEmps(st);
    int totalLoad = 0;
    int totalCap = 0;
    int atCap = 0;
    for (std::size_t i = 0; i < emps.size(); i += 1) {
        int load = empLoad(st, emps[i]->id);
        totalLoad += load;
        totalCap += emps[i]->cap;
        if (load >= emps[i]->cap) {
            atCap += 1;
        }
    }
    int opened = 0;
    int done = 0;
    int unassigned = 0;
    int overdue = 0;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.pct >= 100) {
            done += 1;
            continue;
        }
        opened += 1;
        if (task.emp < 0) {
            unassigned += 1;
        }
        if (task.deadline < day) {
            overdue += 1;
        }
    }
    std::vector<std::string> lines;
    lines.push_back("STATS day=" + std::to_string(day));
    lines.push_back("EMP=" + std::to_string((int)emps.size()) + " TASK=" +
        std::to_string((int)st.tasks.size()));
    lines.push_back("OPEN=" + std::to_string(opened) + " DONE=" + std::to_string(done) +
        " UNASSIGNED=" + std::to_string(unassigned));
    lines.push_back("OVERDUE=" + std::to_string(overdue) + " AT_CAP=" + std::to_string(atCap));
    lines.push_back("LOAD=" + std::to_string(totalLoad) + " CAP=" + std::to_string(totalCap) +
        " UTIL=" + std::to_string(utilBp(totalLoad, totalCap)));
    lines.push_back("PRIORITY=" + std::to_string(prioritySum(st)) + " AVG_PRIORITY=" +
        std::to_string(avgPriorityBp(st)));
    return lines;
}
