"use strict";

const { InputError } = require("./lexer");

const SOUNDS = ["kick", "snare", "hat", "clap", "tom"];
const ORDERS = ["id", "hits", "density", "velocity", "energy"];
const REPORT_MODES = ["summary", "leaderboard"];

function createConfig(bpm = 120, swing = 50, quantize = 4) {
  return { bpm, swing, quantize };
}

function cloneConfig(config) {
  return createConfig(config.bpm, config.swing, config.quantize);
}

function renderConfig(config) {
  return `bpm=${config.bpm} swing=${config.swing} quantize=${config.quantize}`;
}

function buildPattern(ident, sound, steps, velocity = 100) {
  if (!SOUNDS.includes(sound)) throw new InputError("BAD_CHOICE", "invalid sound");
  if (steps < 8 || steps > 64) throw new InputError("RANGE", "steps must be 8..64");
  if (velocity < 1 || velocity > 127) throw new InputError("RANGE", "velocity must be 1..127");
  return createPattern(ident, sound, steps, velocity);
}

function createPattern(ident, sound, steps, defaultVelocity) {
  const cells = new Map();
  return {
    ident,
    sound,
    steps,
    defaultVelocity,
    cells,
    place(step, velocity) { cells.set(step, velocity); },
    clear(step) {
      if (!cells.has(step)) throw new InputError("EMPTY_STEP", "step is empty");
      cells.delete(step);
    },
    hits() { return cells.size; },
    velocitySum() {
      let total = 0;
      for (const value of cells.values()) total += value;
      return total;
    },
    avgVelocity() {
      const count = this.hits();
      return count === 0 ? 0 : Math.floor(this.velocitySum() / count);
    },
    density() { return Math.floor(this.hits() * 10000 / this.steps); },
    energy(config) {
      return this.density() + this.avgVelocity() * 10 + config.swing * 2 + Math.floor(config.bpm / 10);
    },
    inspect() {
      const steps = Array.from(cells.keys()).sort((a, b) => a - b);
      const first = steps.length === 0 ? -1 : steps[0];
      const last = steps.length === 0 ? -1 : steps[steps.length - 1];
      return `PATTERN id=${this.ident} sound=${this.sound} steps=${this.steps} hits=${this.hits()} density=${this.density()} velocity=${this.avgVelocity()} min_step=${first} max_step=${last}`;
    },
  };
}

function clonePattern(pattern) {
  const copy = createPattern(pattern.ident, pattern.sound, pattern.steps, pattern.defaultVelocity);
  for (const [step, velocity] of pattern.cells.entries()) copy.cells.set(step, velocity);
  return copy;
}

function validatedStep(pattern, step) {
  if (step < 0 || step >= pattern.steps) throw new InputError("RANGE", "step outside grid");
  return step;
}

module.exports = {
  SOUNDS, ORDERS, REPORT_MODES, createConfig, cloneConfig, renderConfig,
  buildPattern, createPattern, clonePattern, validatedStep,
};
