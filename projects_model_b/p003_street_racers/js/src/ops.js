"use strict";

const { CLASSES, ROUTES, STATS, createRacer, clampStat, getStat, setStat } = require("./domain");
const { parseInteger, parseName, decodeChoice, rejectExtra } = require("./lexer");

function missing(args, names) {
  return names.some((name) => !Object.prototype.hasOwnProperty.call(args, name));
}

function routeScore(racer, route, traffic, heat) {
  let base;
  let hazard;
  if (route === "city") {
    base = 2 * racer.speed + 3 * racer.handling + 2 * racer.nitro + 40;
    hazard = 35 * traffic + 25 * heat;
  } else if (route === "highway") {
    base = 4 * racer.speed + racer.handling + 2 * racer.nitro + 40;
    hazard = 30 * traffic + 30 * heat;
  } else {
    base = 2 * racer.speed + 2 * racer.handling + 4 * racer.nitro + 40;
    hazard = 45 * traffic + 20 * heat;
  }
  const score = base - hazard;
  return score > 0 ? score : 0;
}

function bustedOn(racer, route, traffic, heat) {
  if (heat >= 8 && racer.handling < 60) return 1;
  if (route === "alley" && traffic >= 7 && racer.speed >= 85) return 1;
  return 0;
}

function createOperations(registry, journal) {
  function register(args) {
    const required = ["id", "crew", "class", "speed", "handling", "nitro"];
    if (missing(args, required) || rejectExtra(args, required)) return ["ERR ARG"];
    const rid = parseName(args.id);
    const crew = parseName(args.crew);
    const klass = decodeChoice(args.class, CLASSES);
    const values = ["speed", "handling", "nitro"].map((key) => parseInteger(args[key], 0, 100));
    if (rid === null || crew === null || klass === null || values.some((v) => v === null)) {
      return ["ERR ARG"];
    }
    if (registry.find(rid) !== undefined) return ["ERR EXISTS"];
    if (registry.count() >= registry.limit()) return ["ERR LIMIT"];
    journal.record("REGISTER " + rid, registry.snapshot());
    const racer = createRacer({ rid, crew, klass, speed: values[0], handling: values[1], nitro: values[2] });
    registry.add(racer);
    return ["OK REGISTER id=" + rid + " class=" + klass + " speed=" + racer.speed
      + " handling=" + racer.handling + " nitro=" + racer.nitro
      + " count=" + registry.count()];
  }

  function tune(args) {
    const required = ["id", "stat", "delta"];
    if (missing(args, required) || rejectExtra(args, required)) return ["ERR ARG"];
    const rid = parseName(args.id);
    const stat = decodeChoice(args.stat, STATS);
    const delta = parseInteger(args.delta, -20, 20);
    const racer = rid === null ? undefined : registry.find(rid);
    if (stat === null || delta === null) return ["ERR ARG"];
    if (racer === undefined) return ["ERR NOT_FOUND"];
    journal.record("TUNE " + rid, registry.snapshot());
    const value = clampStat(getStat(racer, stat) + delta);
    setStat(racer, stat, value);
    return ["OK TUNE id=" + rid + " stat=" + stat + " value=" + value];
  }

  function run(args) {
    const required = ["id", "route", "traffic", "heat"];
    if (missing(args, required) || rejectExtra(args, required)) return ["ERR ARG"];
    const rid = parseName(args.id);
    const route = decodeChoice(args.route, ROUTES);
    const traffic = parseInteger(args.traffic, 0, 10);
    const heat = parseInteger(args.heat, 0, 10);
    const racer = rid === null ? undefined : registry.find(rid);
    if (route === null || traffic === null || heat === null) return ["ERR ARG"];
    if (racer === undefined) return ["ERR NOT_FOUND"];
    journal.record("RUN " + rid, registry.snapshot());
    const busted = bustedOn(racer, route, traffic, heat);
    let score = routeScore(racer, route, traffic, heat);
    if (busted) score = 0;
    registry.record(racer, score, busted);
    racer.runs += 1;
    racer.total += score;
    if (score > racer.best) racer.best = score;
    racer.busts += busted;
    racer.lastScore = score;
    return ["OK RUN id=" + rid + " route=" + route + " score=" + score
      + " busted=" + busted + " total=" + racer.total];
  }

  function undo(args) {
    if (Object.keys(args).length > 0) return ["ERR ARG"];
    const label = journal.undo(registry);
    if (label === null) return ["ERR EMPTY"];
    return ["OK UNDO action=" + label + " count=" + registry.count()];
  }

  return { register, tune, run, undo };
}

module.exports = { missing, routeScore, bustedOn, createOperations };
