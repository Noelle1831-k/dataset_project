"use strict";

const { MUSCLES, EQUIPS, parseInteger, muscleRank } = require("./parser");

function matches(exercise, muscle, equip, floor) {
    if (muscle !== "*" && exercise.muscle !== muscle) {
        return false;
    }
    if (equip !== "*" && exercise.equip !== equip) {
        return false;
    }
    return exercise.intensity >= floor;
}

function compare(left, right) {
    if (left.intensity !== right.intensity) {
        return right.intensity - left.intensity;
    }
    if (left.cal !== right.cal) {
        return right.cal - left.cal;
    }
    if (left.eid < right.eid) {
        return -1;
    }
    if (left.eid > right.eid) {
        return 1;
    }
    return 0;
}

function scan(state, muscle, equip, floor) {
    const rows = [];
    for (const key of Object.keys(state.exercises)) {
        const exercise = state.exercises[key];
        if (matches(exercise, muscle, equip, floor)) {
            rows.push(exercise);
        }
    }
    rows.sort(compare);
    return rows;
}

function cmdFind(state, args) {
    if (args.length !== 4) {
        return ["ERR ARG"];
    }
    const muscle = args[1];
    const equip = args[2];
    if (muscle !== "*" && muscleRank(muscle) >= MUSCLES.length) {
        return ["ERR ARG"];
    }
    if (equip !== "*" && EQUIPS.indexOf(equip) < 0) {
        return ["ERR ARG"];
    }
    const floor = parseInteger(args[3], 1, 5);
    if (floor === null) {
        return ["ERR ARG"];
    }
    const rows = scan(state, muscle, equip, floor);
    const lines = ["FIND " + rows.length];
    for (let i = 0; i < rows.length; i += 1) {
        const item = rows[i];
        lines.push("EX " + item.eid + " " + item.name + " " + item.muscle + " " +
            item.equip + " " + item.duration + " " + item.intensity + " " + item.cal);
    }
    return lines;
}

module.exports = { matches, compare, scan, cmdFind };
