"use strict";

const domain = require("./domain");
const {
  createError,
  parseBeats,
  parseQuality,
  parseRoot,
} = require("./lexer");

function createOperationEngine(registry, journal) {
  journal.reset(registry.snapshot());

  function commit(lines) {
    journal.commit(registry.snapshot());
    return lines;
  }

  function define(cid, root, quality, beats) {
    if (registry.has(cid)) {
      throw createError("ERR DUP_ID");
    }
    const chord = registry.add(cid, root, quality, beats);
    return commit([`OK DEFINE ${cid} ${domain.chordScore(chord, null)}`]);
  }

  function update(cid, field, rawValue) {
    if (!registry.has(cid)) {
      throw createError("ERR NOT_FOUND");
    }
    if (field !== "root" && field !== "quality" && field !== "beats") {
      throw createError("ERR BAD_FIELD");
    }
    let value = rawValue;
    if (field === "root") {
      value = parseRoot(rawValue);
    } else if (field === "quality") {
      value = parseQuality(rawValue);
    } else {
      value = parseBeats(rawValue);
    }
    const chord = registry.update(cid, field, value);
    const previous = registry.previousRoot(cid);
    return commit([`OK UPDATE ${cid} ${domain.chordScore(chord, previous)}`]);
  }

  function remove(cid) {
    if (!registry.has(cid)) {
      throw createError("ERR NOT_FOUND");
    }
    registry.remove(cid);
    return commit([`OK REMOVE ${cid} ${registry.count()}`]);
  }

  function rollback(steps) {
    const count = journal.rollback(registry, steps);
    if (count === null) {
      throw createError("ERR ROLLBACK_RANGE");
    }
    return [`OK ROLLBACK ${steps} ${count}`];
  }

  function suggest(cid) {
    const chord = registry.get(cid);
    if (chord === undefined) {
      throw createError("ERR NOT_FOUND");
    }
    const extension = domain.EXTENSION[chord.quality];
    const extScore = domain.TENSION[extension] + chord.beats * 5 + 25;
    const nextRoot = domain.ROOTS[(domain.rootIndex(chord.root) + 4) % 7];
    let subQuality = "sus4";
    if (chord.quality === "maj") {
      subQuality = "min";
    } else if (chord.quality === "min") {
      subQuality = "maj";
    }
    const subScore = domain.TENSION[subQuality] + chord.beats * 5 + 40;
    const inversion = (domain.rootIndex(chord.root) + chord.beats) % 3;
    const invScore = 60 + inversion * 15 + Math.floor(domain.TENSION[chord.quality] / 2);
    return [
      `SUGGEST ${cid} EXT ${extension} ${extScore}`,
      `SUGGEST ${cid} SUB ${nextRoot} ${subQuality} ${subScore}`,
      `SUGGEST ${cid} INV ${inversion} ${invScore}`,
    ];
  }

  return { define, update, remove, rollback, suggest };
}

module.exports = { createOperationEngine };
