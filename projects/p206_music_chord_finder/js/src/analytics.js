"use strict";

const parser = require("./parser");
const store = require("./store");

function rootFrequencies(song) {
  const counts = {};
  for (let i = 0; i < song.chords.length; i += 1) {
    const root = song.chords[i].root;
    counts[root] = (counts[root] || 0) + 1;
  }
  return counts;
}

function mostCommonRoot(song) {
  const counts = rootFrequencies(song);
  const roots = Object.keys(counts).map(Number);
  roots.sort((a, b) => a - b);
  let bestRoot = -1;
  let bestCount = 0;
  for (let i = 0; i < roots.length; i += 1) {
    const root = roots[i];
    if (counts[root] > bestCount) {
      bestCount = counts[root];
      bestRoot = root;
    }
  }
  return bestRoot;
}

function qualityFamilies(song) {
  let major = 0;
  let minor = 0;
  for (let i = 0; i < song.chords.length; i += 1) {
    const quality = song.chords[i].quality;
    if (quality === "maj" || quality === "maj7") {
      major += 1;
    } else if (quality === "min" || quality === "min7") {
      minor += 1;
    }
  }
  return { major: major, minor: minor };
}

function cmdStats(state, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const songId = args[0];
  if (!parser.isIdentifier(songId)) {
    return "ERR ID";
  }
  const song = store.findSong(state, songId);
  if (song === null) {
    return "ERR NO_SONG";
  }
  const count = song.chords.length;
  const beats = store.totalBeats(song);
  const roots = store.distinctRootCount(song);
  const families = qualityFamilies(song);
  const meanBeats = count > 0 ? Math.floor(beats / count) : 0;
  const common = mostCommonRoot(song);
  return "STATS " + songId + " key=" + song.key + " tempo=" + song.tempo +
    " chords=" + count + " beats=" + beats + " roots=" + roots +
    " major=" + families.major + " minor=" + families.minor +
    " avg=" + meanBeats + " common=" + common;
}

module.exports = { rootFrequencies, mostCommonRoot, qualityFamilies, cmdStats };
