'use strict';

const { densityBp, energy, hits } = require('./domain');

/** Format a filtered ranking as LOOP rows followed by its printed count. */
function renderFilter(loops) {
  const lines = [];
  for (const loop of loops) {
    lines.push(
      `LOOP ${loop.id} instrument=${loop.instrument} tempo=${loop.tempo} ` +
      `steps=${loop.steps} hits=${hits(loop)} density_bp=${densityBp(loop)} energy=${energy(loop)}`,
    );
  }
  lines.push(`TOTAL ${loops.length}`);
  return lines;
}

/** Render one loop's metadata, cells, and integer statistics. */
function detailReport(loop) {
  let weighted = 0;
  let peak = 0;
  let low = 128;
  let high = -1;
  const lines = [
    `REPORT ${loop.id} instrument=${loop.instrument} tempo=${loop.tempo} ` +
    `steps=${loop.steps} hits=${hits(loop)} density_bp=${densityBp(loop)} energy=${energy(loop)}`,
  ];
  for (let step = 0; step < loop.notes.length; step += 1) {
    const note = loop.notes[step];
    if (note < 0) continue;
    const vel = loop.vels[step];
    weighted += note * vel;
    peak = Math.max(peak, vel);
    low = Math.min(low, note);
    high = Math.max(high, note);
    lines.push(`CELL ${step} note=${note} vel=${vel}`);
  }
  const loopEnergy = energy(loop);
  const meanNote = loopEnergy === 0 ? 0 : Math.floor(weighted / loopEnergy);
  const span = high >= 0 ? high - low : 0;
  lines.push(`STATS mean_note=${meanNote} peak=${peak} span=${span}`);
  lines.push(`END ${loop.id}`);
  return lines;
}

/** Render aggregate counters with floor averages and lower-middle median. */
function aggregateReport(registry) {
  const loops = registry.all();
  const count = loops.length;
  let totalHits = 0;
  let tempoSum = 0;
  let densitySum = 0;
  const tempos = [];
  for (const loop of loops) {
    totalHits += hits(loop);
    tempoSum += loop.tempo;
    densitySum += densityBp(loop);
    tempos.push(loop.tempo);
  }
  const avgTempo = count === 0 ? 0 : Math.floor(tempoSum / count);
  const avgDensity = count === 0 ? 0 : Math.floor(densitySum / count);
  tempos.sort((left, right) => left - right);
  let median = 0;
  if (tempos.length > 0) {
    const middle = Math.floor(tempos.length / 2);
    median = tempos.length % 2 === 1
      ? tempos[middle]
      : Math.floor((tempos[middle - 1] + tempos[middle]) / 2);
  }
  const ranked = loops.slice().sort((left, right) => {
    const difference = energy(right) - energy(left);
    if (difference !== 0) return difference;
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  const winner = ranked.length > 0 ? ranked[0] : undefined;
  return [
    `REPORT loops=${count} hits=${totalHits} avg_tempo=${avgTempo} ` +
    `median_tempo=${median} avg_density_bp=${avgDensity}`,
    `TOP_ENERGY ${winner === undefined ? '-' : winner.id} ${winner === undefined ? 0 : energy(winner)}`,
  ];
}

module.exports = { renderFilter, detailReport, aggregateReport };
