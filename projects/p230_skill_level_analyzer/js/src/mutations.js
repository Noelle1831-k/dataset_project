"use strict";

const { CommandError, parseBounded, parseName, parsePositive } = require("./parser");
const { MAX_SKILLS, Skill } = require("./store");

function guardHistory(history) {
  if (history.isFull()) {
    throw new CommandError("ERR CAP");
  }
}

function createSkill(store, history, idText, nameText, attrText, complexityText, progressionText) {
  const skillId = parsePositive(idText);
  const name = parseName(nameText);
  const attr = parseBounded(attrText, 1, 100);
  const complexity = parseBounded(complexityText, 1, 100);
  const progression = parseBounded(progressionText, 1, 100);
  if (store.has(skillId)) {
    throw new CommandError("ERR DUP");
  }
  if (store.count >= MAX_SKILLS) {
    throw new CommandError("ERR CAP");
  }
  guardHistory(history);
  const record = new Skill(skillId, name, attr, complexity, progression);
  store.insert(record);
  history.recordAdd(record);
  return record;
}

function updateSkill(store, history, idText, attrText, complexityText, progressionText) {
  const skillId = parsePositive(idText);
  const attr = parseBounded(attrText, 1, 100);
  const complexity = parseBounded(complexityText, 1, 100);
  const progression = parseBounded(progressionText, 1, 100);
  const old = store.get(skillId);
  if (old === null) {
    throw new CommandError("ERR NOT_FOUND");
  }
  guardHistory(history);
  const fresh = new Skill(skillId, old.name, attr, complexity, progression);
  store.replace(fresh);
  history.recordUpdate(old);
  return [old, fresh];
}

function deleteSkill(store, history, idText) {
  const skillId = parsePositive(idText);
  const old = store.get(skillId);
  if (old === null) {
    throw new CommandError("ERR NOT_FOUND");
  }
  guardHistory(history);
  store.remove(skillId);
  history.recordDelete(old);
  return old;
}

module.exports = { createSkill, updateSkill, deleteSkill };
