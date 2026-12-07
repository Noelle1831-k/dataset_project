"use strict";

const parser = require("./parser");

const PRIMARY_FIELDS = ["complexity", "duration", "layers", "degree"];

function scoreOf(store, scene, primary) {
  if (primary === "degree") {
    return store.degree(scene.sid);
  }
  if (primary === "duration") {
    return scene.duration;
  }
  if (primary === "layers") {
    return scene.layers;
  }
  return scene.complexity;
}

function rankScenes(store, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const [domainTok, countTok, primary] = args;
  let domain = null;
  if (domainTok !== "*") {
    domain = parser.normalizeDomain(domainTok);
    if (domain === null) {
      return "ERR BAD_DOMAIN";
    }
  }
  const [limit, err] = parser.intInRange(countTok, 1, 256);
  if (err !== null) {
    return "ERR " + err;
  }
  if (!PRIMARY_FIELDS.includes(primary)) {
    return "ERR BAD_FIELD";
  }
  const rows = [];
  for (const sid of store.ids()) {
    const scene = store.get(sid);
    if (domain !== null && scene.domain !== domain) {
      continue;
    }
    rows.push([scoreOf(store, scene, primary), sid]);
  }
  rows.sort((left, right) => {
    if (left[0] !== right[0]) {
      return right[0] - left[0];
    }
    return left[1] < right[1] ? -1 : 1;
  });
  const take = limit < rows.length ? limit : rows.length;
  const parts = [];
  for (let index = 0; index < take; index += 1) {
    const [score, sid] = rows[index];
    parts.push(sid + ":" + score);
  }
  if (take === 0) {
    return "OK RANK 0";
  }
  return "OK RANK " + take + " " + parts.join(" ");
}

module.exports = { scoreOf, rankScenes, PRIMARY_FIELDS };
