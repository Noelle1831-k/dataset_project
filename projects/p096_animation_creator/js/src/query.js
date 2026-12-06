"use strict";

const parser = require("./parser");
const analytics = require("./analytics");

function sampleSegment(first, second, frame) {
  const num = frame - first[0];
  const den = second[0] - first[0];
  const ease = first[3];
  let pnum = 0;
  let pden = 0;
  if (ease === 0) {
    pnum = num;
    pden = den;
  } else if (ease === 1) {
    pnum = num * num;
    pden = den * den;
  } else {
    pnum = den * den - (den - num) * (den - num);
    pden = den * den;
  }
  const dx = second[1] - first[1];
  const dy = second[2] - first[2];
  const x = first[1] + parser.truncDiv(dx * pnum, pden);
  const y = first[2] + parser.truncDiv(dy * pnum, pden);
  return [x, y];
}

function interpolate(track, frame) {
  const keys = track.frames;
  if (keys.length === 0) {
    return null;
  }
  const last = keys[keys.length - 1];
  if (frame <= keys[0][0]) {
    return [keys[0][1], keys[0][2]];
  }
  if (frame >= last[0]) {
    return [last[1], last[2]];
  }
  let i = 0;
  while (i + 1 < keys.length) {
    if (keys[i][0] <= frame && frame < keys[i + 1][0]) {
      return sampleSegment(keys[i], keys[i + 1], frame);
    }
    i += 1;
  }
  return [last[1], last[2]];
}

function cmdQuery(store, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  if (!parser.isDigitToken(args[0]) || !parser.isDigitToken(args[1])) {
    return "ERR TYPE";
  }
  const id = parser.parseId(args[0]);
  const frame = parser.parseFrame(args[1]);
  if (id === null) {
    return "ERR ID";
  }
  if (frame === null) {
    return "ERR FRAME";
  }
  const track = store.find(id);
  if (track === null) {
    return "ERR NOTFOUND";
  }
  const spot = interpolate(track, frame);
  if (spot === null) {
    return "ERR NOKEY";
  }
  return "POS " + id + " " + frame + " " + spot[0] + " " + spot[1];
}

function cmdList(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const want = args[0];
  if (want !== "-" && parser.kindCode(want) < 0) {
    return "ERR KIND";
  }
  const picked = [];
  for (const track of store.tracks) {
    if (want === "-" || track.kind === want) {
      picked.push(track);
    }
  }
  picked.sort((a, b) => {
    if (a.name < b.name) {
      return -1;
    }
    if (a.name > b.name) {
      return 1;
    }
    return a.id - b.id;
  });
  const lines = ["LIST " + want + " " + picked.length];
  for (const track of picked) {
    lines.push("T " + track.id + " " + track.name + " " + track.kind + " " +
      track.keyCount() + " " + analytics.trackMotion(track));
  }
  return lines.join("\n");
}

module.exports = { sampleSegment, interpolate, cmdQuery, cmdList };
