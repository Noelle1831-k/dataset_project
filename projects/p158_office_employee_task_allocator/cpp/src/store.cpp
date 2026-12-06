#include "app.hpp"

Employee *findEmp(Store &st, int eid) {
    std::map<int, Employee>::iterator it = st.emps.find(eid);
    if (it == st.emps.end()) {
        return NULL;
    }
    return &it->second;
}

Task *findTask(Store &st, int tid) {
    std::map<int, Task>::iterator it = st.tasks.find(tid);
    if (it == st.tasks.end()) {
        return NULL;
    }
    return &it->second;
}

void insertEmp(Store &st, const Employee &emp) {
    st.emps[emp.id] = emp;
}

void insertTask(Store &st, const Task &task) {
    st.tasks[task.id] = task;
}

bool deleteEmp(Store &st, int eid) {
    if (st.emps.find(eid) == st.emps.end()) {
        return false;
    }
    st.emps.erase(eid);
    return true;
}

bool deleteTask(Store &st, int tid) {
    if (st.tasks.find(tid) == st.tasks.end()) {
        return false;
    }
    st.tasks.erase(tid);
    return true;
}

std::string taskState(const Task &task) {
    if (task.pct >= 100) {
        return "DONE";
    }
    return "OPEN";
}

bool isActive(const Task &task) {
    return task.pct < 100;
}

int empLoad(Store &st, int eid) {
    int total = 0;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.emp == eid && task.pct < 100) {
            total += task.hours;
        }
    }
    return total;
}

int empActiveCount(Store &st, int eid) {
    int count = 0;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.emp == eid && task.pct < 100) {
            count += 1;
        }
    }
    return count;
}

std::vector<Task *> empTasks(Store &st, int eid) {
    std::vector<Task *> picked;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        if (it->second.emp == eid) {
            picked.push_back(&it->second);
        }
    }
    return picked;
}

bool empHasSkill(const Employee &emp, const std::string &skill) {
    for (std::size_t i = 0; i < emp.skills.size(); i += 1) {
        if (emp.skills[i] == skill) {
            return true;
        }
    }
    return false;
}

int utilBp(int load, int capacity) {
    if (capacity <= 0 || load <= 0) {
        return 0;
    }
    long long scaled = (long long)load * 10000LL;
    return (int)(scaled / (long long)capacity);
}

std::vector<Employee *> sortedEmps(Store &st) {
    std::vector<Employee *> rows;
    for (std::map<int, Employee>::iterator it = st.emps.begin(); it != st.emps.end(); ++it) {
        rows.push_back(&it->second);
    }
    std::sort(rows.begin(), rows.end(), [](Employee *left, Employee *right) {
        return left->id < right->id;
    });
    return rows;
}

std::vector<Task *> sortedTasks(Store &st) {
    std::vector<Task *> rows;
    for (std::map<int, Task>::iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        rows.push_back(&it->second);
    }
    std::sort(rows.begin(), rows.end(), [](Task *left, Task *right) {
        return left->id < right->id;
    });
    return rows;
}
