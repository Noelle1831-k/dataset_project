"use strict";

const { MUSCLES, EQUIPS, GOALS, isWord, parseInteger, muscleRank, parseEquipList } = require("./parser");
const { Exercise, Session, User, findEx, findUser } = require("./store");
const { recordAddEx, recordDelEx, recordProfile, recordLog } = require("./history");

function cmdEx(state, args) {
    if (args.length !== 8) {
        return ["ERR ARG"];
    }
    const eid = args[1];
    const name = args[2];
    if (!isWord(eid) || !isWord(name)) {
        return ["ERR ARG"];
    }
    if (muscleRank(args[3]) >= MUSCLES.length || EQUIPS.indexOf(args[4]) < 0) {
        return ["ERR ARG"];
    }
    const duration = parseInteger(args[5], 1, 240);
    const intensity = parseInteger(args[6], 1, 5);
    const calories = parseInteger(args[7], 1, 100);
    if (duration === null || intensity === null || calories === null) {
        return ["ERR ARG"];
    }
    if (findEx(state, eid) !== undefined) {
        return ["ERR DUP"];
    }
    state.exercises[eid] = new Exercise(eid, name, args[3], args[4], duration, intensity, calories);
    state.undo.push(recordAddEx(eid));
    return ["OK EX " + eid];
}

function cmdUsr(state, args) {
    if (args.length !== 6) {
        return ["ERR ARG"];
    }
    const uid = args[1];
    if (!isWord(uid) || GOALS.indexOf(args[2]) < 0) {
        return ["ERR ARG"];
    }
    const level = parseInteger(args[3], 1, 3);
    const mask = parseEquipList(args[4]);
    if (level === null || mask === null) {
        return ["ERR ARG"];
    }
    const duration = parseInteger(args[5], 10, 600);
    if (duration === null) {
        return ["ERR ARG"];
    }
    let user = findUser(state, uid);
    if (user === undefined) {
        user = new User(uid);
        state.users[uid] = user;
        state.undo.push(recordProfile(uid, null));
    } else {
        state.undo.push(recordProfile(uid, user));
    }
    user.goal = args[2];
    user.level = level;
    user.equipMask = mask;
    user.maxDuration = duration;
    return ["OK USR " + uid];
}

function cmdLog(state, args) {
    if (args.length !== 4) {
        return ["ERR ARG"];
    }
    const user = findUser(state, args[1]);
    if (user === undefined) {
        return ["ERR NOUSER"];
    }
    const exercise = findEx(state, args[2]);
    if (exercise === undefined) {
        return ["ERR NOEX"];
    }
    const minutes = parseInteger(args[3], 1, exercise.duration);
    if (minutes === null) {
        return ["ERR RANGE"];
    }
    const calories = minutes * exercise.cal;
    state.seq += 1;
    user.sessions.push(new Session(args[2], exercise.muscle, minutes, calories));
    user.totalMin += minutes;
    user.totalCal += calories;
    state.undo.push(recordLog(args[1], args[2], minutes, calories));
    return ["OK LOG " + args[1] + " " + args[2] + " " + minutes + " " + calories + " " + user.sessions.length];
}

function cmdDel(state, args) {
    if (args.length !== 2) {
        return ["ERR ARG"];
    }
    const exercise = findEx(state, args[1]);
    if (exercise === undefined) {
        return ["ERR NOEX"];
    }
    delete state.exercises[args[1]];
    state.undo.push(recordDelEx(exercise));
    return ["OK DEL " + args[1]];
}

module.exports = { cmdEx, cmdUsr, cmdLog, cmdDel };
