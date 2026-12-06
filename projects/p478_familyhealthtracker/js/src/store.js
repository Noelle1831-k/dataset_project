"use strict";

const MEMBER_LIMIT = 100;
const VITAL_LIMIT = 5000;
const GOAL_LIMIT = 500;
const EVENT_LIMIT = 2000;
const HISTORY_LIMIT = 1000;

function newStore() {
    return {
        members: Object.create(null),
        vitals: [],
        goals: Object.create(null),
        events: Object.create(null),
        history: [],
        seq: 0,
    };
}

function findMember(st, mid) {
    return st.members[mid] || null;
}

function findEvent(st, eid) {
    return st.events[eid] || null;
}

function goalKey(mid, kind) {
    return mid + "|" + kind;
}

function findGoal(st, mid, kind) {
    return st.goals[goalKey(mid, kind)] || null;
}

function latestVital(st, mid, kind) {
    let value = null;
    for (const rec of st.vitals) {
        if (rec.mid === mid && rec.kind === kind) {
            value = rec.value;
        }
    }
    return value;
}

function memberCount(st) {
    return Object.keys(st.members).length;
}

function vitalCount(st) {
    return st.vitals.length;
}

function goalCount(st) {
    return Object.keys(st.goals).length;
}

function eventCount(st) {
    return Object.keys(st.events).length;
}

function memberHasData(st, mid) {
    for (const rec of st.vitals) {
        if (rec.mid === mid) {
            return true;
        }
    }
    for (const goal of Object.values(st.goals)) {
        if (goal.mid === mid) {
            return true;
        }
    }
    for (const ev of Object.values(st.events)) {
        if (ev.mid === mid) {
            return true;
        }
    }
    return false;
}

function nextSequence(st) {
    st.seq += 1;
    return st.seq;
}

function compareText(a, b) {
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

function membersSorted(st) {
    const list = Object.values(st.members);
    list.sort((a, b) => compareText(a.id, b.id));
    return list;
}

function allEventsSorted(st) {
    const list = Object.values(st.events);
    list.sort((a, b) => (a.day !== b.day ? a.day - b.day : compareText(a.eid, b.eid)));
    return list;
}

function eventsForMember(st, mid) {
    const list = Object.values(st.events).filter((ev) => ev.mid === mid);
    list.sort((a, b) => (a.day !== b.day ? a.day - b.day : compareText(a.eid, b.eid)));
    return list;
}

module.exports = {
    MEMBER_LIMIT,
    VITAL_LIMIT,
    GOAL_LIMIT,
    EVENT_LIMIT,
    HISTORY_LIMIT,
    newStore,
    findMember,
    findEvent,
    goalKey,
    findGoal,
    latestVital,
    memberCount,
    vitalCount,
    goalCount,
    eventCount,
    memberHasData,
    nextSequence,
    compareText,
    membersSorted,
    allEventsSorted,
    eventsForMember,
};
