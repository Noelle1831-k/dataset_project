"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const ranking = require("./ranking");

function listSnapshots(vault, tokens) {
  if (tokens.length !== 3) {
    return [parser.ERR_ARGS];
  }
  const vid = tokens[1];
  const vol = vault.find(vid);
  if (vol === null) {
    return [parser.ERR_NOTFOUND];
  }
  const limit = parser.validInt(tokens[2]);
  const cap = parser.clampLimit(limit);
  if (cap === null) {
    return [parser.ERR_RANGE];
  }
  const sums = vol.totals();
  const lines = [
    "LIST " +
      vid +
      " n=" +
      vol.snaps.length +
      " total=" +
      sums.logical +
      " stored=" +
      sums.stored,
  ];
  const shown = ranking.selectRecent(vol, cap);
  for (let i = 0; i < shown.length; i += 1) {
    const snap = shown[i];
    lines.push(
      "  S" +
        snap.sid +
        " kind=" +
        snap.kind +
        " label=" +
        snap.label() +
        " stored=" +
        snap.stored +
        " saving=" +
        snap.savings()
    );
  }
  if (shown.length < vol.snaps.length) {
    lines.push("  ... " + (vol.snaps.length - shown.length) + " more");
  }
  return lines;
}

function restoreSimulation(vault, tokens) {
  if (tokens.length !== 3) {
    return [parser.ERR_ARGS];
  }
  const vid = tokens[1];
  const vol = vault.find(vid);
  if (vol === null) {
    return [parser.ERR_NOTFOUND];
  }
  const sid = parser.validInt(tokens[2]);
  if (sid === null || sid < 1 || sid > vol.snaps.length) {
    return [parser.ERR_SNAP];
  }
  const snap = vol.snaps[sid - 1];
  const cost = analytics.restoreCost(vol.snaps, sid);
  const ck = analytics.checksum(cost, snap.logical);
  let ok = 0;
  if (snap.stored > 0 || snap.kind === "full") {
    ok = 1;
  }
  return [
    "RESTORE " +
      vid +
      " S" +
      sid +
      " cost=" +
      cost +
      " kind=" +
      snap.kind +
      " ok=" +
      ok +
      " ck=" +
      ck,
  ];
}

module.exports = { listSnapshots, restoreSimulation };
