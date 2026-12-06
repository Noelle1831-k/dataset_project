"use strict";

const analytics = require("./analytics");
const parser = require("./parser");
const { Snapshot, Volume } = require("./store");

function capture(vol, kind, items, explicit) {
  const ratio = analytics.appliedRatio(vol);
  const logical = items;
  const stored = analytics.storedBytes(logical, ratio);
  const parent = vol.snaps.length - 1;
  const sid = vol.snaps.length + 1;
  const origin = explicit ? "SNAP" : "BACKUP";
  const snap = new Snapshot(sid, kind, items, logical, stored, parent, origin);
  vol.snaps.push(snap);
  return snap;
}

function createVolume(vault, history, tokens) {
  if (tokens.length !== 4) {
    return [parser.ERR_ARGS];
  }
  const name = tokens[1];
  if (!parser.validName(name)) {
    return [parser.ERR_RANGE];
  }
  const size = parser.validInt(tokens[2]);
  if (!parser.inSizeRange(size)) {
    return [parser.ERR_RANGE];
  }
  const comp = parser.validInt(tokens[3]);
  if (comp === null || (comp !== 0 && comp !== 1)) {
    return [parser.ERR_RANGE];
  }
  if (vault.findName(name) !== null) {
    return [parser.ERR_DUP];
  }
  const vid = vault.allocVid();
  const vol = new Volume(vid, name, size, comp);
  vault.volumes.set(vid, vol);
  history.record(["CREATE", vid]);
  const gain = analytics.compressionGain(size, vol.ratio());
  return [
    "CREATE " +
      vid +
      " name=" +
      name +
      " size=" +
      size +
      " comp=" +
      comp +
      " gain=" +
      gain,
  ];
}

function takeBackup(vault, history, tokens) {
  if (tokens.length !== 3) {
    return [parser.ERR_ARGS];
  }
  const vid = tokens[1];
  const vol = vault.find(vid);
  if (vol === null) {
    return [parser.ERR_NOTFOUND];
  }
  const items = parser.validInt(tokens[2]);
  if (items === null || items > parser.MAX_ITEMS) {
    return [parser.ERR_RANGE];
  }
  let kind = "incr";
  if (vol.snaps.length === 0) {
    kind = "full";
  }
  const snap = capture(vol, kind, items, false);
  history.record(["BACKUP", vid, snap.sid]);
  return [
    "BACKUP " +
      vid +
      " S" +
      snap.sid +
      " kind=" +
      kind +
      " stored=" +
      snap.stored +
      " saving=" +
      snap.savings(),
  ];
}

function explicitSnap(vault, history, tokens) {
  if (tokens.length !== 4) {
    return [parser.ERR_ARGS];
  }
  const vid = tokens[1];
  const vol = vault.find(vid);
  if (vol === null) {
    return [parser.ERR_NOTFOUND];
  }
  const kind = tokens[2].toLowerCase();
  if (kind !== "full" && kind !== "incr") {
    return [parser.ERR_KIND];
  }
  const items = parser.validInt(tokens[3]);
  if (items === null || items > parser.MAX_ITEMS) {
    return [parser.ERR_RANGE];
  }
  if (kind === "incr" && !vol.hasFull()) {
    return [parser.ERR_STATE];
  }
  const snap = capture(vol, kind, items, true);
  history.record(["SNAP", vid, snap.sid, kind, items]);
  return [
    "SNAP " +
      vid +
      " S" +
      snap.sid +
      " kind=" +
      kind +
      " stored=" +
      snap.stored +
      " saving=" +
      snap.savings(),
  ];
}

module.exports = { capture, createVolume, takeBackup, explicitSnap };
