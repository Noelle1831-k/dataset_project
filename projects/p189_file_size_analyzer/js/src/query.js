"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function cmdGet(store, args) {
  if (args.length < 1) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 1) {
    return ["ERR BAD_ARG"];
  }
  const fid = args[0];
  if (!parser.validId(fid)) {
    return ["ERR BAD_ARG"];
  }
  const record = store.get(fid);
  if (record === null) {
    return ["ERR NO_ID"];
  }
  return ["OK " + record.id + " " + record.size + " " + record.path];
}

function cmdList(store, args) {
  if (args.length < 2) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 2) {
    return ["ERR BAD_ARG"];
  }
  const low = parser.parseSize(args[0]);
  const high = parser.parseSize(args[1]);
  if (low === null || high === null) {
    return ["ERR BAD_ARG"];
  }
  if (low > high) {
    return ["ERR BAD_RANGE"];
  }
  const matched = [];
  for (const record of store.allRecords()) {
    if (record.size >= low && record.size <= high) {
      matched.push(record);
    }
  }
  const ordered = ranking.sortRecords(matched);
  const lines = ["OK " + ordered.length];
  for (const record of ordered) {
    lines.push(record.id + " " + record.size + " " + record.path);
  }
  return lines;
}

function cmdTop(store, args) {
  if (args.length < 1) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 1) {
    return ["ERR BAD_ARG"];
  }
  const limit = parser.parseCount(args[0]);
  if (limit === null) {
    return ["ERR BAD_ARG"];
  }
  return ranking.topLines(store, limit);
}

module.exports = { cmdGet, cmdList, cmdTop };
