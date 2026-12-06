"use strict";

const data = require("./store");
const query = require("./query");

function optional(value) {
    return value === null || value === undefined ? "NA" : String(value);
}

function bmiValue(weightTenths, heightCm) {
    if (weightTenths === null || weightTenths === undefined ||
        heightCm === null || heightCm === undefined) {
        return null;
    }
    return Math.floor((weightTenths * 100000) / (heightCm * heightCm));
}

function reportMember(st, mid) {
    const member = data.findMember(st, mid);
    if (member === null) {
        return ["ERR E_NOENT"];
    }
    const latest = query.latestMap(st, mid);
    const lines = ["MEMBER " + mid + " " + member.name + " " + String(member.age)];
    lines.push("VITALS W " + optional(latest.W) +
        " H " + optional(latest.H) +
        " SYS " + optional(latest.SYS) +
        " DIA " + optional(latest.DIA));
    const bmi = bmiValue(latest.W, latest.H);
    lines.push("BMI " + (bmi === null ? "NA" : String(bmi)));
    lines.push("BP " + query.bpCategory(latest.SYS, latest.DIA));
    const goals = query.goalsFor(st, mid);
    lines.push("GOALS " + String(goals.length));
    for (const goal of goals) {
        const state = query.goalState(goal.kind, latest[goal.kind], goal.target);
        lines.push("GOAL " + goal.kind + " " + String(goal.target) +
            " " + String(goal.deadline) + " " + state);
    }
    const events = data.eventsForMember(st, mid);
    const stats = query.eventStats(events);
    lines.push("EVENTS " + String(stats.total) + " " + String(stats.done) +
        " " + String(stats.open));
    if (stats.next === null) {
        lines.push("NEXT NONE");
    } else {
        lines.push("NEXT " + stats.next.eid + " " + String(stats.next.day) +
            " " + stats.next.type);
    }
    return lines;
}

function reportAll(st) {
    const members = data.membersSorted(st);
    let totalAge = 0;
    for (const member of members) {
        totalAge += member.age;
    }
    const average = members.length === 0 ? 0 : Math.floor(totalAge / members.length);
    const goals = query.goalCounts(st);
    const events = query.eventTotals(st);
    const completion = events.total === 0 ? 0 :
        Math.floor((events.done * 100) / events.total);
    const bp = query.bpCounts(st);
    return [
        "MEMBERS " + String(members.length),
        "AVG_AGE " + String(average),
        "VITALS " + String(data.vitalCount(st)),
        "GOALS " + String(goals.total) + " " + String(goals.met) + " " +
            String(goals.pending) + " " + String(goals.nodata),
        "EVENTS " + String(events.total) + " " + String(events.done) + " " +
            String(events.open),
        "COMPLETION " + String(completion),
        "BP NORMAL " + String(bp.NORMAL),
        "BP ELEVATED " + String(bp.ELEVATED),
        "BP HYPERTENSION " + String(bp.HYPERTENSION),
        "BP NA " + String(bp.NA),
    ];
}

module.exports = { bmiValue, reportMember, reportAll };
