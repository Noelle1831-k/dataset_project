"use strict";

const parser = require("./parser");
const storeModule = require("./store");

function cmdDef(store, undo, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  if (!parser.isDigitToken(args[0])) {
    return "ERR TYPE";
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return "ERR ID";
  }
  if (!parser.validName(args[1])) {
    return "ERR NAME";
  }
  if (parser.kindCode(args[2]) < 0) {
    return "ERR KIND";
  }
  if (store.find(id) !== null) {
    return "ERR DUP";
  }
  const track = new storeModule.Track(id, args[1], args[2]);
  if (!store.add(track)) {
    return "ERR FULL";
  }
  undo.record({ op: "def", id: id });
  return "OK DEF " + id;
}

function cmdKey(store, undo, args) {
  if (args.length !== 5) {
    return "ERR ARG";
  }
  for (let i = 0; i < 4; i += 1) {
    if (!parser.isDigitToken(args[i])) {
      return "ERR TYPE";
    }
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return "ERR ID";
  }
  const frame = parser.parseFrame(args[1]);
  if (frame === null) {
    return "ERR FRAME";
  }
  const x = parser.parseCoord(args[2]);
  const y = parser.parseCoord(args[3]);
  if (x === null || y === null) {
    return "ERR RANGE";
  }
  const ease = parser.easeCode(args[4]);
  if (ease < 0) {
    return "ERR EASE";
  }
  const track = store.find(id);
  if (track === null) {
    return "ERR NOTFOUND";
  }
  const count = track.keyCount();
  if (count >= storeModule.MAX_KEYS) {
    return "ERR FULL";
  }
  if (!storeModule.insertKey(track, frame, x, y, ease)) {
    return "ERR FRAME";
  }
  undo.record({ op: "key", id: id, frame: frame });
  return "OK KEY " + id + " " + frame + " " + (count + 1);
}

function cmdDel(store, undo, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  if (!parser.isDigitToken(args[0])) {
    return "ERR TYPE";
  }
  const id = parser.parseId(args[0]);
  if (id === null) {
    return "ERR ID";
  }
  const index = store.findIndex(id);
  if (index < 0) {
    return "ERR NOTFOUND";
  }
  const track = store.removeAt(index);
  undo.record({ op: "del", track: track });
  return "OK DEL " + id + " " + track.keyCount();
}

module.exports = { cmdDef, cmdKey, cmdDel };
