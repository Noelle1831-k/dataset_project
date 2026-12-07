"use strict";

// Run simulation and upgrade transitions with clamped invariants.

const { tdiv } = require("./parser");

function simulateRun(world, car, speed, entry, drift) {
  let score = 0;
  let damage = car.damage;
  const grip = car.grip;
  const power = car.power;
  let links = 0;
  for (let i = 0; i < world.segments; i += 1) {
    const curve = (world.base * 31 + i * 17) % 100;
    let flow = curve;
    if (curve >= entry) {
      flow = -curve;
    }
    const control = grip * 3 + power + Math.floor(entry / 4)
      - Math.floor(drift / 3) - Math.floor(damage / 2);
    const linked = drift >= 40 && curve >= 20;
    let mult = 10000;
    if (linked) {
      mult = 10000 + 250 * i;
      if (mult > 30000) {
        mult = 30000;
      }
      links += 1;
    }
    let seg = tdiv(speed * control * mult, 10000);
    if (flow < 0) {
      const cut = tdiv(seg * (-flow), 200);
      seg = seg - cut;
    }
    score += seg;
    const extra = Math.floor(drift / 10) + Math.floor(Math.max(0, curve - entry) / 8);
    damage += extra;
    if (damage > 100) {
      damage = 100;
    }
    if (damage < 0) {
      damage = 0;
    }
  }
  car.damage = damage;
  car.runs += 1;
  world.runs += 1;
  if (score > car.best) {
    car.best = score;
  }
  let combo = 10000 + 250 * links;
  if (combo > 30000) {
    combo = 30000;
  }
  return { score, best: car.best, damage, combo, links };
}

function applyUpgrade(car, gripDelta, powerDelta) {
  let grip = car.grip + gripDelta;
  let power = car.power + powerDelta;
  if (grip < 1) {
    grip = 1;
  }
  if (grip > 100) {
    grip = 100;
  }
  if (power < 1) {
    power = 1;
  }
  if (power > 100) {
    power = 100;
  }
  car.grip = grip;
  car.power = power;
  return car;
}

module.exports = { simulateRun, applyUpgrade };
