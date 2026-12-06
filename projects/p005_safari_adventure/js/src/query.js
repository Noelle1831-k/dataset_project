const P = require("./parser");
const S = require("./store");
const { rank_animals } = require("./ranking");
const { cmd_stats } = require("./analytics");

function format_animal(animal) {
  const tracked = animal.tracked ? 1 : 0;
  return `ANIMAL id=${animal.id} species=${animal.species} habitat=${animal.habitat} ` +
    `rarity=${animal.rarity} points=${animal.points} tracked=${tracked} ` +
    `dist=${animal.distance} photos=${animal.photos} score=${animal.score}`;
}

function query_state(engine) {
  return `STATE terrain=${engine.terrain} day=${engine.day} water=${engine.water} ` +
    `supplies=${engine.supplies} animals=${S.animal_count(engine)} ` +
    `tracked=${S.tracked_count(engine)} score=${S.total_score(engine)}`;
}

function query_list(engine, habitat, mode) {
  if (!(P.valid_terrain(habitat) || habitat === "any")) {
    return "ERR QUERY";
  }
  if (mode !== "any" && mode !== "tracked" && mode !== "untracked") {
    return "ERR QUERY";
  }
  const rows = [];
  for (const animal of S.sorted_animals(engine)) {
    if (habitat !== "any" && animal.habitat !== habitat) {
      continue;
    }
    if (mode === "tracked" && !animal.tracked) {
      continue;
    }
    if (mode === "untracked" && animal.tracked) {
      continue;
    }
    rows.push(animal);
  }
  let subtotal = 0;
  for (const animal of rows) {
    subtotal += animal.score;
  }
  const lines = [`LIST count=${rows.length} total_score=${subtotal}`];
  for (const animal of rows) {
    lines.push(format_animal(animal));
  }
  return lines.join("\n");
}

function query_rank(engine, limit) {
  const rows = rank_animals(engine, limit);
  const lines = [`RANK count=${rows.length}`];
  for (const animal of rows) {
    lines.push(format_animal(animal));
  }
  return lines.join("\n");
}

function cmd_query(engine, tokens) {
  if (!engine.initialized) {
    return "ERR STATE";
  }
  if (tokens.length === 2 && tokens[1] === "STATE") {
    return query_state(engine);
  }
  if (tokens.length === 2 && tokens[1] === "STATS") {
    return cmd_stats(engine);
  }
  if (tokens.length === 4 && tokens[1] === "LIST") {
    return query_list(engine, tokens[2], tokens[3]);
  }
  if (tokens.length === 3 && tokens[1] === "RANK") {
    const limit = P.parse_int(tokens[2]);
    if (limit === null) {
      return "ERR SYNTAX";
    }
    if (!P.in_range(limit, 1, 64)) {
      return "ERR RANGE";
    }
    return query_rank(engine, limit);
  }
  return "ERR QUERY";
}

module.exports = { format_animal, query_state, query_list, query_rank, cmd_query };
