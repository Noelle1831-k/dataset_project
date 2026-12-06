"use strict";

const data = require("./store");

const GOAL_ORDER = ["DIA", "H", "SYS", "W"];

function latestMap(st, mid) {
    const result = Object.create(null);
    for (const rec of st.vitals) {
        if (rec.mid === mid) {
            result[rec.kind] = rec.value;
        }
    }
    return result;
}

function goalsFor(st, mid) {
    const result = [];
    for (const kind of GOAL_ORDER) {
        const goal = data.findGoal(st, mid, kind);
        if (goal !== null) {
            result.push(goal);
        }
    }
    return result;
}

function eventStats(events) {
    let done = 0;
    let nextEvent = null;
    for (const ev of events) {
        if (ev.done) {
            done += 1;
        } else if (nextEvent === null) {
            nextEvent = ev;
        }
    }
    return { total: events.length, done, open: events.length - done, next: nextEvent };
}

function bpCategory(sysValue, diaValue) {
    if (sysValue === null || sysValue === undefined ||
        diaValue === null || diaValue === undefined) {
        return "NA";
    }
    if (sysValue < 120 && diaValue < 80) {
        return "NORMAL";
    }
    if (sysValue < 130 && diaValue < 80) {
        return "ELEVATED";
    }
    return "HYPERTENSION";
}

function goalState(kind, latest, target) {
    if (latest === null || latest === undefined) {
        return "NODATA";
    }
    if (kind === "H") {
        return latest >= target ? "MET" : "PENDING";
    }
    return latest <= target ? "MET" : "PENDING";
}

function metricCandidates(st, kind) {
    const result = [];
    for (const member of data.membersSorted(st)) {
        const latest = data.latestVital(st, member.id, kind);
        if (latest !== null) {
            result.push([member.id, latest]);
        }
    }
    return result;
}

function goalCounts(st) {
    const counts = { total: 0, met: 0, pending: 0, nodata: 0 };
    for (const goal of Object.values(st.goals)) {
        const latest = data.latestVital(st, goal.mid, goal.kind);
        const state = goalState(goal.kind, latest, goal.target);
        counts.total += 1;
        if (state === "MET") {
            counts.met += 1;
        } else if (state === "PENDING") {
            counts.pending += 1;
        } else {
            counts.nodata += 1;
        }
    }
    return counts;
}

function bpCounts(st) {
    const counts = { NORMAL: 0, ELEVATED: 0, HYPERTENSION: 0, NA: 0 };
    for (const member of data.membersSorted(st)) {
        const latest = latestMap(st, member.id);
        const category = bpCategory(latest.SYS, latest.DIA);
        counts[category] += 1;
    }
    return counts;
}

function eventTotals(st) {
    return eventStats(data.allEventsSorted(st));
}

module.exports = {
    latestMap,
    goalsFor,
    eventStats,
    bpCategory,
    goalState,
    metricCandidates,
    goalCounts,
    bpCounts,
    eventTotals,
};
