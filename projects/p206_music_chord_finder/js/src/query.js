"use strict";

const ranking = require("./ranking");
const parser = require("./parser");
const store = require("./store");

function cmdQuery(state, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const low = parser.parseIntStrict(args[2]);
  const high = parser.parseIntStrict(args[3]);
  if (low === null || high === null) {
    return "ERR TYPE";
  }
  if (!parser.inRange(low, 1, 2147483647) || !parser.inRange(high, low, 2147483647)) {
    return "ERR RANGE";
  }
  const wanted = args[1].toLowerCase();
  if (wanted !== "any" && parser.qualityIndex(wanted) < 0) {
    return "ERR QUALITY";
  }
  const song = store.findSong(state, songId);
  if (song === null) {
    return "ERR NO_SONG";
  }
  const lines = [];
  const rows = ranking.orderedChords(song);
  let index = 0;
  let count = 0;
  while (index < rows.length) {
    const row = rows[index];
    index += 1;
    if (row.position < low || row.position > high) {
      continue;
    }
    if (wanted !== "any" && row.chord.quality !== wanted) {
      continue;
    }
    lines.push("Q " + row.position + " " + row.start + " " + row.chord.root +
      " " + row.chord.quality + " " + row.chord.beats);
    count += 1;
  }
  lines.push("QEND " + count);
  return lines.join("\n");
}

module.exports = { cmdQuery };
