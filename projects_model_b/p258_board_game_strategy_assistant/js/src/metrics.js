"use strict";

const { ACTIVE, ROUTED } = require("./domain");
const { LexError, optionalToken, parseId } = require("./lexer");

const REPORT_FACTIONS = ["A", "B", "ANY"];

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((9 * ordered.length) / 10)];
}

function analyze(units) {
  const powers = units.map((unit) => unit.power);
  const active = units.filter((unit) => unit.status === ACTIVE).length;
  const routed = units.filter((unit) => unit.status === ROUTED).length;
  const total = powers.reduce((sum, value) => sum + value, 0);
  const control = units.filter(
    (unit) => unit.status === ACTIVE && unit.x >= 50,
  ).length;
  return {
    units: units.length,
    active,
    routed,
    total_power: total,
    mean_power: units.length === 0 ? 0 : Math.floor(total / units.length),
    median_power: median(powers),
    p90_power: percentile90(powers),
    control,
  };
}

function chooseEnemy(unit, units) {
  const enemies = units.filter(
    (other) => other.faction !== unit.faction && other.status === ACTIVE,
  );
  if (enemies.length === 0) {
    return null;
  }
  enemies.sort((left, right) => {
    const leftDistance = Math.abs(unit.x - left.x) +
      Math.abs(unit.y - left.y);
    const rightDistance = Math.abs(unit.x - right.x) +
      Math.abs(unit.y - right.y);
    if (leftDistance !== rightDistance) {
      return leftDistance - rightDistance;
    }
    if (left.power !== right.power) {
      return right.power - left.power;
    }
    return left.uid < right.uid ? -1 : left.uid > right.uid ? 1 : 0;
  });
  return enemies[0];
}

function adviceLine(unit, units) {
  if (unit.status === ROUTED) {
    return `ADVICE unit=${unit.uid} action=RECOVER need=25`;
  }
  if (unit.supply < 20) {
    return `ADVICE unit=${unit.uid} action=RESUPPLY need=20`;
  }
  const enemy = chooseEnemy(unit, units);
  if (enemy) {
    const distance = Math.abs(unit.x - enemy.x) +
      Math.abs(unit.y - enemy.y);
    return `ADVICE unit=${unit.uid} action=ENGAGE ` +
      `target=${enemy.uid} distance=${distance}`;
  }
  const dx = unit.x < 50 ? 1 : unit.x > 50 ? -1 : 0;
  const dy = unit.y < 50 ? 1 : unit.y > 50 ? -1 : 0;
  if (dx === 0 && dy === 0) {
    return `ADVICE unit=${unit.uid} action=HOLD`;
  }
  return `ADVICE unit=${unit.uid} action=ADVANCE dx=${dx} dy=${dy}`;
}

function rankCompare(left, right) {
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  if (left.supply !== right.supply) {
    return right.supply - left.supply;
  }
  return left.uid < right.uid ? -1 : left.uid > right.uid ? 1 : 0;
}

function createMetrics() {
  function report(repository, fields) {
    const faction = optionalToken(fields, "faction", "ANY", REPORT_FACTIONS);
    const units = faction === "ANY"
      ? repository.allUnits()
      : repository.factionUnits(faction);
    let focus = null;
    if (Object.hasOwn(fields, "focus")) {
      focus = repository.get(parseId(fields.focus));
      if (!focus) {
        throw new LexError("NOT_FOUND");
      }
    }
    const data = analyze(units);
    const lines = [
      `REPORT faction=${faction} units=${data.units} ` +
      `active=${data.active} routed=${data.routed} ` +
      `total_power=${data.total_power} mean_power=${data.mean_power} ` +
      `median_power=${data.median_power} p90_power=${data.p90_power} ` +
      `control=${data.control}`,
    ];
    const ranked = units.slice().sort(rankCompare).slice(0, 3);
    ranked.forEach((unit, index) => {
      lines.push(`RANK n=${index + 1} id=${unit.uid} power=${unit.power}`);
    });
    if (focus) {
      lines.push(adviceLine(focus, repository.allUnits()));
    }
    return lines;
  }

  return { report };
}

module.exports = { createMetrics, analyze, median, percentile90, adviceLine };
