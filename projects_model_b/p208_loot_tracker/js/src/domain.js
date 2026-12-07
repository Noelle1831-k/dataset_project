"use strict";

const CATEGORIES = ["WEAPON", "ARMOR", "POTION", "MATERIAL", "QUEST", "MISC"];
const STATUS = { ACTIVE: "ACTIVE", EXPIRED: "EXPIRED" };
const LIMITS = {
  capacity: 64,
  qtyMin: 1,
  qtyMax: 999,
  valueMin: 1,
  valueMax: 100000,
  expiresMax: 1000000,
  clockMax: 1000000,
};
const PATCH_KEYS = ["qty", "value", "expires"];

const { decodeEnum, decodeId, decodeInt, hasKey, protocolError, requireKeys } = require("./lexer");

function makeItem(id, category, qty, value, expires, seq) {
  return { id, category, qty, value, expires, seq };
}

function cloneItem(item) {
  return {
    id: item.id,
    category: item.category,
    qty: item.qty,
    value: item.value,
    expires: item.expires,
    seq: item.seq,
  };
}

function itemTotal(item) {
  return item.qty * item.value;
}

function statusOf(item, clock) {
  if (item.expires !== 0 && item.expires <= clock) {
    return STATUS.EXPIRED;
  }
  return STATUS.ACTIVE;
}

function describeItem(item, clock) {
  return (
    "id=" + item.id +
    " cat=" + item.category +
    " qty=" + item.qty +
    " value=" + item.value +
    " expires=" + item.expires +
    " status=" + statusOf(item, clock)
  );
}

function buildItem(pairs, seq) {
  requireKeys(pairs, ["id", "cat", "qty", "value"]);
  for (const key of Object.keys(pairs)) {
    if (["id", "cat", "qty", "value", "expires"].indexOf(key) < 0) {
      throw protocolError("BAD_ARG");
    }
  }
  const id = decodeId(pairs.id);
  const category = decodeEnum(pairs.cat, CATEGORIES);
  const qty = decodeInt(pairs.qty, LIMITS.qtyMin, LIMITS.qtyMax);
  const value = decodeInt(pairs.value, LIMITS.valueMin, LIMITS.valueMax);
  const expires = hasKey(pairs, "expires")
    ? decodeInt(pairs.expires, 0, LIMITS.expiresMax)
    : 0;
  return makeItem(id, category, qty, value, expires, seq);
}

function validatePatch(pairs) {
  if (!hasKey(pairs, "id")) {
    throw protocolError("SYNTAX");
  }
  for (const key of Object.keys(pairs)) {
    if (key !== "id" && PATCH_KEYS.indexOf(key) < 0) {
      throw protocolError("BAD_ARG");
    }
  }
  const patch = {};
  if (hasKey(pairs, "qty")) {
    patch.qty = decodeInt(pairs.qty, LIMITS.qtyMin, LIMITS.qtyMax);
  }
  if (hasKey(pairs, "value")) {
    patch.value = decodeInt(pairs.value, LIMITS.valueMin, LIMITS.valueMax);
  }
  if (hasKey(pairs, "expires")) {
    patch.expires = decodeInt(pairs.expires, 0, LIMITS.expiresMax);
  }
  if (Object.keys(patch).length === 0) {
    throw protocolError("SYNTAX");
  }
  return patch;
}

module.exports = {
  CATEGORIES,
  STATUS,
  LIMITS,
  PATCH_KEYS,
  makeItem,
  cloneItem,
  itemTotal,
  statusOf,
  describeItem,
  buildItem,
  validatePatch,
};
