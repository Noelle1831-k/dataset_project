"use strict";
const domain = require("./domain");
const lexer = require("./lexer");
const registry = require("./registry");

function selectExercises(reg, pairs) {
  lexer.requireKeys(pairs, [], ["muscle", "level", "equip", "maxdur"]);
  const muscle = pairs.muscle === undefined ? "ANY" : lexer.asEnum(pairs, "muscle", [...domain.MUSCLES, "ANY"]);
  const level = pairs.level === undefined ? null : lexer.asInt(pairs, "level", 1, 5);
  const equip = pairs.equip === undefined ? null : lexer.asEnum(pairs, "equip", domain.EQUIPS);
  const maxdur = pairs.maxdur === undefined ? null : lexer.asInt(pairs, "maxdur", 0, 200);
  return Object.values(reg.exercises)
    .filter((exercise) => (muscle === "ANY" || exercise.muscle === muscle)
      && (level === null || exercise.level === level)
      && (equip === null || exercise.equip === equip)
      && (maxdur === null || exercise.dur <= maxdur))
    .sort((left, right) => (left.level - right.level) || (left.dur - right.dur)
      || (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
}

function renderSearch(reg, pairs) {
  const picks = selectExercises(reg, pairs);
  const lines = picks.map((exercise) => "EX id=" + exercise.id + " name=" + exercise.name
    + " muscle=" + exercise.muscle + " level=" + exercise.level
    + " equip=" + exercise.equip + " dur=" + exercise.dur);
  lines.push("OK SEARCH count=" + picks.length);
  return lines;
}

function renderBoard(reg, pairs) {
  lexer.requireKeys(pairs, ["n"], ["goal"]);
  const limit = lexer.asInt(pairs, "n", 1, 20);
  const goal = pairs.goal === undefined ? null : lexer.asEnum(pairs, "goal", domain.GOALS);
  const rows = Object.values(reg.clients)
    .filter((client) => client.total > 0 && (goal === null || client.goal === goal))
    .sort((left, right) => (right.total - left.total) || (right.count - left.count)
      || (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  const picked = rows.slice(0, limit);
  const lines = picked.map((client, index) => "RANK pos=" + (index + 1) + " id=" + client.id
    + " goal=" + client.goal + " volume=" + client.total + " sessions=" + client.count);
  lines.push("OK BOARD count=" + picked.length + " volume=" + registry.totalVolume(reg));
  return lines;
}

module.exports = { selectExercises, renderSearch, renderBoard };
