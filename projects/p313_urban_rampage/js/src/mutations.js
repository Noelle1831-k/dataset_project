const store = require("./store");
const parser = require("./parser");

const KINDS = ["raid", "stealth", "bribe", "recruit", "patrol"];
const MAG_MIN = 1;
const MAG_MAX = 500;

function parseAdd(tokens) {
  if (tokens.length !== 6) {
    return { code: "ERR ADD_ARGS", fields: null };
  }
  const did = parser.parseRange(tokens[0], 1, 1000000);
  const name = tokens[1];
  const heat = parser.parseRange(tokens[2], 0, store.MAX_HEAT);
  const crew = parser.parseRange(tokens[3], 0, store.MAX_CREW);
  const crimes = parser.parseRange(tokens[4], 0, store.MAX_CRIMES);
  const level = parser.parseRange(tokens[5], 1, store.MAX_LEVEL);
  if (!parser.validName(name)) {
    return { code: "ERR BAD_NAME", fields: null };
  }
  if (did === null || heat === null || crew === null) {
    return { code: "ERR ADD_ARGS", fields: null };
  }
  if (crimes === null || level === null) {
    return { code: "ERR RANGE", fields: null };
  }
  return { code: null, fields: [did, name, heat, crew, crimes, level] };
}

function parseAct(tokens) {
  if (tokens.length !== 3) {
    return { code: "ERR ACT_ARGS", args: null };
  }
  const did = parser.parseRange(tokens[0], 1, 1000000);
  const kind = tokens[1];
  const mag = parser.parseRange(tokens[2], MAG_MIN, MAG_MAX);
  if (did === null) {
    return { code: "ERR ACT_ARGS", args: null };
  }
  if (KINDS.indexOf(kind) < 0) {
    return { code: "ERR KIND", args: null };
  }
  if (mag === null) {
    return { code: "ERR MAGNITUDE", args: null };
  }
  return { code: null, args: [did, kind, mag] };
}

function computeAct(node, kind, mag) {
  let heat = node.heat;
  let crew = node.crew;
  let crimes = node.crimes;
  if (kind === "raid") {
    crimes = parser.clamp(crimes + mag, 0, store.MAX_CRIMES);
    heat = parser.clamp(heat + mag * 3, 0, store.MAX_HEAT);
    if (crew > 0) {
      crew -= 1;
    }
  } else if (kind === "stealth") {
    crimes = parser.clamp(crimes + mag * 2, 0, store.MAX_CRIMES);
    heat = parser.clamp(heat - mag * 2, 0, store.MAX_HEAT);
  } else if (kind === "bribe") {
    heat = parser.clamp(heat - mag * 5, 0, store.MAX_HEAT);
  } else if (kind === "recruit") {
    crew = parser.clamp(crew + mag, 0, store.MAX_CREW);
    heat = parser.clamp(heat + 1, 0, store.MAX_HEAT);
  } else if (kind === "patrol") {
    heat = parser.clamp(heat - mag, 0, store.MAX_HEAT);
    crimes = parser.clamp(crimes + 1, 0, store.MAX_CRIMES);
  }
  return { heat: heat, crew: crew, crimes: crimes };
}

function applyAdd(world, fields, history) {
  const did = fields[0];
  if (world.find(did) !== null) {
    return { lines: ["ERR DUP_ID"], ticks: 0 };
  }
  const node = new store.District(fields[0], fields[1], fields[2], fields[3], fields[4], fields[5]);
  if (!world.add(node)) {
    return { lines: ["ERR CAPACITY"], ticks: 0 };
  }
  history.recordCreate(node.snapshot());
  return { lines: ["OK ADD " + did], ticks: 1 };
}

function applyAct(world, args, history) {
  const did = args[0];
  const node = world.find(did);
  if (node === null) {
    return { lines: ["ERR NO_ID"], ticks: 0 };
  }
  const before = node.snapshot();
  const next = computeAct(node, args[1], args[2]);
  node.heat = next.heat;
  node.crew = next.crew;
  node.crimes = next.crimes;
  history.recordUpdate(before);
  const lines = [];
  if (node.heat > world.heatLimit) {
    lines.push("ALERT " + did + " " + node.heat);
  } else {
    lines.push("OK ACT " + did + " " + node.heat + " " + node.crimes + " " + node.crew);
  }
  return { lines: lines, ticks: 1 };
}

module.exports = { KINDS, parseAdd, parseAct, computeAct, applyAdd, applyAct };
