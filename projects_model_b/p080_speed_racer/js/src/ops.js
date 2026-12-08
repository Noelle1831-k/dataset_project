// Stateful domain operations and policy checks for the racing registry.
const { VEHICLES, SETUPS, TRACKS, WEATHERS, buildRacer } = require("./domain");
const { parseChoice, parseInteger, requireKeys, validId } = require("./lexer");
const { simulate } = require("./metrics");

function applyRegister(registry, args) {
  if (!requireKeys(args, ["id", "vehicle", "speed", "accel", "handling"])) return ["ERR SYNTAX"];
  const racerId = validId(args.id);
  const vehicle = parseChoice(args.vehicle, VEHICLES);
  const speed = parseInteger(args.speed, 1, 100);
  const accel = parseInteger(args.accel, 1, 100);
  const handling = parseInteger(args.handling, 1, 100);
  if (!racerId || !vehicle || speed === null || accel === null || handling === null) return ["ERR ARG"];
  const racer = buildRacer(racerId, vehicle, speed, accel, handling);
  if (!racer) return ["ERR ARG"];
  if (!registry.add(racer)) return ["ERR EXISTS"];
  return [`OK REGISTERED ${racerId} ${vehicle}`];
}

function applyTune(registry, args) {
  if (!requireKeys(args, ["id", "setup"])) return ["ERR SYNTAX"];
  const racerId = validId(args.id);
  const setup = parseChoice(args.setup, SETUPS);
  if (!racerId || !setup) return ["ERR ARG"];
  const racer = registry.get(racerId);
  if (!racer) return ["ERR NOT_FOUND"];
  racer.setup = setup;
  return [`OK TUNED ${racerId} ${setup}`];
}

function resolveRace(registry, args) {
  if (!requireKeys(args, ["track", "weather"])) return ["ERR SYNTAX"];
  const track = parseChoice(args.track, TRACKS);
  const weather = parseChoice(args.weather, WEATHERS);
  if (!track || !weather) return ["ERR ARG"];
  const entrants = registry.all();
  if (entrants.length === 0) return ["ERR EMPTY"];
  const results = entrants.map((racer) => ({ elapsed: simulate(racer, track, weather), id: racer.racerId }));
  results.sort((left, right) => left.elapsed - right.elapsed || (left.id < right.id ? -1 : 1));
  const lines = [`RACE ${track} ${weather}`];
  for (let index = 0; index < results.length; index += 1) {
    const place = index + 1;
    const racer = registry.get(results[index].id);
    let gain = (results.length - place) * 10;
    if (place === 1) gain += 20;
    racer.points += gain;
    racer.races += 1;
    if (racer.bestMs === 0 || results[index].elapsed < racer.bestMs) racer.bestMs = results[index].elapsed;
    lines.push(`RANK ${place} ${racer.racerId} ${results[index].elapsed} ${gain}`);
  }
  lines.push(`SUMMARY racers=${results.length} winner=${results[0].id} best_ms=${results[0].elapsed}`);
  return lines;
}

module.exports = { applyRegister, applyTune, resolveRace };
