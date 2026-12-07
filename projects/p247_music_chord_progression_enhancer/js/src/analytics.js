"use strict";

// Aggregate harmony metrics: tension, cadence, score and global STATS.

const parser = require("./parser");
const query = require("./query");

const CADENCE_AUTHENTIC = 100;
const CADENCE_PLAGAL = 60;
const CADENCE_DECEPTIVE = 35;

function cadenceBonus(chords) {
  if (chords.length < 2) {
    return 0;
  }
  const prev = chords[chords.length - 2].deg;
  const last = chords[chords.length - 1].deg;
  if (prev === 4 && last === 0) {
    return CADENCE_AUTHENTIC;
  }
  if (prev === 3 && last === 0) {
    return CADENCE_PLAGAL;
  }
  if (prev === 4 && last === 5) {
    return CADENCE_DECEPTIVE;
  }
  return 0;
}

function uniqueDegrees(chords) {
  const seen = {};
  let count = 0;
  for (let i = 0; i < chords.length; i += 1) {
    const deg = chords[i].deg;
    if (!Object.prototype.hasOwnProperty.call(seen, deg)) {
      seen[deg] = true;
      count += 1;
    }
  }
  return count;
}

function funcCounts(chords) {
  const counts = [0, 0, 0];
  for (let i = 0; i < chords.length; i += 1) {
    const tag = query.funcClass(chords[i].deg);
    if (tag === "TONIC") {
      counts[0] += 1;
    } else if (tag === "SUBDOMINANT") {
      counts[1] += 1;
    } else {
      counts[2] += 1;
    }
  }
  return counts;
}

function progressionScore(prog) {
  const chords = prog.chords;
  const tension = query.progressionTension(prog);
  const bonus = cadenceBonus(chords);
  const uniq = uniqueDegrees(chords);
  const length = chords.length;
  const capped = length < 8 ? length : 8;
  return 500 + bonus + uniq * 12 + capped * 8 - Math.floor(tension / 2);
}

function opAnalyze(store, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const pid = args[0];
  if (!parser.validId(pid)) {
    return ["ERR ID"];
  }
  const prog = store.get(pid);
  if (prog === null) {
    return ["ERR NO_PROGRESSION"];
  }
  const chords = prog.chords;
  const counts = funcCounts(chords);
  let head = "ANALYZE " + pid + " " + prog.key + " " + prog.mode;
  head += " " + String(chords.length) + " " + String(query.progressionTension(prog));
  head += " " + String(cadenceBonus(chords)) + " " + String(uniqueDegrees(chords));
  head += " " + String(progressionScore(prog));
  return [
    head,
    "FUNC TONIC " + String(counts[0]),
    "FUNC SUBDOMINANT " + String(counts[1]),
    "FUNC DOMINANT " + String(counts[2]),
  ];
}

function opStats(store, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const progs = store.count();
  const chords = store.totalChords();
  const longest = store.longest();
  const avg = progs === 0 ? 0 : Math.floor(chords / progs);
  let authentic = 0;
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    if (cadenceBonus(store.get(ids[i]).chords) === CADENCE_AUTHENTIC) {
      authentic += 1;
    }
  }
  return ["STATS " + String(progs) + " " + String(chords) + " " + String(avg) + " " + String(longest) + " " + String(authentic)];
}

module.exports = {
  CADENCE_AUTHENTIC: CADENCE_AUTHENTIC,
  CADENCE_PLAGAL: CADENCE_PLAGAL,
  CADENCE_DECEPTIVE: CADENCE_DECEPTIVE,
  cadenceBonus: cadenceBonus,
  uniqueDegrees: uniqueDegrees,
  funcCounts: funcCounts,
  progressionScore: progressionScore,
  opAnalyze: opAnalyze,
  opStats: opStats,
};
