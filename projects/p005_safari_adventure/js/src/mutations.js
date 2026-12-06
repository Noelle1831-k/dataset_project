const P = require("./parser");
const S = require("./store");
const { push_snapshot } = require("./history");

function cmd_init(engine, tokens) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const terrain = tokens[1];
  if (!P.valid_terrain(terrain)) {
    return "ERR TERRAIN";
  }
  const water = P.parse_int(tokens[2]);
  const supplies = P.parse_int(tokens[3]);
  if (water === null || supplies === null) {
    return "ERR SYNTAX";
  }
  if (!P.in_range(water, 0, 100000) || !P.in_range(supplies, 0, 100000)) {
    return "ERR RANGE";
  }
  S.reset_state(engine);
  engine.initialized = true;
  engine.terrain = terrain;
  engine.water = water;
  engine.supplies = supplies;
  return `OK INIT ${terrain} day=0 water=${water} supplies=${supplies}`;
}

function cmd_add(engine, tokens) {
  if (tokens.length !== 6) {
    return "ERR SYNTAX";
  }
  if (!engine.initialized) {
    return "ERR STATE";
  }
  const animalId = tokens[1];
  if (!P.valid_word(animalId, 16, true)) {
    return "ERR ID";
  }
  if (S.find_animal(engine, animalId) !== undefined) {
    return "ERR DUP_ID";
  }
  const species = tokens[2];
  if (!P.valid_word(species, 24, false)) {
    return "ERR SPECIES";
  }
  const habitat = tokens[3];
  if (!P.valid_terrain(habitat)) {
    return "ERR TERRAIN";
  }
  const rarity = P.parse_int(tokens[4]);
  const points = P.parse_int(tokens[5]);
  if (rarity === null || points === null) {
    return "ERR SYNTAX";
  }
  if (!P.in_range(rarity, 1, 5) || !P.in_range(points, 1, 1000)) {
    return "ERR RANGE";
  }
  if (S.animal_count(engine) >= S.MAX_ANIMALS) {
    return "ERR CAPACITY";
  }
  push_snapshot(engine);
  const animal = {
    id: animalId,
    species,
    habitat,
    rarity,
    points,
    tracked: 0,
    distance: 0,
    photos: 0,
    best_quality: 0,
    score: points,
  };
  S.add_animal(engine, animal);
  return `OK ADD id=${animalId} animals=${S.animal_count(engine)}`;
}

function cmd_track(engine, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  if (!engine.initialized) {
    return "ERR STATE";
  }
  const animal = S.find_animal(engine, tokens[1]);
  if (animal === undefined) {
    return "ERR NOT_FOUND";
  }
  const distance = P.parse_int(tokens[2]);
  if (distance === null) {
    return "ERR SYNTAX";
  }
  if (!P.in_range(distance, 1, 500)) {
    return "ERR RANGE";
  }
  const waterCost = distance * P.TERRAIN_FACTOR[engine.terrain];
  if (engine.water < waterCost || engine.supplies < 1) {
    return "ERR RESOURCE";
  }
  push_snapshot(engine);
  engine.water -= waterCost;
  engine.supplies -= 1;
  engine.day += 1;
  animal.tracked = 1;
  animal.distance += distance;
  const gain = Math.floor(distance / 2) + animal.rarity;
  animal.score += gain;
  return `OK TRACK id=${animal.id} gain=${gain} water=${engine.water} supplies=${engine.supplies} score=${animal.score}`;
}

function cmd_photo(engine, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  if (!engine.initialized) {
    return "ERR STATE";
  }
  const animal = S.find_animal(engine, tokens[1]);
  if (animal === undefined) {
    return "ERR NOT_FOUND";
  }
  if (!animal.tracked) {
    return "ERR UNTRACKED";
  }
  const quality = P.parse_int(tokens[2]);
  if (quality === null) {
    return "ERR SYNTAX";
  }
  if (!P.in_range(quality, 1, 10)) {
    return "ERR RANGE";
  }
  if (engine.supplies < quality || engine.water < 2) {
    return "ERR RESOURCE";
  }
  push_snapshot(engine);
  engine.supplies -= quality;
  engine.water -= 2;
  engine.day += 1;
  animal.photos += 1;
  if (quality > animal.best_quality) {
    animal.best_quality = quality;
  }
  const gain = Math.floor((animal.points * quality) / (animal.rarity + 1)) + quality * animal.rarity;
  animal.score += gain;
  return `OK PHOTO id=${animal.id} quality=${quality} gain=${gain} supplies=${engine.supplies} photos=${animal.photos} score=${animal.score}`;
}

function cmd_remove(engine, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  if (!engine.initialized) {
    return "ERR STATE";
  }
  if (S.find_animal(engine, tokens[1]) === undefined) {
    return "ERR NOT_FOUND";
  }
  push_snapshot(engine);
  S.remove_animal(engine, tokens[1]);
  engine.day += 1;
  return `OK REMOVE id=${tokens[1]} animals=${S.animal_count(engine)}`;
}

module.exports = { cmd_init, cmd_add, cmd_track, cmd_photo, cmd_remove };
