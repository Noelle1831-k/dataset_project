const PLANETS = ["MARS", "EUROPA", "TITAN"];
const TYPES = ["HAB", "LAB", "MINE", "REACTOR", "FARM"];

function parseLine(line) {
  const parts = line.trim().split(/\s+/);
  if (parts.length === 0 || parts[0] === "") {
    return { command: null, args: [] };
  }
  return { command: parts[0].toUpperCase(), args: parts.slice(1) };
}

function parseInteger(token, low, high) {
  if (token === undefined || token === "") {
    return null;
  }
  if (!/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || value < low || value > high) {
    return null;
  }
  return value;
}

function validPlanet(token) {
  if (token === undefined) {
    return null;
  }
  const name = token.toUpperCase();
  return PLANETS.includes(name) ? name : null;
}

function validType(token) {
  if (token === undefined) {
    return null;
  }
  const name = token.toUpperCase();
  return TYPES.includes(name) ? name : null;
}

function requireArgs(args, count) {
  return args.length === count;
}

module.exports = {
  PLANETS,
  TYPES,
  parseLine,
  parseInteger,
  validPlanet,
  validType,
  requireArgs,
};
