"use strict";

const P = require("./parser");
const S = require("./store");

const MAG_MIN = 0;
const MAG_MAX = 10000;
const RA_MIN = 0;
const RA_MAX = 360000;
const DEC_MIN = -90000;
const DEC_MAX = 90000;

function parseCoords(tokens, base) {
  const mag = P.parseIntStrict(tokens[base]);
  const ra = P.parseIntStrict(tokens[base + 1]);
  const dec = P.parseIntStrict(tokens[base + 2]);
  if (mag === null || ra === null || dec === null) {
    return null;
  }
  return [mag, ra, dec];
}

function coordsValid(mag, ra, dec) {
  if (!P.inRange(mag, MAG_MIN, MAG_MAX)) {
    return false;
  }
  if (!P.inRange(ra, RA_MIN, RA_MAX)) {
    return false;
  }
  return P.inRange(dec, DEC_MIN, DEC_MAX);
}

function applyAdd(store, tokens) {
  if (tokens.length !== 7) {
    return "E_ARGS";
  }
  const sid = tokens[1];
  const name = tokens[2];
  const cons = tokens[6];
  if (!P.validToken(sid, P.ID_MAX) || !P.validToken(name, P.NAME_MAX)) {
    return "E_ARGS";
  }
  const coords = parseCoords(tokens, 3);
  if (coords === null || !P.validToken(cons, P.CONS_MAX)) {
    return "E_ARGS";
  }
  if (!coordsValid(coords[0], coords[1], coords[2])) {
    return "E_DOMAIN";
  }
  if (store.get(sid) !== null) {
    return "E_DUP";
  }
  const star = new S.Star(sid, name, coords[0], coords[1], coords[2], cons);
  store.put(star);
  store.journal.push(new S.Action("ADD", star.clone(), null));
  return null;
}

function applyUpdate(store, tokens) {
  if (tokens.length !== 6) {
    return "E_ARGS";
  }
  const sid = tokens[1];
  const cons = tokens[5];
  if (!P.validToken(sid, P.ID_MAX) || !P.validToken(cons, P.CONS_MAX)) {
    return "E_ARGS";
  }
  const coords = parseCoords(tokens, 2);
  if (coords === null) {
    return "E_ARGS";
  }
  if (!coordsValid(coords[0], coords[1], coords[2])) {
    return "E_DOMAIN";
  }
  const old = store.get(sid);
  if (old === null) {
    return "E_MISSING";
  }
  const snapshot = old.clone();
  old.mag = coords[0];
  old.ra = coords[1];
  old.dec = coords[2];
  old.cons = cons;
  store.put(old);
  store.journal.push(new S.Action("UPDATE", old.clone(), snapshot));
  return null;
}

function applyDelete(store, tokens) {
  if (tokens.length !== 2) {
    return "E_ARGS";
  }
  const sid = tokens[1];
  if (!P.validToken(sid, P.ID_MAX)) {
    return "E_ARGS";
  }
  const old = store.get(sid);
  if (old === null) {
    return "E_MISSING";
  }
  store.drop(sid);
  store.journal.push(new S.Action("DEL", old.clone(), null));
  return null;
}

module.exports = {
  MAG_MAX: MAG_MAX,
  applyAdd: applyAdd,
  applyUpdate: applyUpdate,
  applyDelete: applyDelete,
};
