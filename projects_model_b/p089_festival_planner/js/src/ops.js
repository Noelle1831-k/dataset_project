"use strict";

const { createArtist, parseStatus, clamp } = require("./domain");
const { requireArgs, rejectUnknown, parseIntArg, ProtocolError } = require("./lexer");
const {
  resetRegistry, findArtist, findArtistIndex, addArtist, removeArtist,
  activeArtists, activeSum, genreCount,
} = require("./registry");
const {
  resetJournal, captureSnapshot, recordEntry, rollbackJournal,
} = require("./journal");

const ok = (lines) => ({ ok: true, lines, stop: false });

function ensureReady(registry) {
  if (!registry.initialized) {
    throw new ProtocolError("STATE");
  }
}

function resolveChanges(parsed) {
  const changes = {};
  if (Object.prototype.hasOwnProperty.call(parsed.args, "fee")) {
    changes.fee = parseIntArg(parsed, "fee", 0, 1000000000);
  }
  if (Object.prototype.hasOwnProperty.call(parsed.args, "draw")) {
    changes.draw = parseIntArg(parsed, "draw", 0, 10000000);
  }
  if (Object.prototype.hasOwnProperty.call(parsed.args, "status")) {
    changes.status = parseStatus(parsed.args.status);
  }
  return changes;
}

function applyInit(registry, journal, parsed) {
  rejectUnknown(parsed, ["budget", "capacity", "weather", "competition"]);
  requireArgs(parsed, ["budget", "capacity", "weather", "competition"]);
  const budget = parseIntArg(parsed, "budget", 0, 1000000000);
  const capacity = parseIntArg(parsed, "capacity", 1, 1000000);
  const weather = parseIntArg(parsed, "weather", 0, 100);
  const competition = parseIntArg(parsed, "competition", 0, 100);
  resetRegistry(registry, budget, capacity, weather, competition);
  resetJournal(journal);
  recordEntry(journal, "INIT", `capacity=${capacity}`);
  return ok([`OK INIT budget=${budget} capacity=${capacity} weather=${weather} competition=${competition}`]);
}

function applyBook(registry, journal, parsed) {
  ensureReady(registry);
  rejectUnknown(parsed, ["id", "name", "genre", "fee", "draw"]);
  requireArgs(parsed, ["id", "name", "genre", "fee", "draw"]);
  const fee = parseIntArg(parsed, "fee", 0, 1000000000);
  const draw = parseIntArg(parsed, "draw", 0, 10000000);
  const artist = createArtist(parsed.args.id, parsed.args.name, parsed.args.genre, fee, draw);
  if (findArtist(registry, artist.id) !== undefined) {
    throw new ProtocolError("DUPLICATE");
  }
  captureSnapshot(journal, registry);
  addArtist(registry, artist);
  recordEntry(journal, "BOOK", `id=${artist.id}`);
  return ok([`OK BOOK id=${artist.id} lineup=${registry.artists.length}`]);
}

function applyUpdate(registry, journal, parsed) {
  ensureReady(registry);
  rejectUnknown(parsed, ["id", "fee", "draw", "status"]);
  requireArgs(parsed, ["id"]);
  const index = findArtistIndex(registry, parsed.args.id);
  if (index < 0) {
    throw new ProtocolError("NOT_FOUND");
  }
  const changes = resolveChanges(parsed);
  if (Object.keys(changes).length === 0) {
    throw new ProtocolError("ARG");
  }
  captureSnapshot(journal, registry);
  Object.assign(registry.artists[index], changes);
  recordEntry(journal, "UPDATE", `id=${parsed.args.id}`);
  const artist = registry.artists[index];
  return ok([`OK UPDATE id=${artist.id} fee=${artist.fee} draw=${artist.draw} status=${artist.status}`]);
}

function applyRemove(registry, journal, parsed) {
  ensureReady(registry);
  rejectUnknown(parsed, ["id"]);
  requireArgs(parsed, ["id"]);
  if (findArtistIndex(registry, parsed.args.id) < 0) {
    throw new ProtocolError("NOT_FOUND");
  }
  captureSnapshot(journal, registry);
  removeArtist(registry, parsed.args.id);
  recordEntry(journal, "REMOVE", `id=${parsed.args.id}`);
  return ok([`OK REMOVE id=${parsed.args.id} lineup=${registry.artists.length}`]);
}

function applyRun(registry, journal, parsed) {
  ensureReady(registry);
  rejectUnknown(parsed, ["tickets", "price", "promo"]);
  requireArgs(parsed, ["tickets", "price", "promo"]);
  const tickets = parseIntArg(parsed, "tickets", 0, 1000000);
  const price = parseIntArg(parsed, "price", 0, 1000);
  const promo = parseIntArg(parsed, "promo", 0, 1000000);
  const active = activeArtists(registry);
  if (!active.length) {
    throw new ProtocolError("EMPTY");
  }
  captureSnapshot(journal, registry);
  const factor = 100 + registry.weather - registry.competition;
  const demand = Math.floor((activeSum(registry, "draw") * factor) / 100) + promo * 5;
  const attendance = Math.min(registry.capacity, tickets, demand);
  const revenue = attendance * price;
  const cost = activeSum(registry, "fee") + promo * 3 + attendance * 2;
  const profit = revenue - cost;
  registry.budget += profit;
  registry.totalRevenue += revenue;
  registry.totalCost += cost;
  registry.day += 1;
  registry.lastAttendance = attendance;
  const ratio = Math.floor((attendance * 100) / registry.capacity);
  let satisfaction = 40 + Math.floor(registry.weather / 2) - Math.floor(registry.competition / 3);
  satisfaction += Math.min(30, genreCount(registry) * 6) + Math.min(20, Math.floor(ratio / 5));
  satisfaction = clamp(satisfaction, 0, 100);
  registry.lastSatisfaction = satisfaction;
  let alert = "none";
  if (registry.budget < 0) alert = "bankrupt";
  else if (satisfaction < 40) alert = "risk";
  else if (attendance === registry.capacity) alert = "soldout";
  else if (registry.competition >= 70) alert = "competition";
  recordEntry(journal, "RUN", `day=${registry.day}`);
  return ok([`OK RUN day=${registry.day} attendance=${attendance} revenue=${revenue} cost=${cost} `
    + `profit=${profit} budget=${registry.budget} satisfaction=${satisfaction} alert=${alert}`]);
}

function applyRollback(registry, journal, parsed) {
  ensureReady(registry);
  rejectUnknown(parsed, ["steps"]);
  requireArgs(parsed, ["steps"]);
  const steps = parseIntArg(parsed, "steps", 1, 1024);
  rollbackJournal(journal, registry, steps);
  recordEntry(journal, "ROLLBACK", `steps=${steps}`);
  return ok([`OK ROLLBACK steps=${steps} day=${registry.day} `
    + `lineup=${registry.artists.length} budget=${registry.budget}`]);
}

module.exports = { applyInit, applyBook, applyUpdate, applyRemove, applyRun, applyRollback };
