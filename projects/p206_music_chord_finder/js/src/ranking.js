"use strict";

const parser = require("./parser");
const store = require("./store");

const TEMPLATES = {
  maj: [0, 4, 7],
  min: [0, 3, 7],
  dim: [0, 3, 6],
  aug: [0, 4, 8],
  sus4: [0, 5, 7],
  dom7: [0, 4, 7, 10],
  min7: [0, 3, 7, 10],
  maj7: [0, 4, 7, 11],
};

function scoreCandidate(root, quality, pitches, key) {
  const template = TEMPLATES[quality];
  const tones = [];
  for (let i = 0; i < template.length; i += 1) {
    tones.push((root + template[i]) % 12);
  }
  let matched = 0;
  for (let i = 0; i < pitches.length; i += 1) {
    if (tones.indexOf(pitches[i]) >= 0) {
      matched += 1;
    }
  }
  const missing = tones.length - matched;
  const extra = pitches.length - matched;
  let score = matched * 100 - missing * 35 - extra * 20;
  if (root === key) {
    score += 30;
  } else if (root === (key + 7) % 12) {
    score += 12;
  }
  return {
    root: root,
    quality: quality,
    score: score,
    matched: matched,
    missing: missing,
  };
}

function rankCandidates(pitches, key) {
  const rows = [];
  for (let root = 0; root < 12; root += 1) {
    for (let q = 0; q < parser.QUALITIES.length; q += 1) {
      const quality = parser.QUALITIES[q];
      rows.push(scoreCandidate(root, quality, pitches, key));
    }
  }
  rows.sort((a, b) => {
    return b.score - a.score ||
      a.missing - b.missing ||
      Math.abs(a.root - key) - Math.abs(b.root - key) ||
      a.root - b.root ||
      parser.qualityIndex(a.quality) - parser.qualityIndex(b.quality);
  });
  return rows;
}

function orderedChords(song) {
  const rows = [];
  for (let i = 0; i < song.chords.length; i += 1) {
    const position = i + 1;
    rows.push({
      position: position,
      start: store.chordStart(song, position),
      chord: song.chords[i],
    });
  }
  rows.sort((a, b) => {
    return a.start - b.start ||
      a.chord.root - b.chord.root ||
      parser.qualityIndex(a.chord.quality) - parser.qualityIndex(b.chord.quality) ||
      a.position - b.position;
  });
  return rows;
}

function cmdDetect(state, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const pitches = parser.parsePitchClasses(args[1]);
  if (pitches === null) {
    return "ERR PCS";
  }
  const song = store.findSong(state, songId);
  if (song === null) {
    return "ERR NO_SONG";
  }
  const rows = rankCandidates(pitches, song.key);
  const lines = [];
  for (let i = 0; i < 3; i += 1) {
    const row = rows[i];
    const label = i === 0 ? "BEST" : "ALT";
    lines.push(label + " " + row.root + " " + row.quality + " " +
      row.score + " " + row.matched);
  }
  lines.push("DETECT_END");
  return lines.join("\n");
}

module.exports = { TEMPLATES, scoreCandidate, rankCandidates, orderedChords, cmdDetect };
