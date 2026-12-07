"use strict";

const parser = require("./parser");
const storeMod = require("./store");

function handleDef(store, hist, args) {
  if (args.length !== 4) {
    return ["ERR ARG"];
  }
  const gid = args[0];
  const typeTok = args[1];
  const angleTok = args[2];
  const opTok = args[3];
  if (!parser.validId(gid)) {
    return ["ERR ID"];
  }
  const gtype = parser.pick(typeTok, parser.TYPES);
  if (gtype === null) {
    return ["ERR TYPE"];
  }
  const angle = parser.asInt(angleTok);
  if (!parser.inRange(angle, 0, 360)) {
    return ["ERR RANGE"];
  }
  const opacity = parser.asInt(opTok);
  if (!parser.inRange(opacity, 0, 100)) {
    return ["ERR RANGE"];
  }
  if (store.has(gid)) {
    return ["ERR EXISTS"];
  }
  if (store.size() >= storeMod.MAX_GRADIENTS) {
    return ["ERR CAP"];
  }
  hist.push(store.snapshot());
  store.create(gid, gtype, angle, opacity);
  return ["OK DEF " + gid];
}

function handleStop(store, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const gid = args[0];
  const posTok = args[1];
  const hexTok = args[2];
  if (!parser.validId(gid)) {
    return ["ERR ID"];
  }
  const g = store.get(gid);
  if (g === undefined) {
    return ["ERR NOID"];
  }
  const pos = parser.asInt(posTok);
  if (!parser.inRange(pos, 0, 100)) {
    return ["ERR RANGE"];
  }
  const hx = parser.normHex(hexTok);
  if (hx === null) {
    return ["ERR HEX"];
  }
  if (g.find(pos) < 0 && g.count() >= storeMod.MAX_STOPS) {
    return ["ERR FULL"];
  }
  hist.push(store.snapshot());
  g.putStop(pos, hx);
  return ["OK STOP " + gid + " " + pos + " " + g.count()];
}

function handleSet(store, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARG"];
  }
  const gid = args[0];
  const fieldTok = args[1];
  const valueTok = args[2];
  if (!parser.validId(gid)) {
    return ["ERR ID"];
  }
  const g = store.get(gid);
  if (g === undefined) {
    return ["ERR NOID"];
  }
  const field = parser.pick(fieldTok, parser.FIELDS);
  if (field === null) {
    return ["ERR FIELD"];
  }
  if (field === "type") {
    const gtype = parser.pick(valueTok, parser.TYPES);
    if (gtype === null) {
      return ["ERR TYPE"];
    }
    hist.push(store.snapshot());
    g.gtype = gtype;
    return ["OK SET " + gid + " type " + gtype];
  }
  if (field === "angle") {
    const angle = parser.asInt(valueTok);
    if (!parser.inRange(angle, 0, 360)) {
      return ["ERR RANGE"];
    }
    hist.push(store.snapshot());
    g.angle = angle;
    return ["OK SET " + gid + " angle " + angle];
  }
  const opacity = parser.asInt(valueTok);
  if (!parser.inRange(opacity, 0, 100)) {
    return ["ERR RANGE"];
  }
  hist.push(store.snapshot());
  g.opacity = opacity;
  return ["OK SET " + gid + " opacity " + opacity];
}

function handleDel(store, hist, args) {
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const gid = args[0];
  if (!parser.validId(gid)) {
    return ["ERR ID"];
  }
  if (!store.has(gid)) {
    return ["ERR NOID"];
  }
  hist.push(store.snapshot());
  store.remove(gid);
  return ["OK DEL " + gid];
}

module.exports = { handleDef, handleStop, handleSet, handleDel };
