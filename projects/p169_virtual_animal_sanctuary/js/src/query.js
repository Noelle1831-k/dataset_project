"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function compare_id(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function matches_zone(animal, zone) {
  if (zone === "*") {
    return true;
  }
  return animal.zone === zone;
}

function collect(state, zone) {
  const selected = [];
  for (let i = 0; i < state.animals.length; i += 1) {
    if (matches_zone(state.animals[i], zone)) {
      selected.push(state.animals[i]);
    }
  }
  selected.sort(compare_id);
  return selected;
}

function list_animals(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const zone = tokens[1];
  if (zone !== "*" && parser.parse_zone(zone) === null) {
    return "ERR ZONE";
  }
  const selected = collect(state, zone);
  const lines = ["LIST " + selected.length];
  for (let i = 0; i < selected.length; i += 1) {
    const animal = selected[i];
    const score = ranking.wellness(animal);
    lines.push(
      animal.id + " " + animal.species + " " + animal.age + " "
      + animal.health + " " + animal.zone + " " + score
    );
  }
  return lines.join("\n");
}

function zone_count(state, zone) {
  let total = 0;
  for (let i = 0; i < state.animals.length; i += 1) {
    if (state.animals[i].zone === zone) {
      total += 1;
    }
  }
  return total;
}

function healthy_count(state, threshold) {
  let total = 0;
  for (let i = 0; i < state.animals.length; i += 1) {
    if (state.animals[i].health >= threshold) {
      total += 1;
    }
  }
  return total;
}

function population(state) {
  return state.animals.length;
}

module.exports = {
  matches_zone,
  collect,
  list_animals,
  zone_count,
  healthy_count,
  population,
};
