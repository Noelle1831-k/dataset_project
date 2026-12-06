"use strict";

const { MUSCLES } = require("./parser");
const { findUser, hasEquip } = require("./store");

function eligible(state, user) {
    const pool = [];
    for (const key of Object.keys(state.exercises)) {
        const exercise = state.exercises[key];
        if (exercise.intensity > user.level + 1) {
            continue;
        }
        if (!hasEquip(user, exercise.equip)) {
            continue;
        }
        pool.push(exercise);
    }
    return pool;
}

function better(left, right) {
    if (left.intensity !== right.intensity) {
        return left.intensity > right.intensity;
    }
    if (left.cal !== right.cal) {
        return left.cal > right.cal;
    }
    return left.eid < right.eid;
}

function pickBest(pool, muscle, remaining, chosen) {
    let best = null;
    for (let i = 0; i < pool.length; i += 1) {
        const exercise = pool[i];
        if (exercise.muscle !== muscle || exercise.duration > remaining) {
            continue;
        }
        let used = false;
        for (let j = 0; j < chosen.length; j += 1) {
            if (chosen[j].eid === exercise.eid) {
                used = true;
                break;
            }
        }
        if (used) {
            continue;
        }
        if (best === null || better(exercise, best)) {
            best = exercise;
        }
    }
    return best;
}

function buildPlan(state, user, limit) {
    const pool = eligible(state, user);
    const chosen = [];
    let remaining = user.maxDuration;
    let calories = 0;
    while (chosen.length < limit) {
        let added = false;
        for (let i = 0; i < MUSCLES.length; i += 1) {
            if (chosen.length >= limit) {
                break;
            }
            const best = pickBest(pool, MUSCLES[i], remaining, chosen);
            if (best === null) {
                continue;
            }
            chosen.push(best);
            remaining -= best.duration;
            calories += best.duration * best.cal;
            added = true;
        }
        if (!added) {
            break;
        }
    }
    return { chosen: chosen, calories: calories };
}

function parseLimit(text) {
    if (!/^[0-9]+$/.test(text)) {
        return null;
    }
    const value = Number(text);
    if (value < 1 || value > 12) {
        return null;
    }
    return value;
}

function cmdPlan(state, args) {
    if (args.length !== 3) {
        return ["ERR ARG"];
    }
    const user = findUser(state, args[1]);
    if (user === undefined) {
        return ["ERR NOUSER"];
    }
    const limit = parseLimit(args[2]);
    if (limit === null) {
        return ["ERR ARG"];
    }
    const plan = buildPlan(state, user, limit);
    if (plan.chosen.length === 0) {
        return ["ERR EMPTY"];
    }
    let total = 0;
    for (let i = 0; i < plan.chosen.length; i += 1) {
        total += plan.chosen[i].duration;
    }
    const lines = ["PLAN " + user.uid + " " + plan.chosen.length + " " + total + " " + plan.calories];
    for (let i = 0; i < plan.chosen.length; i += 1) {
        const item = plan.chosen[i];
        lines.push("ITEM " + (i + 1) + " " + item.eid + " " + item.muscle + " " +
            item.duration + " " + (item.duration * item.cal));
    }
    return lines;
}

module.exports = { eligible, better, pickBest, buildPlan, parseLimit, cmdPlan };
