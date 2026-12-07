"use strict";

const ps = require("./parser");

function byText(a, b) {
  if (a === b) {
    return 0;
  }
  return a < b ? -1 : 1;
}

function handleReview(store, tokens) {
  if (!ps.expect(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const fid = tokens[1];
  if (!ps.validId(fid)) {
    return "ERR ARG";
  }
  const item = store.code(fid);
  if (item === undefined) {
    return "ERR NOTFOUND";
  }
  const pool = [];
  for (const dev of store.devs.values()) {
    if (dev.did === item.owner) {
      continue;
    }
    if (item.lock !== null && dev.did === item.lock) {
      continue;
    }
    pool.push({ did: dev.did, skill: dev.skill, load: store.lockLoad(dev.did) });
  }
  pool.sort((a, b) => {
    if (a.skill !== b.skill) {
      return b.skill - a.skill;
    }
    if (a.load !== b.load) {
      return a.load - b.load;
    }
    return byText(a.did, b.did);
  });
  if (pool.length === 0) {
    return "ERR NOCAND";
  }
  const first = pool[0].did;
  const second = pool.length > 1 ? pool[1].did : "-";
  return "REVIEW " + fid + " " + first + " " + second;
}

function handleTop(store, tokens) {
  if (!ps.expect(tokens, 2)) {
    return "ERR SYNTAX";
  }
  const limit = ps.inRange(tokens[1], 1, 50);
  if (limit === null) {
    return "ERR ARG";
  }
  const ranked = Array.from(store.devs.values());
  ranked.sort((a, b) => {
    if (a.commits !== b.commits) {
      return b.commits - a.commits;
    }
    if (a.linesChanged !== b.linesChanged) {
      return b.linesChanged - a.linesChanged;
    }
    return byText(a.did, b.did);
  });
  const shown = ranked.slice(0, limit);
  const lines = ["TOP " + shown.length];
  let rank = 0;
  for (const dev of shown) {
    rank += 1;
    lines.push("T " + rank + " " + dev.did + " " + dev.commits + " " + dev.linesChanged + " " + dev.skill);
  }
  return lines.join("\n");
}

module.exports = { handleReview, handleTop };
