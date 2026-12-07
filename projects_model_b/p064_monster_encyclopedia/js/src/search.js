"use strict";
const { ELEMENTS, LexError, decodeInt } = require("./lexer");

const FILTER_FIELDS = ["element", "tier", "defeated", "name"];
const TIER_RANK = { normal: 0, elite: 1, boss: 2 };

function matches(monster, field, value) {
  if (field === "element") return monster.element === value;
  if (field === "tier") {
    const reward = monster.reward;
    const tier = reward >= 50 ? "boss" : reward >= 20 ? "elite" : "normal";
    return tier === value;
  }
  if (field === "defeated") return monster.defeated === decodeInt(value);
  return monster.name === value;
}

function scalar(monster, key) {
  if (key === "tier") {
    const reward = monster.reward;
    return TIER_RANK[reward >= 50 ? "boss" : reward >= 20 ? "elite" : "normal"];
  }
  return key === "def" ? monster.defense : monster[key];
}

function compare(a, b) {
  if (typeof a === "string") return a < b ? -1 : a > b ? 1 : 0;
  return a - b;
}

function filterRecords(reg, pairs) {
  const allowed = new Set(["field", "value", "sort", "order", "topk"]);
  for (const key of Object.keys(pairs)) if (!allowed.has(key)) throw new LexError("key");
  const field = pairs.field;
  const value = pairs.value;
  if ((field === undefined) !== (value === undefined)) throw new LexError("pair");
  if (field !== undefined) {
    if (FILTER_FIELDS.indexOf(field) < 0) throw new LexError("field");
    if (field === "element" && ELEMENTS.indexOf(value) < 0) throw new LexError("value");
    if (field === "tier" && !Object.prototype.hasOwnProperty.call(TIER_RANK, value)) throw new LexError("value");
    if (field === "defeated") decodeInt(value);
  }
  const sort = pairs.sort || "id";
  if (!["id", "name", "hp", "atk", "def", "reward", "tier", "defeated"].includes(sort)) throw new LexError("sort");
  const order = pairs.order || "asc";
  if (order !== "asc" && order !== "desc") throw new LexError("order");
  const topk = decodeInt(pairs.topk || "20");
  if (topk < 1) throw new LexError("topk");
  const rows = reg.all().filter((monster) => field === undefined || matches(monster, field, value));
  rows.sort((a, b) => a.id - b.id);
  rows.sort((a, b) => {
    const delta = compare(scalar(a, sort), scalar(b, sort));
    return order === "desc" ? -delta : delta;
  });
  const shown = rows.slice(0, topk);
  return shown.map((m) => {
    const tier = m.reward >= 50 ? "boss" : m.reward >= 20 ? "elite" : "normal";
    return `MONSTER id=${m.id} name=${m.name} element=${m.element} hp=${m.hp} atk=${m.atk} ` +
      `def=${m.defense} reward=${m.reward} tier=${tier} defeated=${m.defeated}`;
  }).concat([`COUNT shown=${shown.length} total=${rows.length}`]);
}

module.exports = { filterRecords };
