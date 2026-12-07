"use strict";
const { LexError, decodeInt, requireKeys } = require("./lexer");
const { createMonster, fieldValue } = require("./domain");

const REGISTER_KEYS = ["id", "name", "element", "hp", "atk", "def", "reward"];
const UPDATE_KEYS = ["id", "field", "value"];

function exactShape(pairs, keys) {
  if (Object.keys(pairs).length !== keys.length) throw new LexError("shape");
  return requireKeys(pairs, keys);
}

function register(reg, pairs) {
  const raw = exactShape(pairs, REGISTER_KEYS);
  const id = decodeInt(raw[0]);
  if (id < 1 || id > 9999) throw new LexError("id");
  const name = fieldValue("name", raw[1]);
  const element = fieldValue("element", raw[2]);
  const hp = fieldValue("hp", raw[3]);
  const atk = fieldValue("atk", raw[4]);
  const defense = fieldValue("def", raw[5]);
  const reward = fieldValue("reward", raw[6]);
  if (!reg.add(createMonster(id, name, element, hp, atk, defense, reward))) {
    return [`ERR DUP id=${id}`];
  }
  return [`OK REGISTER id=${id} total=${reg.size()}`];
}

function update(reg, pairs) {
  const raw = exactShape(pairs, UPDATE_KEYS);
  const id = decodeInt(raw[0]);
  if (id < 1 || id > 9999) throw new LexError("id");
  const monster = reg.get(id);
  if (monster === undefined) return [`ERR NOT_FOUND id=${id}`];
  const field = raw[1];
  const value = fieldValue(field, raw[2]);
  const target = field === "def" ? "defense" : field;
  monster[target] = value;
  return [`OK UPDATE id=${id} field=${field} value=${value}`];
}

function defeat(reg, pairs) {
  const raw = exactShape(pairs, ["id"]);
  const id = decodeInt(raw[0]);
  if (id < 1 || id > 9999) throw new LexError("id");
  const monster = reg.get(id);
  if (monster === undefined) return [`ERR NOT_FOUND id=${id}`];
  if (monster.defeated) return [`ERR DUP_DEFEAT id=${id}`];
  monster.defeated = 1;
  reg.award(monster.reward);
  return [`OK DEFEAT id=${id} reward=${monster.reward} defeated=1`];
}

module.exports = { register, update, defeat };
