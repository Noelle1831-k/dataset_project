"use strict";

// Deterministic multi-key ranking and greedy priority list scheduling.

const parser = require("./parser");

function rankKey(a, b) {
    if (a.prio !== b.prio) {
        return b.prio - a.prio;
    }
    if (a.deadline !== b.deadline) {
        return a.deadline - b.deadline;
    }
    return a.id - b.id;
}

function detectCycle(store) {
    const indegree = new Map();
    const children = new Map();
    const ids = store.sortedIds();
    for (const id of ids) {
        indegree.set(id, 0);
        children.set(id, []);
    }
    for (const id of ids) {
        const task = store.get(id);
        for (const dep of task.deps) {
            indegree.set(id, indegree.get(id) + 1);
            children.get(dep).push(id);
        }
    }
    const queue = [];
    for (const id of ids) {
        if (indegree.get(id) === 0) {
            queue.push(id);
        }
    }
    let head = 0;
    let visited = 0;
    while (head < queue.length) {
        const id = queue[head];
        head += 1;
        visited += 1;
        const kids = children.get(id);
        for (const child of kids) {
            indegree.set(child, indegree.get(child) - 1);
            if (indegree.get(child) === 0) {
                queue.push(child);
            }
        }
    }
    return visited !== store.count();
}

function prefer(task, incumbent) {
    if (task.prio !== incumbent.prio) {
        return task.prio > incumbent.prio;
    }
    if (task.deadline !== incumbent.deadline) {
        return task.deadline < incumbent.deadline;
    }
    return task.id < incumbent.id;
}

function schedule(store, now) {
    if (detectCycle(store)) {
        return null;
    }
    const finished = new Map();
    const order = [];
    const total = store.count();
    while (order.length < total) {
        let best = null;
        for (const id of store.sortedIds()) {
            if (finished.has(id)) {
                continue;
            }
            const task = store.get(id);
            let ready = true;
            for (const dep of task.deps) {
                if (!finished.has(dep)) {
                    ready = false;
                    break;
                }
            }
            if (!ready) {
                continue;
            }
            if (best === null || prefer(task, best)) {
                best = task;
            }
        }
        if (best === null) {
            return null;
        }
        let start = now;
        for (const dep of best.deps) {
            const end = finished.get(dep);
            if (end > start) {
                start = end;
            }
        }
        const finish = start + best.dur;
        finished.set(best.id, finish);
        order.push({ id: best.id, start: start, end: finish });
    }
    let makespan = 0;
    let late = 0;
    for (const entry of order) {
        const span = entry.end - now;
        if (span > makespan) {
            makespan = span;
        }
        const task = store.get(entry.id);
        if (entry.end > task.deadline) {
            late += 1;
        }
    }
    return { order: order, makespan: makespan, late: late };
}

function handleRank(store, raw) {
    if (raw.length !== 1) {
        return ["ERR SYNTAX"];
    }
    const k = parser.parseUint(raw[0]);
    if (!parser.inRange(k, 1, parser.MAX_ID)) {
        return ["ERR ARG"];
    }
    const tasks = [];
    for (const id of store.sortedIds()) {
        tasks.push(store.get(id));
    }
    tasks.sort(rankKey);
    const limit = k < tasks.length ? k : tasks.length;
    const rows = [];
    for (let pos = 1; pos <= limit; pos += 1) {
        const task = tasks[pos - 1];
        rows.push("RANK " + String(pos) + " " + String(task.id) + " " + String(task.prio) +
            " " + String(task.dur) + " " + String(task.deadline));
    }
    rows.push("RANK count=" + String(limit));
    return rows;
}

function handlePlan(store, raw) {
    if (raw.length !== 1) {
        return ["ERR SYNTAX"];
    }
    const now = parser.parseUint(raw[0]);
    if (!parser.inRange(now, 0, 100000000)) {
        return ["ERR ARG"];
    }
    const result = schedule(store, now);
    if (result === null) {
        return ["ERR CYCLE"];
    }
    const rows = [];
    for (const entry of result.order) {
        rows.push("SCHED " + String(entry.id) + " " + String(entry.start) + " " + String(entry.end));
    }
    rows.push("PLAN count=" + String(result.order.length) + " makespan=" +
        String(result.makespan) + " late=" + String(result.late));
    return rows;
}

module.exports = {
    rankKey: rankKey,
    detectCycle: detectCycle,
    schedule: schedule,
    handleRank: handleRank,
    handlePlan: handlePlan,
};
