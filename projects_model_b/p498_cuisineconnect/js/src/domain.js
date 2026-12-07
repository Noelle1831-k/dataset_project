"use strict";
const TAGS = new Set(["vegan", "glutenfree", "spicy", "dairy", "nutfree", "keto"]);
const MODES = ["delivery", "pickup"];
const LEADS = { delivery: 15, pickup: 10 };
const DELIVERY_FEE = 299;
class DomainError extends Error {
  constructor(code) { super(code); this.code = code; }
}
function validateId(value, code = "BAD_ID") {
  if (!/^[A-Za-z0-9_-]{1,16}$/.test(value)) throw new DomainError(code);
  return value;
}
function normalizeTags(parts) {
  const tags = new Set();
  for (const part of parts) {
    const tag = part.trim().toLowerCase();
    if (!TAGS.has(tag)) throw new DomainError("BAD_TAG");
    tags.add(tag);
  }
  return Array.from(tags).sort();
}
function makeDish(did, rest, price, prep, tagParts) {
  if (price < 0 || price > 1000000 || prep < 0 || prep > 240) throw new DomainError("BAD_RANGE");
  return { did: validateId(did), rest: validateId(rest), price, prep, tags: normalizeTags(tagParts) };
}
function checkSlot(dish, mode, slot) {
  if (!MODES.includes(mode)) throw new DomainError("BAD_CHOICE");
  if (slot < 0 || slot > 1440) throw new DomainError("BAD_RANGE");
  if (slot < dish.prep + LEADS[mode]) throw new DomainError("SLOT_WINDOW");
}
function checkNote(note) {
  if (!note || note.length > 24 || !/^[A-Za-z0-9_-]+$/.test(note)) throw new DomainError("BAD_NOTE");
  return note;
}
function makeOrder(oid, dish, qty, mode, slot, note) {
  if (qty < 1 || qty > 9) throw new DomainError("BAD_QTY");
  checkSlot(dish, mode, slot);
  return { oid: validateId(oid), did: dish.did, qty, mode, slot, note: checkNote(note), status: "active" };
}
function modifyOrder(order, dish, qty, mode, slot, note) {
  if (order.status !== "active") throw new DomainError("NOT_ACTIVE");
  return makeOrder(order.oid, dish, qty, mode, slot, note);
}
function totalOf(order, dish) {
  return dish.price * order.qty + (order.mode === "delivery" ? DELIVERY_FEE : 0);
}
module.exports = { TAGS, MODES, LEADS, DELIVERY_FEE, DomainError, validateId, normalizeTags, makeDish, checkSlot, checkNote, makeOrder, modifyOrder, totalOf };
