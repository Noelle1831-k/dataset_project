"use strict";

// Filtering, listing and canonical TASK line rendering.

const parser = require("./parser");

function renderTask(task) {
    return "TASK " + String(task.id) + " " + String(task.dur) + " " + String(task.prio) +
        " " + String(task.deadline) + " " + parser.formatDeps(task.deps);
}

function allTasks(store) {
    const rows = [];
    const ids = store.sortedIds();
    for (let i = 0; i < ids.length; i += 1) {
        rows.push(renderTask(store.get(ids[i])));
    }
    return rows;
}

function matchingTasks(store, prioMin, dlMax) {
    const rows = [];
    const ids = store.sortedIds();
    for (let i = 0; i < ids.length; i += 1) {
        const task = store.get(ids[i]);
        if (task.prio < prioMin) {
            continue;
        }
        if (task.deadline > dlMax) {
            continue;
        }
        rows.push(renderTask(task));
    }
    return rows;
}

function handleList(store, raw) {
    if (raw.length !== 0) {
        return ["ERR SYNTAX"];
    }
    const rows = allTasks(store);
    rows.push("LIST count=" + String(rows.length));
    return rows;
}

function handleQuery(store, raw) {
    if (raw.length !== 2) {
        return ["ERR SYNTAX"];
    }
    const prioMin = parser.parseUint(raw[0]);
    const dlMax = parser.parseUint(raw[1]);
    if (!parser.inRange(prioMin, 0, 100)) {
        return ["ERR ARG"];
    }
    if (!parser.inRange(dlMax, 0, parser.MAX_DEADLINE)) {
        return ["ERR ARG"];
    }
    const rows = matchingTasks(store, prioMin, dlMax);
    rows.push("QUERY count=" + String(rows.length));
    return rows;
}

module.exports = {
    renderTask: renderTask,
    allTasks: allTasks,
    matchingTasks: matchingTasks,
    handleList: handleList,
    handleQuery: handleQuery,
};
