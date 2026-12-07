"use strict";

const parser = require("./parser");
const storeMod = require("./store");
const { Op } = require("./history");

const PITCH_MIN = 0;
const PITCH_MAX = 127;
const DUR_MIN = 10;
const DUR_MAX = 60000;
const VEL_MIN = 1;
const VEL_MAX = 127;

function limitFor(field) {
  if (field === "pitch") {
    return [PITCH_MIN, PITCH_MAX];
  }
  if (field === "dur") {
    return [DUR_MIN, DUR_MAX];
  }
  return [VEL_MIN, VEL_MAX];
}

function mutAdd(store, hist, sid, pitchTok, durTok, velTok) {
  if (!parser.validId(sid)) {
    return "ERR SYNTAX";
  }
  const values = [];
  const toks = [pitchTok, durTok, velTok];
  for (let i = 0; i < toks.length; i += 1) {
    const val = parser.parseInteger(toks[i]);
    if (val === null) {
      return "ERR SYNTAX";
    }
    values.push(val);
  }
  const pitch = values[0];
  const dur = values[1];
  const vel = values[2];
  if (pitch < PITCH_MIN || pitch > PITCH_MAX) {
    return "ERR RANGE";
  }
  if (dur < DUR_MIN || dur > DUR_MAX || vel < VEL_MIN || vel > VEL_MAX) {
    return "ERR RANGE";
  }
  if (store.find(sid) >= 0) {
    return "ERR DUP_ID";
  }
  const pos = store.append(new storeMod.Note(sid, pitch, dur, vel));
  if (pos < 0) {
    return "ERR CAPACITY";
  }
  hist.record(new Op("ADD", sid, "", 0, 0, pos, null, 0));
  return "OK ADD " + sid + " " + pos;
}

function mutSet(store, hist, sid, fieldTok, valueTok) {
  if (!parser.validId(sid)) {
    return "ERR SYNTAX";
  }
  const field = parser.upper(fieldTok);
  if (field !== "PITCH" && field !== "DUR" && field !== "VEL") {
    return "ERR FIELD";
  }
  const lowField = field.toLowerCase();
  const val = parser.parseInteger(valueTok);
  if (val === null) {
    return "ERR SYNTAX";
  }
  const bounds = limitFor(lowField);
  if (val < bounds[0] || val > bounds[1]) {
    return "ERR RANGE";
  }
  const idx = store.find(sid);
  if (idx < 0) {
    return "ERR NO_ID";
  }
  const ev = store.events[idx];
  const oldValue = ev[lowField];
  if (oldValue === val) {
    return "OK SET " + sid + " " + lowField + " " + val;
  }
  ev[lowField] = val;
  hist.record(new Op("SET", sid, lowField, oldValue, val, -1, null, 0));
  return "OK SET " + sid + " " + lowField + " " + val;
}

function mutDel(store, hist, sid) {
  if (!parser.validId(sid)) {
    return "ERR SYNTAX";
  }
  const idx = store.find(sid);
  if (idx < 0) {
    return "ERR NO_ID";
  }
  const note = store.events[idx];
  store.removeAt(idx);
  hist.record(new Op("DEL", sid, "", 0, 0, idx, note, 0));
  return "OK DEL " + sid + " " + idx;
}

function mutCopy(store, hist, sid, newId) {
  if (!parser.validId(sid) || !parser.validId(newId)) {
    return "ERR SYNTAX";
  }
  const idx = store.find(sid);
  if (idx < 0) {
    return "ERR NO_ID";
  }
  if (store.find(newId) >= 0) {
    return "ERR DUP_ID";
  }
  const src = store.events[idx];
  const pos = store.append(new storeMod.Note(newId, src.pitch, src.dur, src.vel));
  if (pos < 0) {
    return "ERR CAPACITY";
  }
  hist.record(new Op("COPY", newId, "", 0, 0, pos, null, 0));
  return "OK COPY " + sid + " " + newId + " " + pos;
}

function mutLoad(store, hist, styleTok) {
  const name = parser.upper(styleTok);
  const idx = storeMod.styleIndex(name);
  if (idx < 0) {
    return "ERR NO_STYLE";
  }
  hist.record(new Op("STYLE", "", "", 0, 0, -1, null, store.styleIdx));
  store.styleIdx = idx;
  return "OK STYLE " + name + " " + storeMod.STYLES[idx].tempo;
}

module.exports = { mutAdd, mutSet, mutDel, mutCopy, mutLoad };
