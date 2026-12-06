"use strict";

const { ERR_DUP, ERR_MISS, ERR_RANGE, ERR_FULL } = require("./parser");
const { Quest, validValues } = require("./store");

function addQuest(roster, undo, qid, enemy, skill, time) {
  if (roster.full()) {
    return { code: ERR_FULL, quest: null };
  }
  if (roster.find(qid) !== undefined) {
    return { code: ERR_DUP, quest: null };
  }
  if (!validValues(enemy, skill, time)) {
    return { code: ERR_RANGE, quest: null };
  }
  const quest = new Quest(qid, enemy, skill, time);
  undo.record("ADD", quest);
  roster.insert(quest);
  return { code: "OK", quest: quest };
}

function updateQuest(roster, undo, qid, enemy, skill, time) {
  const previous = roster.find(qid);
  if (previous === undefined) {
    return { code: ERR_MISS, quest: null };
  }
  if (!validValues(enemy, skill, time)) {
    return { code: ERR_RANGE, quest: null };
  }
  undo.record("UPDATE", previous);
  const changed = new Quest(qid, enemy, skill, time);
  roster.insert(changed);
  return { code: "OK", quest: changed };
}

function deleteQuest(roster, undo, qid) {
  const previous = roster.find(qid);
  if (previous === undefined) {
    return { code: ERR_MISS, quest: null };
  }
  undo.record("DEL", previous);
  roster.erase(qid);
  return { code: "OK", quest: previous };
}

module.exports = { addQuest, updateQuest, deleteQuest };
