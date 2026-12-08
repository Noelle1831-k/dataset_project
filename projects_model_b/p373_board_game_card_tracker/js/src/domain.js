"use strict";

const { LexError, decodeToken, decodeInt } = require("./lexer");

const CONDITIONS = ["MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED"];
const COND_WEIGHTS = {
  MINT: 1000,
  NEAR_MINT: 850,
  EXCELLENT: 700,
  GOOD: 450,
  PLAYED: 200,
};
const UPDATE_FIELDS = new Set(["qty", "condition", "folder", "tag", "value"]);

function normalizeCondition(raw) {
  const condition = String(raw).toUpperCase();
  if (!COND_WEIGHTS[condition]) {
    throw new LexError("ARG");
  }
  return condition;
}

function createCard(fields) {
  return {
    cardId: fields.cardId,
    name: fields.name,
    qty: fields.qty,
    condition: fields.condition,
    folder: fields.folder,
    tag: fields.tag,
    value: fields.value,
  };
}

function cardScore(card) {
  return Math.floor((card.qty * card.value * COND_WEIGHTS[card.condition]) / 1000);
}

function cardLine(card) {
  return `CARD id=${card.cardId} name=${card.name} qty=${card.qty} ` +
    `cond=${card.condition} folder=${card.folder} tag=${card.tag} ` +
    `value=${card.value} score=${cardScore(card)}`;
}

function buildCard(args) {
  if (args.length !== 6 && args.length !== 7) {
    throw new LexError("SYNTAX");
  }
  const [ident, name, qtyRaw, condRaw, folder, tag] = args;
  const valueRaw = args.length === 7 ? args[6] : "10";
  return createCard({
    cardId: decodeToken(ident),
    name: decodeToken(name),
    qty: decodeInt(qtyRaw, 1, 999),
    condition: normalizeCondition(condRaw),
    folder: decodeToken(folder),
    tag: decodeToken(tag),
    value: decodeInt(valueRaw, 0, 9999),
  });
}

function applyField(card, field, raw) {
  if (!UPDATE_FIELDS.has(field)) {
    throw new LexError("UNKNOWN");
  }
  const next = { ...card };
  if (field === "qty") {
    next.qty = decodeInt(raw, 1, 999);
  } else if (field === "value") {
    next.value = decodeInt(raw, 0, 9999);
  } else if (field === "condition") {
    next.condition = normalizeCondition(raw);
  } else if (field === "folder") {
    next.folder = decodeToken(raw);
  } else {
    next.tag = decodeToken(raw);
  }
  return next;
}

module.exports = {
  CONDITIONS,
  COND_WEIGHTS,
  normalizeCondition,
  createCard,
  cardScore,
  cardLine,
  buildCard,
  applyField,
};
