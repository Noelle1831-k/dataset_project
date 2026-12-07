"use strict";

const { cloneHero } = require("./domain");

const CAPACITY = 512;

function createJournal() {
  const frames = [];

  return {
    record(op, heroes) {
      frames.push({ op, heroes: heroes.map((hero) => cloneHero(hero)) });
      while (frames.length > CAPACITY) {
        frames.shift();
      }
    },
    depth() {
      return frames.length;
    },
    rewind(steps) {
      if (steps < 1 || steps > frames.length) {
        return null;
      }
      const index = frames.length - steps;
      const state = frames[index].heroes.map((hero) => cloneHero(hero));
      frames.length = index;
      return state;
    },
    labels() {
      return frames.map((frame) => frame.op);
    },
  };
}

module.exports = { CAPACITY, createJournal };
