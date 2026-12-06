"use strict";

const history = require("./history");
const store = require("./store");
const parser = require("./parser");

function cmdDev(state, toks) {
  if (!parser.argCount(toks, 4)) {
    return ["ERR ARGS"];
  }
  const [did, name, cls, critTok] = toks;
  if (!parser.isIdent(did) || !parser.isIdent(name)) {
    return ["ERR ARGS"];
  }
  if (!parser.isClass(cls)) {
    return ["ERR CLASS"];
  }
  const crit = parser.parseInteger(critTok, 1, 5);
  if (crit === null) {
    return ["ERR ARGS"];
  }
  if (store.findDevice(state, did) !== null) {
    return ["ERR DUP_ID"];
  }
  if (!store.addDevice(state, did, name, cls, crit)) {
    return ["ERR LIMIT"];
  }
  history.record(state, "DEV", did, "", 0);
  return ["OK DEV " + did];
}

function cmdVuln(state, toks) {
  if (!parser.argCount(toks, 4)) {
    return ["ERR ARGS"];
  }
  const [did, vid, sevTok, cvssTok] = toks;
  if (!parser.isIdent(did) || !parser.isIdent(vid)) {
    return ["ERR ARGS"];
  }
  const sev = parser.parseInteger(sevTok, 1, 5);
  const cvss = parser.parseInteger(cvssTok, 0, 10000);
  if (sev === null || cvss === null) {
    return ["ERR ARGS"];
  }
  if (store.findDevice(state, did) === null) {
    return ["ERR NO_DEVICE"];
  }
  if (store.findVuln(state, vid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (!store.addVuln(state, did, vid, sev, cvss)) {
    return ["ERR LIMIT"];
  }
  history.record(state, "VULN", did, vid, 0);
  const opens = store.openCount(state, did);
  return ["OK VULN " + vid + " open=" + opens + " cost=" + sev * 10];
}

function cmdPatch(state, toks) {
  if (!parser.argCount(toks, 1)) {
    return ["ERR ARGS"];
  }
  const vid = toks[0];
  if (!parser.isIdent(vid)) {
    return ["ERR ARGS"];
  }
  const vuln = store.findVuln(state, vid);
  if (vuln === null) {
    return ["ERR NO_VULN"];
  }
  if (vuln.patched) {
    return ["ERR ALREADY"];
  }
  const cost = vuln.sev * 10;
  if (state.budget < cost) {
    return ["ERR BUDGET"];
  }
  vuln.patched = true;
  state.budget -= cost;
  history.record(state, "PATCH", vuln.dev, vid, cost);
  return ["OK PATCH " + vid + " left=" + state.budget];
}

function cmdAccess(state, toks) {
  if (!parser.argCount(toks, 2)) {
    return ["ERR ARGS"];
  }
  const [did, verdict] = toks;
  if (!parser.isIdent(did)) {
    return ["ERR ARGS"];
  }
  if (!parser.isVerdict(verdict)) {
    return ["ERR VERDICT"];
  }
  if (store.findDevice(state, did) === null) {
    return ["ERR NO_DEVICE"];
  }
  if (!store.addAttempt(state, did, verdict)) {
    return ["ERR LIMIT"];
  }
  history.record(state, "ACCESS", did, "", 0);
  return ["OK ACCESS " + did + " " + verdict];
}

module.exports = { cmdDev, cmdVuln, cmdPatch, cmdAccess };
