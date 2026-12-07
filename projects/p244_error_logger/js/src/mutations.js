"use strict";

const parser = require("./parser");
const storeOps = require("./store");

const MAX_TS = 4102444800;

function fail(code) {
  return { err: code, res: null };
}

function mutAdd(store, tokens) {
  if (tokens.length < 7) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  if (!parser.validSlug(tokens[2], 32)) {
    return fail("PROJ");
  }
  if (!parser.validSlug(tokens[3], 32)) {
    return fail("MOD");
  }
  const weight = parser.severityWeight(tokens[4]);
  if (weight < 1) {
    return fail("SEV");
  }
  const ts = parser.parseIntToken(tokens[5]);
  if (ts === null || ts < 0 || ts > MAX_TS) {
    return fail("TS");
  }
  const msg = parser.parseMessage(tokens, 6);
  if (msg === null) {
    return fail("MSG");
  }
  if (store.has(rid)) {
    return fail("DUP");
  }
  if (store.isFull()) {
    return fail("FULL");
  }
  store.put(storeOps.makeRecord(rid, tokens[2], tokens[3], tokens[4], ts, msg));
  const res = { action: "ADD", id: rid, inverse: { op: "DEL", id: rid }, reply: "OK " + rid };
  return { err: "", res: res };
}

function mutUpdate(store, tokens) {
  if (tokens.length < 5) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  const weight = parser.severityWeight(tokens[2]);
  if (weight < 1) {
    return fail("SEV");
  }
  const ts = parser.parseIntToken(tokens[3]);
  if (ts === null || ts < 0 || ts > MAX_TS) {
    return fail("TS");
  }
  const msg = parser.parseMessage(tokens, 4);
  if (msg === null) {
    return fail("MSG");
  }
  const rec = store.get(rid);
  if (rec === null) {
    return fail("NOENT");
  }
  const inv = { op: "FIELDS", id: rid, sev: rec.sev, ts: rec.ts, msg: rec.msg };
  rec.sev = tokens[2];
  rec.ts = ts;
  rec.msg = msg;
  return { err: "", res: { action: "UPDATE", id: rid, inverse: inv, reply: "OK " + rid } };
}

function mutTag(store, tokens) {
  if (tokens.length !== 3) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  const tag = tokens[2];
  if (!parser.validTag(tag)) {
    return fail("TAG");
  }
  const rec = store.get(rid);
  if (rec === null) {
    return fail("NOENT");
  }
  if (rec.tags.includes(tag)) {
    return { err: "", res: { action: "TAG", id: rid, inverse: null, reply: "OK " + rid + " " + rec.tags.length } };
  }
  if (rec.tags.length >= storeOps.MAX_TAGS) {
    return fail("CAP");
  }
  rec.tags.push(tag);
  const inv = { op: "RMTAG", id: rid, tag: tag };
  return { err: "", res: { action: "TAG", id: rid, inverse: inv, reply: "OK " + rid + " " + rec.tags.length } };
}

function mutUntag(store, tokens) {
  if (tokens.length !== 3) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  const tag = tokens[2];
  if (!parser.validTag(tag)) {
    return fail("TAG");
  }
  const rec = store.get(rid);
  if (rec === null) {
    return fail("NOENT");
  }
  const at = rec.tags.indexOf(tag);
  if (at < 0) {
    return fail("NOENT");
  }
  rec.tags.splice(at, 1);
  const inv = { op: "ADDTAG", id: rid, tag: tag };
  return { err: "", res: { action: "UNTAG", id: rid, inverse: inv, reply: "OK " + rid + " " + rec.tags.length } };
}

function mutStatus(store, tokens, target) {
  if (tokens.length !== 2) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  const rec = store.get(rid);
  if (rec === null) {
    return fail("NOENT");
  }
  if (rec.status === target) {
    return fail("STATE");
  }
  const old = rec.status;
  rec.status = target;
  const name = target === "resolved" ? "RESOLVE" : "REOPEN";
  const inv = { op: "STATUS", id: rid, status: old };
  return { err: "", res: { action: name, id: rid, inverse: inv, reply: "OK " + rid } };
}

function mutResolve(store, tokens) {
  return mutStatus(store, tokens, "resolved");
}

function mutReopen(store, tokens) {
  return mutStatus(store, tokens, "open");
}

function mutDel(store, tokens) {
  if (tokens.length !== 2) {
    return fail("ARG");
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return fail("ID");
  }
  const rec = store.drop(rid);
  if (rec === null) {
    return fail("NOENT");
  }
  const inv = { op: "RESTORE", id: rid, rec: storeOps.cloneRecord(rec) };
  return { err: "", res: { action: "DEL", id: rid, inverse: inv, reply: "OK " + rid } };
}

module.exports = {
  MAX_TS,
  mutAdd,
  mutUpdate,
  mutTag,
  mutUntag,
  mutResolve,
  mutReopen,
  mutDel,
};
