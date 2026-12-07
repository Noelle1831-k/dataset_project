"use strict";

const parser = require("./parser");

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function wellness(animal) {
  const base = animal.health * 4;
  const youth = (40 - animal.age) * 2;
  let nutrition = animal.food;
  if (nutrition > 30) {
    nutrition = 30;
  }
  const habitat = (animal.zone.charCodeAt(0) - 65) * 5;
  return clamp(base + youth + nutrition + habitat, 0, 1000);
}

function score_all(state) {
  const ranked = [];
  for (let i = 0; i < state.animals.length; i += 1) {
    ranked.push({ animal: state.animals[i], score: wellness(state.animals[i]) });
  }
  ranked.sort(function (left, right) {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.animal.id < right.animal.id) {
      return -1;
    }
    if (left.animal.id > right.animal.id) {
      return 1;
    }
    return 0;
  });
  return ranked;
}

function top(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR ARGS";
  }
  const limit = parser.parse_range(tokens[1], 1, 50);
  if (limit === null) {
    return "ERR RANGE";
  }
  const ranked = score_all(state);
  let taken = limit;
  if (taken > ranked.length) {
    taken = ranked.length;
  }
  const lines = ["TOP " + taken];
  let index = 0;
  while (index < taken) {
    const row = ranked[index];
    lines.push(index + 1 + " " + row.animal.id + " " + row.score);
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { clamp, wellness, score_all, top };
