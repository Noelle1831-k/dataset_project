"use strict";

const { EQUIPS } = require("./parser");

class Exercise {
    constructor(eid, name, muscle, equip, duration, intensity, cal) {
        this.eid = eid;
        this.name = name;
        this.muscle = muscle;
        this.equip = equip;
        this.duration = duration;
        this.intensity = intensity;
        this.cal = cal;
    }

    copy() {
        return new Exercise(this.eid, this.name, this.muscle, this.equip,
            this.duration, this.intensity, this.cal);
    }
}

class Session {
    constructor(exId, muscle, minutes, calories) {
        this.exId = exId;
        this.muscle = muscle;
        this.minutes = minutes;
        this.calories = calories;
    }
}

class User {
    constructor(uid) {
        this.uid = uid;
        this.goal = "strength";
        this.level = 1;
        this.equipMask = 0;
        this.maxDuration = 60;
        this.totalMin = 0;
        this.totalCal = 0;
        this.sessions = [];
    }
}

class State {
    constructor() {
        this.exercises = {};
        this.users = {};
        this.undo = [];
        this.seq = 0;
    }
}

function findEx(state, eid) {
    return state.exercises[eid];
}

function findUser(state, uid) {
    return state.users[uid];
}

function hasEquip(user, equip) {
    if (equip === "none") {
        return true;
    }
    const slot = EQUIPS.indexOf(equip);
    if (slot < 0) {
        return false;
    }
    return (user.equipMask & (1 << slot)) !== 0;
}

module.exports = { Exercise, Session, User, State, findEx, findUser, hasEquip };
