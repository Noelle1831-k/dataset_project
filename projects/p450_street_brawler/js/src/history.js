"use strict";

const JOURNAL_LIMIT = 1024;

function record(world, kind, slot) {
  if (world.journal.length >= JOURNAL_LIMIT) {
    world.journal.shift();
  }
  let entity = null;
  if (slot >= 0 && slot < world.entities.length) {
    entity = world.entities[slot];
  }
  const entry = {
    kind,
    slot,
    hp: entity !== null ? entity.hp : 0,
    guard: entity !== null ? entity.guard : 0,
    alive: entity !== null ? entity.alive : false,
    used: entity !== null ? entity.used : false,
    score: world.score,
    energy: world.energy,
    damage: world.damage,
    hits: world.hits,
    defeated: world.defeated,
  };
  world.journal.push(entry);
}

function restore(world, entry) {
  const slot = entry.slot;
  if (slot >= 0 && slot < world.entities.length) {
    const entity = world.entities[slot];
    entity.used = entry.used;
    entity.alive = entry.alive;
    entity.hp = entry.hp;
    entity.guard = entry.guard;
  }
  world.score = entry.score;
  world.energy = entry.energy;
  world.damage = entry.damage;
  world.hits = entry.hits;
  world.defeated = entry.defeated;
}

function undo(world, count) {
  let applied = 0;
  while (applied < count && world.journal.length > 0) {
    const entry = world.journal.pop();
    restore(world, entry);
    applied += 1;
  }
  return applied;
}

function depth(world) {
  return world.journal.length;
}

module.exports = { JOURNAL_LIMIT, record, restore, undo, depth };
