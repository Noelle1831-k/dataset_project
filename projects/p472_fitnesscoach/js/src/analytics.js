"use strict";

const { findUser } = require("./store");

function aggregate(user) {
    const buckets = new Map();
    for (let i = 0; i < user.sessions.length; i += 1) {
        const session = user.sessions[i];
        const row = buckets.get(session.muscle);
        if (row === undefined) {
            buckets.set(session.muscle, { minutes: session.minutes, calories: session.calories });
        } else {
            row.minutes += session.minutes;
            row.calories += session.calories;
        }
    }
    return buckets;
}

function breakdown(buckets) {
    const rows = [];
    for (const entry of buckets.entries()) {
        rows.push({ muscle: entry[0], minutes: entry[1].minutes, calories: entry[1].calories });
    }
    rows.sort((left, right) => {
        if (left.calories !== right.calories) {
            return right.calories - left.calories;
        }
        if (left.muscle < right.muscle) {
            return -1;
        }
        return left.muscle > right.muscle ? 1 : 0;
    });
    return rows;
}

function topMuscle(buckets) {
    let best = "-";
    let bestCal = -1;
    for (const entry of buckets.entries()) {
        const muscle = entry[0];
        const calories = entry[1].calories;
        if (calories > bestCal) {
            best = muscle;
            bestCal = calories;
        } else if (calories === bestCal && muscle < best) {
            best = muscle;
        }
    }
    return best;
}

function cmdStat(state, args) {
    if (args.length !== 2) {
        return ["ERR ARG"];
    }
    const user = findUser(state, args[1]);
    if (user === undefined) {
        return ["ERR NOUSER"];
    }
    const buckets = aggregate(user);
    const sessions = user.sessions.length;
    let average = 0;
    if (sessions > 0) {
        average = Math.floor(user.totalCal / sessions);
    }
    const lines = ["STAT " + user.uid + " " + sessions + " " + user.totalMin + " " +
        user.totalCal + " " + average + " " + topMuscle(buckets) + " " + buckets.size];
    const rows = breakdown(buckets);
    for (let i = 0; i < rows.length; i += 1) {
        lines.push("MUSCLE " + rows[i].muscle + " " + rows[i].minutes + " " + rows[i].calories);
    }
    return lines;
}

module.exports = { aggregate, breakdown, topMuscle, cmdStat };
