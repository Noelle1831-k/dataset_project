'use strict';

const INSTRUMENTS = ['drum', 'bass', 'synth', 'pad'];

/** Build an empty symbolic loop after validating every invariant. */
function createLoop(identifier, instrument, tempo, steps) {
  if (!/^[A-Za-z0-9_-]{1,31}$/.test(identifier)) return { ok: false, error: 'ARG' };
  if (!INSTRUMENTS.includes(instrument)) return { ok: false, error: 'ARG' };
  if (tempo < 40 || tempo > 240) return { ok: false, error: 'RANGE' };
  if (steps < 4 || steps > 64 || steps % 4 !== 0) return { ok: false, error: 'RANGE' };
  const loop = {
    id: identifier,
    instrument,
    tempo,
    steps,
    notes: Array(steps).fill(-1),
    vels: Array(steps).fill(0),
  };
  return { ok: true, loop };
}

/** Count non-empty cells deterministically. */
function hits(loop) {
  let total = 0;
  for (let index = 0; index < loop.notes.length; index += 1) {
    if (loop.notes[index] >= 0) total += 1;
  }
  return total;
}

/** Occupied-cell density, expressed in integer basis points. */
function densityBp(loop) {
  return Math.floor((hits(loop) * 10000) / loop.steps);
}

/** Sum velocities over the grid. */
function energy(loop) {
  let total = 0;
  for (let index = 0; index < loop.vels.length; index += 1) {
    total += loop.vels[index];
  }
  return total;
}

/** Deep-copy a loop for a journal snapshot. */
function cloneLoop(loop) {
  return {
    id: loop.id,
    instrument: loop.instrument,
    tempo: loop.tempo,
    steps: loop.steps,
    notes: loop.notes.slice(),
    vels: loop.vels.slice(),
  };
}

/** Resize around the surviving prefix of the existing grid. */
function resizeLoop(loop, tempo, steps) {
  const notes = Array(steps).fill(-1);
  const vels = Array(steps).fill(0);
  const keep = Math.min(loop.steps, steps);
  for (let index = 0; index < keep; index += 1) {
    notes[index] = loop.notes[index];
    vels[index] = loop.vels[index];
  }
  loop.tempo = tempo;
  loop.steps = steps;
  loop.notes = notes;
  loop.vels = vels;
}

module.exports = { INSTRUMENTS, createLoop, hits, densityBp, energy, cloneLoop, resizeLoop };
