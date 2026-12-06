"use strict";

const parser = require("./parser");

function doAdd(st, toks) {
  if (toks.length !== 5) {
    return "ERR BAD_ARGS";
  }
  const mid = toks[1];
  const name = toks[2];
  const kind = toks[3];
  if (!parser.isIdent(mid) || !parser.isIdent(name)) {
    return "ERR BAD_ARGS";
  }
  if (!parser.validKind(kind)) {
    return "ERR BAD_KIND";
  }
  const lines = parser.parseIntTok(toks[4], 0, 1000000);
  if (lines === null) {
    return "ERR BAD_LINES";
  }
  if (st.has(mid)) {
    return "ERR DUP_ID";
  }
  st.addMod(mid, name, kind, lines);
  return "OK ADD " + mid;
}

function doDep(st, toks) {
  if (toks.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const a = toks[1];
  const b = toks[2];
  if (!parser.isIdent(a) || !parser.isIdent(b)) {
    return "ERR BAD_ARGS";
  }
  if (!st.has(a)) {
    return "ERR NO_SUCH " + a;
  }
  if (!st.has(b)) {
    return "ERR NO_SUCH " + b;
  }
  if (a === b) {
    return "ERR SELF_DEP";
  }
  if (st.edgeIndex(a, b) >= 0) {
    return "ERR DUP_EDGE";
  }
  st.addEdge(a, b);
  return "OK DEP " + a + " > " + b;
}

function doDel(st, toks) {
  if (toks.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const mid = toks[1];
  if (!parser.isIdent(mid)) {
    return "ERR BAD_ARGS";
  }
  if (!st.has(mid)) {
    return "ERR NO_SUCH " + mid;
  }
  const removed = st.dropIncident(mid);
  st.delMod(mid);
  return "OK DEL " + mid + " " + String(removed);
}

function isMutator(verb) {
  return verb === "ADD" || verb === "DEP" || verb === "DEL";
}

function apply(st, toks) {
  if (toks[0] === "ADD") {
    return doAdd(st, toks);
  }
  if (toks[0] === "DEP") {
    return doDep(st, toks);
  }
  if (toks[0] === "DEL") {
    return doDel(st, toks);
  }
  return "ERR BAD_VERB";
}

module.exports = { doAdd, doDep, doDel, isMutator, apply };
