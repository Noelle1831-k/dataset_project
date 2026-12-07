"use strict";

// Aggregate statistics over the live task set.

function computeStats(store) {
    const tasks = [];
    for (const id of store.sortedIds()) {
        tasks.push(store.get(id));
    }
    const count = tasks.length;
    if (count === 0) {
        return { count: 0, total: 0, mean: 0, median: 0, durMax: 0, durMin: 0, prioMax: 0, deadlineMin: 0, deps: 0 };
    }
    let total = 0;
    let depTotal = 0;
    let durMax = 0;
    let durMin = tasks[0].dur;
    let prioMax = 0;
    let deadlineMin = tasks[0].deadline;
    const durations = [];
    for (const task of tasks) {
        total += task.dur;
        durations.push(task.dur);
        depTotal += task.deps.length;
        if (task.dur > durMax) {
            durMax = task.dur;
        }
        if (task.dur < durMin) {
            durMin = task.dur;
        }
        if (task.prio > prioMax) {
            prioMax = task.prio;
        }
        if (task.deadline < deadlineMin) {
            deadlineMin = task.deadline;
        }
    }
    durations.sort((a, b) => a - b);
    const mean = Math.floor(total / count);
    const mid = Math.floor(count / 2);
    let median = 0;
    if (count % 2 === 1) {
        median = durations[mid];
    } else {
        median = Math.floor((durations[mid - 1] + durations[mid]) / 2);
    }
    return {
        count: count,
        total: total,
        mean: mean,
        median: median,
        durMax: durMax,
        durMin: durMin,
        prioMax: prioMax,
        deadlineMin: deadlineMin,
        deps: depTotal,
    };
}

function renderStats(store) {
    const s = computeStats(store);
    return "STATS count=" + String(s.count) + " total=" + String(s.total) +
        " mean=" + String(s.mean) + " median=" + String(s.median) +
        " dur_max=" + String(s.durMax) + " dur_min=" + String(s.durMin) +
        " prio_max=" + String(s.prioMax) + " deadline_min=" + String(s.deadlineMin) +
        " deps=" + String(s.deps);
}

function handleStats(store, raw) {
    if (raw.length !== 0) {
        return ["ERR SYNTAX"];
    }
    return [renderStats(store)];
}

module.exports = { computeStats: computeStats, renderStats: renderStats, handleStats: handleStats };
