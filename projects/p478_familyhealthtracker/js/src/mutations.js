"use strict";

const parser = require("./parser");
const data = require("./store");
const history = require("./history");

const KIND_RANGES = {
    W: [200, 3000],
    H: [50, 250],
    SYS: [60, 260],
    DIA: [30, 160],
};
const EVENT_TYPES = new Set(["M", "R", "X"]);

function kindValid(kind) {
    return Object.prototype.hasOwnProperty.call(KIND_RANGES, kind);
}

function valueInRange(kind, value) {
    const range = KIND_RANGES[kind];
    return value >= range[0] && value <= range[1];
}

function memberAdd(st, args) {
    if (args.length !== 5) {
        return "ERR E_ARGS";
    }
    const mid = args[2];
    const name = args[3];
    const ageText = args[4];
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    if (!parser.isPersonName(name)) {
        return "ERR E_NAME";
    }
    const age = parser.parseInteger(ageText);
    if (age === null) {
        return "ERR E_ARGS";
    }
    if (age < 0 || age > 120) {
        return "ERR E_AGE";
    }
    if (data.findMember(st, mid) !== null) {
        return "ERR E_DUP";
    }
    if (data.memberCount(st) >= data.MEMBER_LIMIT) {
        return "ERR E_FULL";
    }
    st.members[mid] = { id: mid, name, age };
    history.pushHistory(st, { type: "M_ADD", mid });
    return "OK MEMBER " + mid;
}

function memberSet(st, args) {
    if (args.length !== 5) {
        return "ERR E_ARGS";
    }
    const mid = args[2];
    const name = args[3];
    const ageText = args[4];
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    if (!parser.isPersonName(name)) {
        return "ERR E_NAME";
    }
    const age = parser.parseInteger(ageText);
    if (age === null) {
        return "ERR E_ARGS";
    }
    if (age < 0 || age > 120) {
        return "ERR E_AGE";
    }
    const current = data.findMember(st, mid);
    if (current === null) {
        return "ERR E_NOENT";
    }
    history.pushHistory(st, { type: "M_SET", mid,
        oldName: current.name, oldAge: current.age });
    current.name = name;
    current.age = age;
    return "OK MEMBER " + mid;
}

function memberDel(st, args) {
    if (args.length !== 3) {
        return "ERR E_ARGS";
    }
    const mid = args[2];
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    const current = data.findMember(st, mid);
    if (current === null) {
        return "ERR E_NOENT";
    }
    if (data.memberHasData(st, mid)) {
        return "ERR E_NOTEMPTY";
    }
    history.pushHistory(st, { type: "M_DEL", mid,
        name: current.name, age: current.age });
    delete st.members[mid];
    return "OK MEMBER " + mid;
}

function vitalAdd(st, args) {
    if (args.length !== 4) {
        return "ERR E_ARGS";
    }
    const mid = args[1];
    const kind = args[2];
    const valueText = args[3];
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    if (data.findMember(st, mid) === null) {
        return "ERR E_NOENT";
    }
    if (!kindValid(kind)) {
        return "ERR E_KIND";
    }
    const value = parser.parseInteger(valueText);
    if (value === null) {
        return "ERR E_ARGS";
    }
    if (!valueInRange(kind, value)) {
        return "ERR E_VALUE";
    }
    if (data.vitalCount(st) >= data.VITAL_LIMIT) {
        return "ERR E_FULL";
    }
    const seq = data.nextSequence(st);
    st.vitals.push({ mid, kind, value, seq });
    history.pushHistory(st, { type: "V_ADD", seq });
    return "OK VITAL " + mid + " " + kind + " " + String(value);
}

function goalSet(st, args) {
    if (args.length !== 5) {
        return "ERR E_ARGS";
    }
    const mid = args[1];
    const kind = args[2];
    const targetText = args[3];
    const dayText = args[4];
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    if (data.findMember(st, mid) === null) {
        return "ERR E_NOENT";
    }
    if (!kindValid(kind)) {
        return "ERR E_KIND";
    }
    const target = parser.parseInteger(targetText);
    const deadline = parser.parseInteger(dayText);
    if (target === null || deadline === null) {
        return "ERR E_ARGS";
    }
    if (!valueInRange(kind, target)) {
        return "ERR E_VALUE";
    }
    if (deadline < 0 || deadline > 1000) {
        return "ERR E_DAY";
    }
    const old = data.findGoal(st, mid, kind);
    if (old === null && data.goalCount(st) >= data.GOAL_LIMIT) {
        return "ERR E_FULL";
    }
    const entry = { type: "G_SET", mid, kind, hadOld: old !== null,
        oldTarget: old === null ? 0 : old.target,
        oldDeadline: old === null ? 0 : old.deadline };
    history.pushHistory(st, entry);
    st.goals[data.goalKey(mid, kind)] = { mid, kind, target, deadline };
    return "OK GOAL " + mid + " " + kind;
}

function eventAdd(st, args) {
    if (args.length !== 6) {
        return "ERR E_ARGS";
    }
    const eid = args[1];
    const mid = args[2];
    const dayText = args[3];
    const etype = args[4];
    const durationText = args[5];
    if (!parser.isEventId(eid)) {
        return "ERR E_ID";
    }
    if (!parser.isMemberId(mid)) {
        return "ERR E_ID";
    }
    const day = parser.parseInteger(dayText);
    const duration = parser.parseInteger(durationText);
    if (day === null || duration === null) {
        return "ERR E_ARGS";
    }
    if (data.findMember(st, mid) === null) {
        return "ERR E_NOENT";
    }
    if (day < 0 || day > 1000) {
        return "ERR E_DAY";
    }
    if (!EVENT_TYPES.has(etype)) {
        return "ERR E_TYPE";
    }
    if (duration < 5 || duration > 240) {
        return "ERR E_VALUE";
    }
    if (data.findEvent(st, eid) !== null) {
        return "ERR E_DUP";
    }
    if (data.eventCount(st) >= data.EVENT_LIMIT) {
        return "ERR E_FULL";
    }
    st.events[eid] = { eid, mid, day, type: etype, duration,
        done: false, doneDay: -1 };
    history.pushHistory(st, { type: "E_ADD", eid });
    return "OK EVENT " + eid;
}

function eventComplete(st, args) {
    if (args.length !== 3) {
        return "ERR E_ARGS";
    }
    const eid = args[1];
    const dayText = args[2];
    if (!parser.isEventId(eid)) {
        return "ERR E_ID";
    }
    const day = parser.parseInteger(dayText);
    if (day === null) {
        return "ERR E_ARGS";
    }
    const current = data.findEvent(st, eid);
    if (current === null) {
        return "ERR E_NOENT";
    }
    if (current.done) {
        return "ERR E_DONE";
    }
    if (day < 0 || day > 1000 || day < current.day) {
        return "ERR E_DAY";
    }
    history.pushHistory(st, { type: "E_DONE", eid });
    current.done = true;
    current.doneDay = day;
    return "OK DONE " + eid + " " + String(day);
}

module.exports = {
    kindValid,
    valueInRange,
    memberAdd,
    memberSet,
    memberDel,
    vitalAdd,
    goalSet,
    eventAdd,
    eventComplete,
};
