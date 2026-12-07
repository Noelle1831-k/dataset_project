"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function rescue(state, tokens) {
  if (tokens.length !== 5 && tokens.length !== 6) {
    return "ERR ARGS";
  }
  const animal_id = tokens[1];
  if (!parser.valid_id(animal_id)) {
    return "ERR ARGS";
  }
  const species = parser.parse_species(tokens[2]);
  if (species === null) {
    return "ERR SPECIES";
  }
  const age = parser.parse_range(tokens[3], 0, 40);
  const health = parser.parse_range(tokens[4], 0, 100);
  if (age === null || health === null) {
    return "ERR RANGE";
  }
  let zone = "A";
  if (tokens.length === 6) {
    zone = parser.parse_zone(tokens[5]);
    if (zone === null) {
      return "ERR ZONE";
    }
  }
  if (store.find_index(state, animal_id) >= 0) {
    return "ERR EXISTS";
  }
  if (store.count_animals(state) >= state.capacity) {
    return "ERR FULL";
  }
  history.record(state, "RESCUE " + animal_id);
  store.add_animal(state, {
    id: animal_id,
    species: species,
    age: age,
    health: health,
    food: 0,
    zone: zone,
  });
  state.steps += 1;
  return "OK RESCUE " + animal_id;
}

function care(state, tokens) {
  if (tokens.length !== 4) {
    return "ERR ARGS";
  }
  const animal_id = tokens[1];
  if (!parser.valid_id(animal_id)) {
    return "ERR ARGS";
  }
  const delta = parser.parse_range(tokens[2], -50, 50);
  const units = parser.parse_range(tokens[3], 0, 100);
  if (delta === null || units === null) {
    return "ERR RANGE";
  }
  const animal = store.find_animal(state, animal_id);
  if (animal === null) {
    return "ERR NO_ANIMAL";
  }
  if (units > state.food) {
    return "ERR NO_FOOD";
  }
  history.record(state, "CARE " + animal_id);
  animal.health = clamp(animal.health + delta, 0, 100);
  animal.food = clamp(animal.food + units, 0, 100);
  state.food -= units;
  state.steps += 1;
  return "OK CARE " + animal_id + " " + animal.health + " " + state.food;
}

function move(state, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARGS";
  }
  const animal_id = tokens[1];
  if (!parser.valid_id(animal_id)) {
    return "ERR ARGS";
  }
  const zone = parser.parse_zone(tokens[2]);
  if (zone === null) {
    return "ERR ZONE";
  }
  const animal = store.find_animal(state, animal_id);
  if (animal === null) {
    return "ERR NO_ANIMAL";
  }
  history.record(state, "MOVE " + animal_id);
  animal.zone = zone;
  state.steps += 1;
  return "OK MOVE " + animal_id + " " + zone;
}

function release(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const animal_id = tokens[1];
  if (!parser.valid_id(animal_id)) {
    return "ERR ARGS";
  }
  const animal = store.find_animal(state, animal_id);
  if (animal === null) {
    return "ERR NO_ANIMAL";
  }
  history.record(state, "RELEASE " + animal_id);
  store.remove_animal(state, store.find_index(state, animal_id));
  state.released += 1;
  state.steps += 1;
  return "OK RELEASE " + animal_id + " " + animal.species;
}

module.exports = { clamp, rescue, care, move, release };
