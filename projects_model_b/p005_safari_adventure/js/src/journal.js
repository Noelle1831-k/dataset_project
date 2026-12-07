"use strict";

function cloneFrame(snapshot) {
  return {
    energy: snapshot.energy,
    supplies: snapshot.supplies,
    days: snapshot.days,
    turn: snapshot.turn,
    credits: snapshot.credits,
    conservation: snapshot.conservation,
    photosTotal: snapshot.photosTotal,
    registry: snapshot.registry.map((item) => ({ ...item })),
  };
}

function createJournal() {
  let frames = [];

  function clear() {
    frames = [];
  }

  function record(snapshot) {
    frames.push(cloneFrame(snapshot));
  }

  function depth() {
    return frames.length;
  }

  function take(steps) {
    if (steps < 1 || steps > frames.length) return null;
    let restored = null;
    for (let count = 0; count < steps; count += 1) restored = frames.pop();
    return restored;
  }

  return { clear, record, depth, take };
}

module.exports = { createJournal };
