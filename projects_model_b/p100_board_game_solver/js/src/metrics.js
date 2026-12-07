"use strict";

const { parseWord, rejectKeys } = require("./lexer");

function median(values) {
  // The lower median avoids fractional arithmetic entirely.
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function boardReport(engine) {
  const units = engine.registry.ordered();
  const powers = [];
  let total = 0;
  let claimed = 0;
  for (const unit of units) {
    powers.push(unit.power);
    total += unit.power;
    if (unit.claimed) {
      claimed += 1;
    }
  }
  const count = units.length;
  const average = count > 0 ? Math.floor(total / count) : 0;
  let maximum = 0;
  if (powers.length > 0) {
    maximum = powers.reduce((best, value) => (value > best ? value : best), powers[0]);
  }
  return {
    err: null,
    lines: [`REPORT tick=${engine.world.tick} units=${count} claimed=${claimed} energy=${engine.world.energy} avg=${average} median=${median(powers)} max=${maximum}`],
  };
}

function unitReport(engine, pairs) {
  const err = rejectKeys(pairs, ["id"]);
  if (err) {
    return { err, lines: [] };
  }
  const uid = parseWord(pairs.id);
  if (uid === null) {
    return { err: "ARG", lines: [] };
  }
  const unit = engine.registry.get(uid);
  if (unit === null) {
    return { err: "NOTFOUND", lines: [] };
  }
  return {
    err: null,
    lines: [`REPORT ${unit.uid} team=${unit.team} r=${unit.r} c=${unit.c} power=${unit.power} cost=${unit.cost} moves=${unit.moves} claimed=${unit.claimed} score=${engine.scoreOf(unit)}`],
  };
}

function report(engine, pairs) {
  if (!engine.world.ready) {
    return { err: "INIT", lines: [] };
  }
  if (Object.prototype.hasOwnProperty.call(pairs, "id")) {
    return unitReport(engine, pairs);
  }
  if (Object.keys(pairs).length > 0) {
    return { err: "ARG", lines: [] };
  }
  return boardReport(engine);
}

module.exports = { median, boardReport, unitReport, report };
