"use strict";

const parser = require("./parser");

function sceneMatches(scene, domain, low, high, tag) {
  if (domain !== null && scene.domain !== domain) {
    return false;
  }
  if (scene.duration < low || scene.duration > high) {
    return false;
  }
  if (tag !== null && !scene.tags.includes(tag)) {
    return false;
  }
  return true;
}

function queryScenes(store, args) {
  if (args.length !== 4) {
    return "ERR BAD_ARGS";
  }
  const [domainTok, lowTok, highTok, tagTok] = args;
  let domain = null;
  if (domainTok !== "*") {
    domain = parser.normalizeDomain(domainTok);
    if (domain === null) {
      return "ERR BAD_DOMAIN";
    }
  }
  const low = parser.parseInteger(lowTok);
  if (low === null) {
    return "ERR BAD_NUM";
  }
  const high = parser.parseInteger(highTok);
  if (high === null) {
    return "ERR BAD_NUM";
  }
  if (low > high) {
    return "ERR BAD_RANGE";
  }
  let tag = null;
  if (tagTok === "-") {
    tag = null;
  } else if (parser.isWord(tagTok, parser.ID_MAX_LEN)) {
    tag = tagTok;
  } else {
    return "ERR BAD_TAGS";
  }
  const hits = [];
  for (const sid of store.ids()) {
    const scene = store.get(sid);
    if (sceneMatches(scene, domain, low, high, tag)) {
      hits.push(sid);
    }
  }
  if (hits.length === 0) {
    return "OK QUERY 0";
  }
  return "OK QUERY " + hits.length + " " + hits.join(" ");
}

module.exports = { sceneMatches, queryScenes };
