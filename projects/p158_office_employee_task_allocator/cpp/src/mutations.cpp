#include "app.hpp"

std::string addEmp(Store &st, const std::vector<std::string> &toks, History &hist) {
    if (toks.size() != 4) {
        return "ERR PARSE";
    }
    long long idValue = 0;
    long long capValue = 0;
    bool idOk = parseInteger(toks[0], idValue);
    bool capOk = parseInteger(toks[3], capValue);
    bool nameOk = isWord(toks[1], 24);
    std::vector<std::string> skills;
    bool skillOk = parseSkills(toks[2], skills);
    if (!idOk || !capOk || !nameOk || !skillOk) {
        return "ERR PARSE";
    }
    if (!inRange(idValue, 1, 1000000) || !inRange(capValue, 1, 10000)) {
        return "ERR RANGE";
    }
    int eid = (int)idValue;
    int cap = (int)capValue;
    if (findEmp(st, eid) != NULL) {
        return "ERR DUP_EMP";
    }
    if ((int)st.emps.size() >= MAX_EMPS) {
        return "ERR FULL";
    }
    Employee emp;
    emp.id = eid;
    emp.name = toks[1];
    emp.skills = skills;
    emp.cap = cap;
    insertEmp(st, emp);
    Delta delta;
    delta.kind = "EMP";
    delta.id = eid;
    delta.prevEmp = -1;
    delta.prevPct = 0;
    record(hist, delta);
    return "OK EMP " + std::to_string(eid) + " " + toks[1] + " cap=" +
        std::to_string(cap) + " skills=" + std::to_string((int)skills.size());
}

std::string addTask(Store &st, const std::vector<std::string> &toks, History &hist) {
    if (toks.size() != 6) {
        return "ERR PARSE";
    }
    long long idValue = 0;
    long long hoursValue = 0;
    long long prioValue = 0;
    long long deadlineValue = 0;
    bool idOk = parseInteger(toks[0], idValue);
    bool hoursOk = parseInteger(toks[3], hoursValue);
    bool prioOk = parseInteger(toks[4], prioValue);
    bool deadlineOk = parseInteger(toks[5], deadlineValue);
    bool titleOk = isWord(toks[1], 32);
    bool skillOk = isWord(toks[2], 16);
    if (!idOk || !hoursOk || !prioOk || !deadlineOk) {
        return "ERR PARSE";
    }
    if (!titleOk || !skillOk) {
        return "ERR PARSE";
    }
    if (!inRange(idValue, 1, 1000000) || !inRange(hoursValue, 1, 1000)) {
        return "ERR RANGE";
    }
    if (!inRange(prioValue, 1, 5) || !inRange(deadlineValue, 0, 100000)) {
        return "ERR RANGE";
    }
    int tid = (int)idValue;
    if (findTask(st, tid) != NULL) {
        return "ERR DUP_TASK";
    }
    if ((int)st.tasks.size() >= MAX_TASKS) {
        return "ERR FULL";
    }
    Task task;
    task.id = tid;
    task.title = toks[1];
    task.skill = toks[2];
    task.hours = (int)hoursValue;
    task.priority = (int)prioValue;
    task.deadline = (int)deadlineValue;
    task.emp = -1;
    task.pct = 0;
    insertTask(st, task);
    Delta delta;
    delta.kind = "TASK";
    delta.id = tid;
    delta.prevEmp = -1;
    delta.prevPct = 0;
    record(hist, delta);
    return "OK TASK " + std::to_string(tid) + " title=" + toks[1] + " skill=" + toks[2] +
        " h=" + std::to_string(task.hours) + " p=" + std::to_string(task.priority) +
        " d=" + std::to_string(task.deadline);
}

std::string assignTask(Store &st, const std::vector<std::string> &toks, History &hist) {
    if (toks.size() != 2) {
        return "ERR PARSE";
    }
    long long tidValue = 0;
    long long eidValue = 0;
    if (!parseInteger(toks[0], tidValue) || !parseInteger(toks[1], eidValue)) {
        return "ERR PARSE";
    }
    int tid = (int)tidValue;
    int eid = (int)eidValue;
    Task *task = findTask(st, tid);
    if (task == NULL) {
        return "ERR NO_TASK";
    }
    Employee *emp = findEmp(st, eid);
    if (emp == NULL) {
        return "ERR NO_EMP";
    }
    if (task->pct >= 100) {
        return "ERR DONE";
    }
    if (task->emp == eid) {
        return "ERR ALREADY";
    }
    if (!empHasSkill(*emp, task->skill)) {
        return "ERR SKILL";
    }
    int loadNow = empLoad(st, eid);
    if (loadNow + task->hours > emp->cap) {
        return "ERR CAPACITY";
    }
    int prevEmp = task->emp;
    task->emp = eid;
    Delta delta;
    delta.kind = "ASSIGN";
    delta.id = tid;
    delta.prevEmp = prevEmp;
    delta.prevPct = 0;
    record(hist, delta);
    int after = empLoad(st, eid);
    return "OK ASSIGN T" + std::to_string(tid) + " -> E" + std::to_string(eid) +
        " util=" + std::to_string(utilBp(after, emp->cap));
}

std::string moveTask(Store &st, const std::vector<std::string> &toks, History &hist) {
    if (toks.size() != 1) {
        return "ERR PARSE";
    }
    long long tidValue = 0;
    if (!parseInteger(toks[0], tidValue)) {
        return "ERR PARSE";
    }
    int tid = (int)tidValue;
    Task *task = findTask(st, tid);
    if (task == NULL) {
        return "ERR NO_TASK";
    }
    if (task->emp < 0) {
        return "ERR NOT_ASSIGNED";
    }
    int prevEmp = task->emp;
    task->emp = -1;
    Delta delta;
    delta.kind = "MOVE";
    delta.id = tid;
    delta.prevEmp = prevEmp;
    delta.prevPct = 0;
    record(hist, delta);
    return "OK MOVE T" + std::to_string(tid) + " free";
}

std::string progressTask(Store &st, const std::vector<std::string> &toks, History &hist) {
    if (toks.size() != 2) {
        return "ERR PARSE";
    }
    long long tidValue = 0;
    long long pctValue = 0;
    if (!parseInteger(toks[0], tidValue) || !parseInteger(toks[1], pctValue)) {
        return "ERR PARSE";
    }
    int tid = (int)tidValue;
    Task *task = findTask(st, tid);
    if (task == NULL) {
        return "ERR NO_TASK";
    }
    if (!inRange(pctValue, 0, 100)) {
        return "ERR RANGE";
    }
    if (task->emp < 0) {
        return "ERR NOT_ASSIGNED";
    }
    int pct = (int)pctValue;
    if (pct <= task->pct) {
        return "ERR STATE";
    }
    int prevPct = task->pct;
    task->pct = pct;
    Delta delta;
    delta.kind = "PROG";
    delta.id = tid;
    delta.prevEmp = task->emp;
    delta.prevPct = prevPct;
    record(hist, delta);
    return "OK PROG T" + std::to_string(tid) + " pct=" + std::to_string(pct) +
        " state=" + taskState(*task);
}
