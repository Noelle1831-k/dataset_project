const store = require("./store");
const parser = require("./parser");

function row(node) {
  return "D " + node.did + " " + node.name + " " + node.heat + " " + node.crew +
    " " + node.crimes + " " + node.level;
}

function listing(nodes) {
  const lines = ["LIST " + nodes.length];
  for (let i = 0; i < nodes.length; i += 1) {
    lines.push(row(nodes[i]));
  }
  return lines;
}

function byId(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR QUERY_ARGS"];
  }
  const did = parser.parseRange(tokens[2], 1, 1000000);
  if (did === null) {
    return ["ERR RANGE"];
  }
  const node = world.find(did);
  if (node === null) {
    return ["ERR NO_ID"];
  }
  return [row(node)];
}

function byName(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR QUERY_ARGS"];
  }
  const node = world.findByName(tokens[2]);
  if (node === null) {
    return ["ERR NO_ID"];
  }
  return [row(node)];
}

function byHeat(world, tokens) {
  if (tokens.length !== 4) {
    return ["ERR QUERY_ARGS"];
  }
  const lo = parser.parseRange(tokens[2], 0, store.MAX_HEAT);
  const hi = parser.parseRange(tokens[3], 0, store.MAX_HEAT);
  if (lo === null || hi === null || lo > hi) {
    return ["ERR RANGE"];
  }
  const hits = [];
  const nodes = world.ordered();
  for (let i = 0; i < nodes.length; i += 1) {
    if (nodes[i].heat >= lo && nodes[i].heat <= hi) {
      hits.push(nodes[i]);
    }
  }
  return listing(hits);
}

function byCrimes(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR QUERY_ARGS"];
  }
  const minimum = parser.parseRange(tokens[2], 0, store.MAX_CRIMES);
  if (minimum === null) {
    return ["ERR RANGE"];
  }
  const hits = [];
  const nodes = world.ordered();
  for (let i = 0; i < nodes.length; i += 1) {
    if (nodes[i].crimes >= minimum) {
      hits.push(nodes[i]);
    }
  }
  return listing(hits);
}

function byLevel(world, tokens) {
  if (tokens.length !== 3) {
    return ["ERR QUERY_ARGS"];
  }
  const level = parser.parseRange(tokens[2], 1, store.MAX_LEVEL);
  if (level === null) {
    return ["ERR RANGE"];
  }
  const hits = [];
  const nodes = world.ordered();
  for (let i = 0; i < nodes.length; i += 1) {
    if (nodes[i].level === level) {
      hits.push(nodes[i]);
    }
  }
  return listing(hits);
}

const MODES = {
  id: byId,
  name: byName,
  heat: byHeat,
  crimes: byCrimes,
  level: byLevel,
};

function dispatch(world, tokens) {
  if (tokens.length < 2) {
    return ["ERR QUERY_ARGS"];
  }
  const mode = tokens[1];
  if (!Object.prototype.hasOwnProperty.call(MODES, mode)) {
    return ["ERR QUERY_MODE"];
  }
  return MODES[mode](world, tokens);
}

module.exports = { row, listing, byId, byName, byHeat, byCrimes, byLevel, dispatch };
