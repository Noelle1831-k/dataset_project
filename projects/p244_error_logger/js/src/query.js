"use strict";

const parser = require("./parser");

function cmdGet(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const rid = parser.parsePosId(tokens[1]);
  if (rid === null) {
    return ["ERR ID"];
  }
  const rec = store.get(rid);
  if (rec === null) {
    return ["ERR NOENT"];
  }
  const tags = rec.tags.length === 0 ? "-" : rec.tags.join(",");
  let line = "ID " + rid + " " + rec.project + " " + rec.module;
  line += " " + rec.sev + " " + rec.ts + " " + rec.status;
  line += " " + rec.tags.length + " " + tags + " " + rec.msg;
  return [line];
}

function cmdQuery(store, tokens) {
  if (tokens.length !== 5) {
    return ["ERR ARG"];
  }
  const project = tokens[1];
  const sev = tokens[2];
  const status = tokens[3];
  const tag = tokens[4];
  if (project !== "*" && !parser.validSlug(project, 32)) {
    return ["ERR PROJ"];
  }
  if (sev !== "*" && parser.severityWeight(sev) < 1) {
    return ["ERR SEV"];
  }
  if (status !== "*" && !parser.validStatus(status)) {
    return ["ERR STATE"];
  }
  if (tag !== "*" && !parser.validTag(tag)) {
    return ["ERR TAG"];
  }
  const ids = store.filterIds(project, sev, status, tag);
  const lines = ["COUNT " + ids.length];
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    lines.push(ids[i] + " " + rec.sev + " " + rec.ts + " " + rec.status);
  }
  return lines;
}

function matchRecord(rec, project, sev, status) {
  if (project !== "*" && rec.project !== project) {
    return false;
  }
  if (sev !== "*" && rec.sev !== sev) {
    return false;
  }
  if (status !== "*" && rec.status !== status) {
    return false;
  }
  return true;
}

function scanOpen(store, project) {
  const out = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    if (rec.status !== "open") {
      continue;
    }
    if (!matchRecord(rec, project, "*", "*")) {
      continue;
    }
    out.push(ids[i]);
  }
  return out;
}

module.exports = { cmdGet, cmdQuery, matchRecord, scanOpen };
