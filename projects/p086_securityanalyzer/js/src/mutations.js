"use strict";

const { isId, parseBounded } = require("./parser");
const { Asset, Vuln } = require("./store");

function cmdAsset(store, hist, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const aid = args[0];
  const name = args[1];
  if (!isId(aid) || !isId(name)) {
    return "ERR ARG";
  }
  const tier = parseBounded(args[2], 1, 5);
  if (tier === null) {
    return "ERR ARG";
  }
  if (store.asset(aid) !== undefined) {
    return "ERR EXISTS";
  }
  store.addAsset(new Asset(aid, name, tier));
  hist.push("ASSET", aid);
  return `OK ASSET ${aid}`;
}

function cmdVuln(store, hist, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const vid = args[0];
  const aid = args[1];
  if (!isId(vid) || !isId(aid)) {
    return "ERR ARG";
  }
  const severity = parseBounded(args[2], 1, 4);
  if (severity === null) {
    return "ERR ARG";
  }
  const scoreBp = parseBounded(args[3], 0, 10000);
  if (scoreBp === null) {
    return "ERR ARG";
  }
  if (store.vuln(vid) !== undefined) {
    return "ERR EXISTS";
  }
  if (store.asset(aid) === undefined) {
    return "ERR NOT_FOUND";
  }
  store.addVuln(new Vuln(vid, aid, severity, scoreBp));
  hist.push("VULN", vid);
  return `OK VULN ${vid}`;
}

function cmdPatch(store, hist, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const vid = args[0];
  if (!isId(vid)) {
    return "ERR ARG";
  }
  const vuln = store.vuln(vid);
  if (vuln === undefined) {
    return "ERR NOT_FOUND";
  }
  if (vuln.patched === 1) {
    return "ERR ALREADY_PATCHED";
  }
  vuln.patched = 1;
  hist.push("PATCH", vid);
  return `OK PATCH ${vid}`;
}

module.exports = { cmdAsset, cmdVuln, cmdPatch };
