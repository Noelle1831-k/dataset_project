"use strict";

const pr = require("./parser");

function parseMetric(token, low, high) {
  const value = pr.parseInteger(token);
  if (value === null) {
    throw new pr.CmdError("ARG");
  }
  if (value < low || value > high) {
    throw new pr.CmdError("RANGE");
  }
  return value;
}

function buildRecord(args) {
  pr.arity(args, 6);
  const id = args[0];
  const name = args[1];
  const kind = args[2];
  if (!pr.validId(id)) {
    throw new pr.CmdError("ID");
  }
  if (!pr.validName(name)) {
    throw new pr.CmdError("NAME");
  }
  if (!pr.validKind(kind)) {
    throw new pr.CmdError("KIND");
  }
  const dur = parseMetric(args[3], 0, pr.DUR_MAX);
  const size = parseMetric(args[4], 0, pr.SIZE_MAX);
  const date = parseMetric(args[5], pr.DATE_MIN, pr.DATE_MAX);
  return { id: id, name: name, kind: kind, dur: dur, size: size, date: date };
}

function addMedia(store, args) {
  const rec = buildRecord(args);
  if (store.find(rec.id) !== null) {
    throw new pr.CmdError("DUP");
  }
  if (store.nameOwner(rec.name) !== null) {
    throw new pr.CmdError("DUP");
  }
  store.insert(rec);
  return "OK ADD " + rec.id + " " + store.count();
}

function fieldValue(field, token) {
  if (field === "name") {
    if (!pr.validName(token)) {
      throw new pr.CmdError("NAME");
    }
    return token;
  }
  if (field === "kind") {
    if (!pr.validKind(token)) {
      throw new pr.CmdError("KIND");
    }
    return token;
  }
  if (field === "dur") {
    return parseMetric(token, 0, pr.DUR_MAX);
  }
  if (field === "size") {
    return parseMetric(token, 0, pr.SIZE_MAX);
  }
  return parseMetric(token, pr.DATE_MIN, pr.DATE_MAX);
}

function updateMedia(store, args) {
  pr.arity(args, 3);
  const id = args[0];
  const field = args[1];
  const rec = store.find(id);
  if (rec === null) {
    throw new pr.CmdError("NOID");
  }
  if (!pr.validField(field)) {
    throw new pr.CmdError("FIELD");
  }
  const value = fieldValue(field, args[2]);
  if (field === "name" && store.nameOwner(value, id) !== null) {
    throw new pr.CmdError("DUP");
  }
  rec[field] = value;
  return "OK UPD " + id + " " + store.count();
}

function deleteMedia(store, args) {
  pr.arity(args, 1);
  const removed = store.remove(args[0]);
  if (removed === null) {
    throw new pr.CmdError("NOID");
  }
  return "OK DEL " + args[0] + " " + store.count();
}

function splitName(name) {
  const cut = name.lastIndexOf(".");
  if (cut <= 0) {
    return [name, ""];
  }
  return [name.slice(0, cut), name.slice(cut)];
}

function planRename(store, args) {
  pr.arity(args, 5);
  const prefix = pr.decodeOptional(args[0]);
  const suffix = pr.decodeOptional(args[1]);
  const parts = [prefix, suffix];
  for (let i = 0; i < parts.length; i++) {
    const part = parts[i];
    if (part.length > 12) {
      throw new pr.CmdError("RANGE");
    }
    for (let j = 0; j < part.length; j++) {
      if (pr.ID_CHARS.indexOf(part[j]) < 0) {
        throw new pr.CmdError("ID");
      }
    }
  }
  const start = pr.parseInteger(args[2]);
  const step = pr.parseInteger(args[3]);
  if (start === null || step === null) {
    throw new pr.CmdError("ARG");
  }
  if (start < 0 || start > 100000 || step < 1 || step > 1000) {
    throw new pr.CmdError("RANGE");
  }
  const kind = args[4];
  if (kind !== "ALL" && !pr.validKind(kind)) {
    throw new pr.CmdError("KIND");
  }
  const matches = store.byKind(kind);
  const matchedIds = new Set();
  for (let i = 0; i < matches.length; i++) {
    matchedIds.add(matches[i].id);
  }
  const plan = [];
  const seen = new Set();
  for (let pos = 0; pos < matches.length; pos++) {
    const rec = matches[pos];
    const split = splitName(rec.name);
    const fresh = prefix + split[0] + "_" + (start + pos * step) + suffix + split[1];
    if (fresh.length > pr.NAME_MAX) {
      throw new pr.CmdError("RANGE");
    }
    const owner = store.nameOwner(fresh);
    if (owner !== null && !matchedIds.has(owner)) {
      throw new pr.CmdError("CONFLICT " + fresh);
    }
    if (seen.has(fresh)) {
      throw new pr.CmdError("CONFLICT " + fresh);
    }
    seen.add(fresh);
    plan.push({ id: rec.id, name: fresh });
  }
  return { plan: plan, start: start, step: step };
}

function applyRename(store, args) {
  const built = planRename(store, args);
  for (let i = 0; i < built.plan.length; i++) {
    const rec = store.find(built.plan[i].id);
    rec.name = built.plan[i].name;
  }
  let last = -1;
  if (built.plan.length > 0) {
    last = built.start + (built.plan.length - 1) * built.step;
  }
  return "OK RENAME " + built.plan.length + " " + last;
}

module.exports = {
  parseMetric, buildRecord, addMedia, fieldValue, updateMedia,
  deleteMedia, splitName, planRename, applyRename,
};
