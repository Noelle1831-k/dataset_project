"use strict";

const parser = require("./parser");
const store = require("./store");

function addEntry(st, tokens) {
  if (tokens.length < 5 || tokens.length > 7) {
    return "ERR SYNTAX";
  }
  const [eid, idCode] = parser.parseId(tokens[1]);
  if (idCode !== null) {
    return "ERR " + idCode;
  }
  const [kind, kindCode] = parser.parseKind(tokens[2]);
  if (kindCode !== null) {
    return "ERR " + kindCode;
  }
  const [amount, amountCode] = parser.parseAmount(tokens[3]);
  if (amountCode !== null) {
    return "ERR " + amountCode;
  }
  const [cat, catCode] = parser.parseCat(tokens[4]);
  if (catCode !== null) {
    return "ERR " + catCode;
  }
  let goal = 0;
  let prio = 50;
  if (tokens.length >= 6) {
    const [g, goalCode] = parser.parseAmount(tokens[5]);
    if (goalCode !== null) {
      return "ERR " + goalCode;
    }
    goal = g;
  }
  if (tokens.length === 7) {
    const [p, prioCode] = parser.parsePrio(tokens[6]);
    if (prioCode !== null) {
      return "ERR " + prioCode;
    }
    prio = p;
  }
  if (st.has(eid)) {
    return "ERR DUP";
  }
  st.insert(new store.Entry(eid, kind, amount, cat, goal, prio));
  st.pushHistory({ op: "add", eid: eid });
  return "OK ADD " + eid + " " + st.count();
}

function setValue(field, raw) {
  if (field === "kind") {
    return parser.parseKind(raw);
  }
  if (field === "amount" || field === "goal") {
    return parser.parseAmount(raw);
  }
  if (field === "prio") {
    return parser.parsePrio(raw);
  }
  if (field === "cat") {
    return parser.parseCat(raw);
  }
  return [null, "FIELD"];
}

function setField(st, tokens) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const [eid, idCode] = parser.parseId(tokens[1]);
  if (idCode !== null) {
    return "ERR " + idCode;
  }
  if (!st.has(eid)) {
    return "ERR MISSING";
  }
  const field = tokens[2].toLowerCase();
  const [value, code] = setValue(field, tokens[3]);
  if (code !== null) {
    return "ERR " + code;
  }
  const target = st.find(eid);
  const old = target[field];
  target[field] = value;
  st.seq += 1;
  st.pushHistory({ op: "set", eid: eid, field: field, old: old });
  return "OK SET " + eid + " " + st.count();
}

function delEntry(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const [eid, idCode] = parser.parseId(tokens[1]);
  if (idCode !== null) {
    return "ERR " + idCode;
  }
  if (!st.has(eid)) {
    return "ERR MISSING";
  }
  const old = st.remove(eid);
  st.pushHistory({ op: "del", entry: old.clone() });
  return "OK DEL " + eid + " " + st.count();
}

module.exports = { addEntry, setField, delEntry };
