"use strict";

const parser = require("./parser");
const store = require("./store");

function cmdAdd(s, undo, tokens) {
  if (!parser.checkArity(tokens, 6)) {
    return "ERR ARG";
  }
  const sid = tokens[1];
  const from = tokens[2];
  const to = tokens[3];
  if (!parser.validId(sid) || !parser.validId(from) || !parser.validId(to)) {
    return "ERR BADID";
  }
  const length = parser.parseBounded(tokens[4], 1, 1000000);
  const capacity = parser.parseBounded(tokens[5], 1, 1000000);
  if (length === null || capacity === null) {
    return "ERR RANGE";
  }
  if (s.get(sid) !== undefined) {
    return "ERR DUP";
  }
  if (s.full()) {
    return "ERR CAP";
  }
  const segment = new store.Segment(sid, from, to, length, capacity);
  undo.push(s);
  s.insert(segment);
  return "OK ADD " + sid;
}

function cmdObs(s, undo, tokens) {
  if (!parser.checkArity(tokens, 4)) {
    return "ERR ARG";
  }
  const sid = tokens[1];
  if (!parser.validId(sid)) {
    return "ERR BADID";
  }
  const segment = s.get(sid);
  if (segment === undefined) {
    return "ERR NOID";
  }
  const hour = parser.parseBounded(tokens[2], 0, 23);
  const flow = parser.parseBounded(tokens[3], 0, 100000);
  if (hour === null || flow === null) {
    return "ERR RANGE";
  }
  undo.push(s);
  segment.addObservation(hour, flow);
  s.obsTotal += 1;
  return "OK OBS " + sid;
}

function cmdInc(s, undo, tokens) {
  if (!parser.checkArity(tokens, 4)) {
    return "ERR ARG";
  }
  const sid = tokens[1];
  if (!parser.validId(sid)) {
    return "ERR BADID";
  }
  const segment = s.get(sid);
  if (segment === undefined) {
    return "ERR NOID";
  }
  const hour = parser.parseBounded(tokens[2], 0, 23);
  const severity = parser.parseBounded(tokens[3], 1, 5);
  if (hour === null || severity === null) {
    return "ERR RANGE";
  }
  if (segment.incidents.length >= 32) {
    return "ERR CAP";
  }
  undo.push(s);
  segment.incidents.push({ hour, severity });
  s.incTotal += 1;
  return "OK INC " + sid;
}

module.exports = { cmdAdd, cmdObs, cmdInc };
