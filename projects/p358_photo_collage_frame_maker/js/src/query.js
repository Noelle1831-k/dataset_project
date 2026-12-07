"use strict";

const store = require("./store");

function comparePlaces(a, b) {
  if (a.y !== b.y) {
    return a.y - b.y;
  }
  if (a.x !== b.x) {
    return a.x - b.x;
  }
  return a.pid - b.pid;
}

function formatPlace(state, place) {
  const border = store.borderOf(state, place.fid);
  const area = store.areaOf(place);
  const matte = store.matteOf(place, border);
  return "P " + place.pid + " " + place.iid + " " + place.fid + " " + place.x + " " +
    place.y + " " + place.w + " " + place.h + " " + area + " " + matte;
}

function cmdList(state, args) {
  if (args.length !== 0) {
    return "ERR E_ARGS";
  }
  if (!state.hasCanvas()) {
    return "ERR E_NO_CANVAS";
  }
  const ordered = Array.from(state.places.values()).sort(comparePlaces);
  const lines = ["LIST " + ordered.length];
  let index = 0;
  while (index < ordered.length) {
    lines.push(formatPlace(state, ordered[index]));
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { cmdList, comparePlaces, formatPlace };
