"use strict";

const {
  ALERT_LOAD, EXERCISES, buildUser, exerciseById, goalRank, loadFor,
} = require("./domain");
const { createJournal } = require("./journal");
const { InputError, decodeInt, decodeUid } = require("./lexer");
const { createRegistry } = require("./registry");

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createOperations() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(uidToken, goalToken, levelToken, equipToken) {
    const uid = decodeUid(uidToken);
    const level = decodeInt(levelToken, "level");
    const equipment = decodeInt(equipToken, "equip");
    const user = buildUser(uid, goalToken, level, equipment);
    registry.add(user);
    journal.record("REGISTER", uid, null);
    return ["OK REGISTER " + uid];
  }

  function log(uidToken, exToken, minuteToken, rpeToken) {
    const uid = decodeUid(uidToken);
    const user = registry.get(uid);
    const exId = exToken.toUpperCase();
    const item = exerciseById(exId);
    if (item === undefined) {
      throw new InputError("NOT_FOUND", exId);
    }
    const minutes = decodeInt(minuteToken, "minutes", 1, 180);
    const rpe = decodeInt(rpeToken, "rpe", 1, 10);
    const load = loadFor(item, minutes, rpe);
    journal.record("LOG", uid, user);
    user.totalLoad += load;
    user.sessions += 1;
    user.entries.push([exId, minutes, rpe, load, item.muscle]);
    const lines = ["OK LOG " + uid + " " + String(load)];
    if (load >= ALERT_LOAD) {
      lines.push("ALERT HIGH_LOAD " + uid + " " + String(load));
    }
    return lines;
  }

  function plan(uidToken) {
    const uid = decodeUid(uidToken);
    const user = registry.get(uid);
    const maximum = Math.min(5, user.level + 1);
    const target = Math.min(5, user.level + 1);
    const choices = [];
    for (const item of EXERCISES) {
      if (!item.goals.includes(user.goal)) {
        continue;
      }
      if ((item.equipment & user.equipment) !== item.equipment) {
        continue;
      }
      if (item.intensity > maximum) {
        continue;
      }
      let score = 40 - Math.abs(item.intensity - target) * 5;
      score += (7 - goalRank(user.goal, item.muscle)) * 4;
      choices.push({ sortScore: -score, exId: item.exId, item });
    }
    choices.sort((left, right) => left.sortScore - right.sortScore || compareIds(left.exId, right.exId));
    if (choices.length === 0) {
      throw new InputError("EMPTY", "plan");
    }
    const selected = [];
    const muscles = new Set();
    for (const choice of choices) {
      if (!muscles.has(choice.item.muscle)) {
        selected.push(choice.item);
        muscles.add(choice.item.muscle);
      }
      if (selected.length === 4) {
        break;
      }
    }
    if (selected.length < 4) {
      for (const choice of choices) {
        if (!selected.includes(choice.item)) {
          selected.push(choice.item);
        }
        if (selected.length === 4) {
          break;
        }
      }
    }
    const sets = 2 + (user.level >= 3 ? 1 : 0) + (user.level >= 5 ? 1 : 0);
    let reps;
    if (user.goal === "WL") {
      reps = 10 + (5 - user.level) * 2;
    } else if (user.goal === "MG") {
      reps = 6 + user.level * 2;
    } else {
      reps = 12 + user.level * 3;
    }
    const lines = ["PLAN " + uid + " " + String(selected.length)];
    for (const item of selected) {
      lines.push("ITEM " + item.exId + " " + String(sets) + " " + String(reps));
    }
    return lines;
  }

  return { registry, journal, register, log, plan };
}

module.exports = { createOperations, compareIds };
