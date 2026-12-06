"use strict";

const parser = require("./parser");

function add(store, history, argv) {
  if (argv.length !== 5) {
    return ["ERR ARGC"];
  }
  const wid = argv[0];
  const medium = argv[1];
  const culture = argv[2];
  if (!parser.isWord(wid, 24)) {
    return ["ERR ID"];
  }
  if (!parser.isMedium(medium)) {
    return ["ERR MEDIUM"];
  }
  if (!parser.isWord(culture, 32)) {
    return ["ERR CULTURE"];
  }
  const year = parser.parseInteger(argv[3]);
  if (!year.ok || !parser.validYear(year.value)) {
    return ["ERR YEAR"];
  }
  const score = parser.parseInteger(argv[4]);
  if (!score.ok || !parser.validScore(score.value)) {
    return ["ERR SCORE"];
  }
  if (store.has(wid)) {
    return ["ERR DUP_ID"];
  }
  const rec = { id: wid, medium: medium, culture: culture, year: year.value, score: score.value };
  store.put(rec);
  history.record({ op: "ADD", id: wid });
  return ["OK ADD " + wid + " " + store.size()];
}

function update(store, history, argv) {
  if (argv.length !== 2) {
    return ["ERR ARGC"];
  }
  const wid = argv[0];
  if (!parser.isWord(wid, 24)) {
    return ["ERR ID"];
  }
  const score = parser.parseInteger(argv[1]);
  if (!score.ok || !parser.validScore(score.value)) {
    return ["ERR SCORE"];
  }
  const rec = store.get(wid);
  if (rec === undefined) {
    return ["ERR NO_ID"];
  }
  const old = rec.score;
  rec.score = score.value;
  history.record({ op: "UPDATE", id: wid, old: old });
  return ["OK UPDATE " + wid + " " + old + " " + score.value];
}

function remove(store, history, argv) {
  if (argv.length !== 1) {
    return ["ERR ARGC"];
  }
  const wid = argv[0];
  if (!parser.isWord(wid, 24)) {
    return ["ERR ID"];
  }
  const rec = store.get(wid);
  if (rec === undefined) {
    return ["ERR NO_ID"];
  }
  const score = rec.score;
  store.remove(wid);
  history.record({ op: "DEL", id: wid, rec: rec });
  return ["OK DEL " + wid + " " + score];
}

module.exports = { add, update, remove };
