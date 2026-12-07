"use strict";

// Aggregate statistics and rifle catalogue formatting.

const { RIFLES } = require("./parser");

function accBps(unit) {
  if (unit.shots <= 0) {
    return 0;
  }
  return Math.floor((unit.hits * 10000) / unit.shots);
}

function meanKills(state) {
  if (state.units.length === 0) {
    return 0;
  }
  return Math.floor(state.kills / state.units.length);
}

function medianKills(state) {
  if (state.units.length === 0) {
    return 0;
  }
  const values = [];
  for (let i = 0; i < state.units.length; i += 1) {
    values.push(state.units[i].kills);
  }
  values.sort((a, b) => a - b);
  return values[Math.floor((values.length - 1) / 2)];
}

function statsLines(state) {
  if (!state.inited) {
    return ["ERR NO_INIT"];
  }
  let rate = 0;
  if (state.shots > 0) {
    rate = Math.floor((state.hits * 10000) / state.shots);
  }
  return [
    `STATS UNITS=${state.units.length} SHOTS=${state.shots} HITS=${state.hits} ` +
      `KILLS=${state.kills} LEAKS=${state.leaks} ACC=${rate} CREDITS=${state.credits} ` +
      `BASE=${state.baseHp} TICK=${state.tick} AVG=${meanKills(state)} MEDIAN=${medianKills(state)}`,
  ];
}

function rifleTableLines() {
  const lines = [`ARSENAL ${RIFLES.length}`];
  for (let i = 0; i < RIFLES.length; i += 1) {
    const rifle = RIFLES[i];
    lines.push(
      `RIFLE ${rifle.name} POWER=${rifle.power} RANGE=${rifle.range} ` +
        `ACC=${rifle.acc} COST=${rifle.cost}`
    );
  }
  return lines;
}

module.exports = { accBps, meanKills, medianKills, statsLines, rifleTableLines };
