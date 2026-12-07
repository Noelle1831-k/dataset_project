'use strict';

const { createLoop, resizeLoop } = require('./domain');

/** Create mutation operations bound to one registry. */
function createOperations(registry) {
  return {
    define(identifier, instrument, tempo, steps) {
      const built = createLoop(identifier, instrument, tempo, steps);
      if (!built.ok) return built;
      const stored = registry.add(built.loop);
      if (!stored.ok) return stored;
      const loop = built.loop;
      return {
        ok: true,
        text: `OK DEFINE ${loop.id} instrument=${loop.instrument} tempo=${loop.tempo} steps=${loop.steps} hits=0`,
      };
    },
    place(identifier, step, note, vel) {
      const loop = registry.get(identifier);
      if (loop === undefined) return { ok: false, error: 'NOT_FOUND' };
      if (step < 0 || step >= loop.steps) return { ok: false, error: 'RANGE' };
      if (note < 0 || note > 127 || vel < 1 || vel > 127) {
        return { ok: false, error: 'RANGE' };
      }
      loop.notes[step] = note;
      loop.vels[step] = vel;
      return {
        ok: true,
        text: `OK PLACE ${loop.id} step=${step} note=${note} vel=${vel} hits=${loop.notes.filter((value) => value >= 0).length}`,
      };
    },
    clear(identifier, step) {
      const loop = registry.get(identifier);
      if (loop === undefined) return { ok: false, error: 'NOT_FOUND' };
      if (step < 0 || step >= loop.steps) return { ok: false, error: 'RANGE' };
      loop.notes[step] = -1;
      loop.vels[step] = 0;
      return {
        ok: true,
        text: `OK CLEAR ${loop.id} step=${step} hits=${loop.notes.filter((value) => value >= 0).length}`,
      };
    },
    update(identifier, tempo, steps) {
      const loop = registry.get(identifier);
      if (loop === undefined) return { ok: false, error: 'NOT_FOUND' };
      if (tempo === undefined && steps === undefined) return { ok: false, error: 'ARG' };
      const nextTempo = tempo === undefined ? loop.tempo : tempo;
      const nextSteps = steps === undefined ? loop.steps : steps;
      if (nextTempo < 40 || nextTempo > 240) return { ok: false, error: 'RANGE' };
      if (nextSteps < 4 || nextSteps > 64 || nextSteps % 4 !== 0) {
        return { ok: false, error: 'RANGE' };
      }
      resizeLoop(loop, nextTempo, nextSteps);
      return {
        ok: true,
        text: `OK UPDATE ${loop.id} tempo=${loop.tempo} steps=${loop.steps} hits=${loop.notes.filter((value) => value >= 0).length}`,
      };
    },
  };
}

module.exports = { createOperations };
