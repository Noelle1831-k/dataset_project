const MAX_ANIMALS = 64;
const MAX_HISTORY = 128;

function new_engine() {
  return {
    initialized: false,
    terrain: "savanna",
    day: 0,
    water: 0,
    supplies: 0,
    animals: new Map(),
    history: [],
  };
}

function reset_state(engine) {
  engine.initialized = false;
  engine.terrain = "savanna";
  engine.day = 0;
  engine.water = 0;
  engine.supplies = 0;
  engine.animals = new Map();
  engine.history = [];
}

function animal_count(engine) {
  return engine.animals.size;
}

function find_animal(engine, animalId) {
  return engine.animals.get(animalId);
}

function add_animal(engine, animal) {
  engine.animals.set(animal.id, animal);
}

function remove_animal(engine, animalId) {
  return engine.animals.delete(animalId);
}

function sorted_animals(engine) {
  const keys = Array.from(engine.animals.keys()).sort();
  return keys.map((key) => engine.animals.get(key));
}

function tracked_count(engine) {
  let total = 0;
  for (const animal of engine.animals.values()) {
    if (animal.tracked) {
      total += 1;
    }
  }
  return total;
}

function total_score(engine) {
  let total = 0;
  for (const animal of engine.animals.values()) {
    total += animal.score;
  }
  return total;
}

function clone_snapshot(engine) {
  const animals = new Map();
  for (const [key, animal] of engine.animals.entries()) {
    animals.set(key, { ...animal });
  }
  return {
    terrain: engine.terrain,
    day: engine.day,
    water: engine.water,
    supplies: engine.supplies,
    animals,
  };
}

function restore_snapshot(engine, snap) {
  engine.terrain = snap.terrain;
  engine.day = snap.day;
  engine.water = snap.water;
  engine.supplies = snap.supplies;
  engine.animals = snap.animals;
  engine.initialized = true;
}

module.exports = {
  MAX_ANIMALS, MAX_HISTORY, new_engine, reset_state, animal_count, find_animal,
  add_animal, remove_animal, sorted_animals, tracked_count, total_score,
  clone_snapshot, restore_snapshot,
};
