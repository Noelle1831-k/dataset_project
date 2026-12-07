"use strict";
const { ELEMENTS, LexError, decodeInt, bounded } = require("./lexer");

const NUMERIC = { hp: [1, 9999], atk: [0, 999], def: [0, 999], reward: [0, 999] };

function tierFor(reward) {
  if (reward >= 50) return "boss";
  return reward >= 20 ? "elite" : "normal";
}

function checkName(name) {
  if (name.length < 1 || name.length > 24 || name.includes("=")) throw new LexError("name");
  return name;
}

function checkElement(element) {
  if (ELEMENTS.indexOf(element) < 0) throw new LexError("element");
  return element;
}

function fieldValue(field, raw) {
  if (field === "name") return checkName(raw);
  if (field === "element") return checkElement(raw);
  if (!Object.prototype.hasOwnProperty.call(NUMERIC, field)) throw new LexError("field");
  return bounded(decodeInt(raw), NUMERIC[field][0], NUMERIC[field][1]);
}

function createMonster(id, name, element, hp, atk, defense, reward, defeated) {
  return { id, name, element, hp, atk, defense, reward, defeated: defeated || 0 };
}

function monsterLine(monster) {
  const tier = tierFor(monster.reward);
  return `MONSTER id=${monster.id} name=${monster.name} element=${monster.element} ` +
    `hp=${monster.hp} atk=${monster.atk} def=${monster.defense} reward=${monster.reward} ` +
    `tier=${tier} defeated=${monster.defeated}`;
}

module.exports = { NUMERIC, tierFor, fieldValue, createMonster, monsterLine };
