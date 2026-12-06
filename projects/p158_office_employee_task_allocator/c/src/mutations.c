#include "app.h"

void add_emp(Store *st, char **args, int argc, History *hist) {
    long long id_value = 0;
    long long cap_value = 0;
    int id_ok = 0;
    int cap_ok = 0;
    int name_ok = 0;
    int skill_ok = 0;
    int skill_count = 0;
    int k = 0;
    char skills[MAX_SKILLS][MAX_SKILL_LEN + 1];
    Employee emp;

    if (argc != 4) {
        printf("ERR PARSE\n");
        return;
    }
    id_ok = parse_int(args[0], &id_value);
    cap_ok = parse_int(args[3], &cap_value);
    name_ok = is_word(args[1], MAX_NAME_LEN);
    skill_ok = parse_skills(args[2], skills, &skill_count);
    if (!id_ok || !cap_ok || !name_ok || !skill_ok) {
        printf("ERR PARSE\n");
        return;
    }
    if (!in_range(id_value, 1, 1000000) || !in_range(cap_value, 1, 10000)) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_emp(st, (int)id_value) != NULL) {
        printf("ERR DUP_EMP\n");
        return;
    }
    if (st->emp_count >= MAX_EMPS) {
        printf("ERR FULL\n");
        return;
    }
    emp.id = (int)id_value;
    copy_text(emp.name, sizeof(emp.name), args[1]);
    emp.cap = (int)cap_value;
    emp.skill_count = skill_count;
    for (k = 0; k < skill_count; k += 1) {
        copy_text(emp.skills[k], MAX_SKILL_LEN + 1, skills[k]);
    }
    insert_emp(st, &emp);
    printf("OK EMP %d %s cap=%d skills=%d\n", emp.id, emp.name, emp.cap, emp.skill_count);
    history_record(hist, "EMP", emp.id, -1, 0);
}

void add_task(Store *st, char **args, int argc, History *hist) {
    long long id_value = 0;
    long long hours_value = 0;
    long long prio_value = 0;
    long long deadline_value = 0;
    int id_ok = 0;
    int hours_ok = 0;
    int prio_ok = 0;
    int deadline_ok = 0;
    int title_ok = 0;
    int skill_ok = 0;
    Task task;

    if (argc != 6) {
        printf("ERR PARSE\n");
        return;
    }
    id_ok = parse_int(args[0], &id_value);
    hours_ok = parse_int(args[3], &hours_value);
    prio_ok = parse_int(args[4], &prio_value);
    deadline_ok = parse_int(args[5], &deadline_value);
    title_ok = is_word(args[1], MAX_TITLE_LEN);
    skill_ok = is_word(args[2], MAX_SKILL_LEN);
    if (!id_ok || !hours_ok || !prio_ok || !deadline_ok || !title_ok || !skill_ok) {
        printf("ERR PARSE\n");
        return;
    }
    if (!in_range(id_value, 1, 1000000) || !in_range(hours_value, 1, 1000)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!in_range(prio_value, 1, 5) || !in_range(deadline_value, 0, 100000)) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_task(st, (int)id_value) != NULL) {
        printf("ERR DUP_TASK\n");
        return;
    }
    if (st->task_count >= MAX_TASKS) {
        printf("ERR FULL\n");
        return;
    }
    task.id = (int)id_value;
    copy_text(task.title, sizeof(task.title), args[1]);
    copy_text(task.skill, sizeof(task.skill), args[2]);
    task.hours = (int)hours_value;
    task.priority = (int)prio_value;
    task.deadline = (int)deadline_value;
    task.emp = -1;
    task.pct = 0;
    insert_task(st, &task);
    printf("OK TASK %d title=%s skill=%s h=%d p=%d d=%d\n", task.id, task.title,
           task.skill, task.hours, task.priority, task.deadline);
    history_record(hist, "TASK", task.id, -1, 0);
}

void assign_task(Store *st, char **args, int argc, History *hist) {
    long long tid_value = 0;
    long long eid_value = 0;
    int tid = 0;
    int eid = 0;
    int load_now = 0;
    int after = 0;
    int prev_emp = 0;
    Task *task = NULL;
    Employee *emp = NULL;

    if (argc != 2) {
        printf("ERR PARSE\n");
        return;
    }
    if (!parse_int(args[0], &tid_value) || !parse_int(args[1], &eid_value)) {
        printf("ERR PARSE\n");
        return;
    }
    tid = (int)tid_value;
    eid = (int)eid_value;
    task = find_task(st, tid);
    if (task == NULL) {
        printf("ERR NO_TASK\n");
        return;
    }
    emp = find_emp(st, eid);
    if (emp == NULL) {
        printf("ERR NO_EMP\n");
        return;
    }
    if (task->pct >= 100) {
        printf("ERR DONE\n");
        return;
    }
    if (task->emp == eid) {
        printf("ERR ALREADY\n");
        return;
    }
    if (!emp_has_skill(emp, task->skill)) {
        printf("ERR SKILL\n");
        return;
    }
    load_now = emp_load(st, eid);
    if (load_now + task->hours > emp->cap) {
        printf("ERR CAPACITY\n");
        return;
    }
    prev_emp = task->emp;
    task->emp = eid;
    history_record(hist, "ASSIGN", tid, prev_emp, 0);
    after = emp_load(st, eid);
    printf("OK ASSIGN T%d -> E%d util=%d\n", tid, eid, util_bp(after, emp->cap));
}

void move_task(Store *st, char **args, int argc, History *hist) {
    long long tid_value = 0;
    int tid = 0;
    int prev_emp = 0;
    Task *task = NULL;

    if (argc != 1) {
        printf("ERR PARSE\n");
        return;
    }
    if (!parse_int(args[0], &tid_value)) {
        printf("ERR PARSE\n");
        return;
    }
    tid = (int)tid_value;
    task = find_task(st, tid);
    if (task == NULL) {
        printf("ERR NO_TASK\n");
        return;
    }
    if (task->emp < 0) {
        printf("ERR NOT_ASSIGNED\n");
        return;
    }
    prev_emp = task->emp;
    task->emp = -1;
    history_record(hist, "MOVE", tid, prev_emp, 0);
    printf("OK MOVE T%d free\n", tid);
}

void progress_task(Store *st, char **args, int argc, History *hist) {
    long long tid_value = 0;
    long long pct_value = 0;
    int tid = 0;
    int pct = 0;
    int prev_pct = 0;
    Task *task = NULL;

    if (argc != 2) {
        printf("ERR PARSE\n");
        return;
    }
    if (!parse_int(args[0], &tid_value) || !parse_int(args[1], &pct_value)) {
        printf("ERR PARSE\n");
        return;
    }
    tid = (int)tid_value;
    task = find_task(st, tid);
    if (task == NULL) {
        printf("ERR NO_TASK\n");
        return;
    }
    if (!in_range(pct_value, 0, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    if (task->emp < 0) {
        printf("ERR NOT_ASSIGNED\n");
        return;
    }
    pct = (int)pct_value;
    if (pct <= task->pct) {
        printf("ERR STATE\n");
        return;
    }
    prev_pct = task->pct;
    task->pct = pct;
    history_record(hist, "PROG", tid, task->emp, prev_pct);
    printf("OK PROG T%d pct=%d state=%s\n", tid, pct, task_state(task));
}
