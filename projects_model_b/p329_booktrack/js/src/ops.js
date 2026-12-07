"use strict";

const {
  STATUS_READ,
  STATUS_READING,
  STATUS_WANT,
  createProfile,
  createEntry,
  parseStatus,
  statusName,
} = require("./domain");
const {
  protocolError,
  requireArg,
  parseBoundInt,
  parseChoice,
} = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function hasArg(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function optionalArg(args, key, fallback) {
  return hasArg(args, key) ? args[key] : fallback;
}

function createEngine(repository, journal) {
  const handlers = { PROFILE: profile, ADD: add, READ: read, STATUS: status,
    REMOVE: remove, REPORT: report, ROLLBACK: rollback };

  function execute(command, args) {
    const handler = handlers[command];
    if (handler === undefined) throw protocolError("SYNTAX");
    return handler(args);
  }

  function profile(args) {
    const user = requireArg(args, "user");
    const name = requireArg(args, "name");
    const goal = parseBoundInt(requireArg(args, "goal"), 1, 1000000);
    const old = repository.getProfile(user);
    const built = createProfile(user, name, goal);
    journal.recordProfile(user, old);
    repository.putProfile(built);
    const created = old === undefined ? 1 : 0;
    return `OK PROFILE user=${user} name=${name} goal=${goal} created=${created}`;
  }

  function add(args) {
    const user = requireArg(args, "user");
    const book = requireArg(args, "book");
    const title = requireArg(args, "title");
    const total = parseBoundInt(requireArg(args, "pages"), 1, 1000000);
    const stateToken = optionalArg(args, "state", "want");
    const status = parseStatus(stateToken);
    if (repository.getProfile(user) === undefined) throw protocolError("NOT_FOUND");
    if (repository.getEntry(user, book) !== undefined) throw protocolError("EXISTS");
    const pages = status === STATUS_READ ? total : 0;
    const built = createEntry(user, book, title, total, pages, status);
    journal.recordEntry("add", null, built);
    repository.putEntry(built);
    return `OK ADD user=${user} book=${book} state=${statusName(status)} progress=${pages}/${total}`;
  }

  function read(args) {
    const user = requireArg(args, "user");
    const book = requireArg(args, "book");
    const delta = parseBoundInt(requireArg(args, "delta"), 1, 1000000);
    const entry = repository.getEntry(user, book);
    if (entry === undefined) throw protocolError("NOT_FOUND");
    if (entry.status === STATUS_READ) throw protocolError("STATE");
    const pages = entry.pages + delta;
    if (pages > entry.total) throw protocolError("RANGE");
    const status = pages === entry.total ? STATUS_READ : STATUS_READING;
    const built = { ...entry, pages, status };
    journal.recordEntry("entry", entry, built);
    repository.putEntry(built);
    const finished = status === STATUS_READ ? 1 : 0;
    return `OK READ user=${user} book=${book} state=${statusName(status)} progress=${pages}/${entry.total} finished=${finished}`;
  }

  function status(args) {
    const user = requireArg(args, "user");
    const book = requireArg(args, "book");
    const target = parseStatus(requireArg(args, "state"));
    const entry = repository.getEntry(user, book);
    if (entry === undefined) throw protocolError("NOT_FOUND");
    if (target === entry.status) {
      return `OK STATUS user=${user} book=${book} state=${statusName(entry.status)} progress=${entry.pages}/${entry.total}`;
    }
    let pages;
    if (target === STATUS_READ) pages = entry.total;
    else if (entry.status === STATUS_READ) throw protocolError("STATE");
    else if (target === STATUS_WANT) {
      if (entry.pages !== 0) throw protocolError("STATE");
      pages = 0;
    } else pages = entry.pages;
    const built = { ...entry, pages, status: target };
    journal.recordEntry("entry", entry, built);
    repository.putEntry(built);
    return `OK STATUS user=${user} book=${book} state=${statusName(target)} progress=${pages}/${entry.total}`;
  }

  function remove(args) {
    const user = requireArg(args, "user");
    const book = requireArg(args, "book");
    const entry = repository.getEntry(user, book);
    if (entry === undefined) throw protocolError("NOT_FOUND");
    journal.recordEntry("remove", entry, null);
    repository.removeEntry(user, book);
    return `OK REMOVE user=${user} book=${book}`;
  }

  function report(args) {
    const scope = optionalArg(args, "scope", "user");
    if (scope === "user") {
      const user = requireArg(args, "user");
      if (repository.getProfile(user) === undefined) throw protocolError("NOT_FOUND");
      return metrics.renderUser(user, metrics.userStats(repository, user));
    }
    if (scope === "filter") return reportFilter(args);
    if (scope === "leaderboard") {
      const top = parseBoundInt(optionalArg(args, "top", "5"), 1, 20);
      const rows = search.leaderboard(repository, top);
      const lines = [`OK LEADERBOARD count=${rows.length}`];
      rows.forEach((pair, index) => {
        lines.push(metrics.renderRank(index + 1, pair.profile, pair.stats));
      });
      return lines.join("\n");
    }
    throw protocolError("ARG");
  }

  function reportFilter(args) {
    const user = requireArg(args, "user");
    if (repository.getProfile(user) === undefined) throw protocolError("NOT_FOUND");
    const state = hasArg(args, "state") ? parseStatus(args.state) : null;
    const minimum = parseBoundInt(optionalArg(args, "min", "0"), 0, 1000000);
    const sortKey = parseChoice(optionalArg(args, "sort", "book"), ["book", "title", "progress"]);
    const order = parseChoice(optionalArg(args, "order", "asc"), ["asc", "desc"]);
    const rows = search.filterEntries(repository, user, state, minimum, sortKey, order === "desc");
    const lines = [`OK FILTER user=${user} count=${rows.length}`];
    for (const entry of rows) lines.push(metrics.renderRow(entry));
    return lines.join("\n");
  }

  function rollback(args) {
    const steps = parseBoundInt(requireArg(args, "steps"), 1, 1000);
    let undone = 0;
    while (undone < steps && journal.undo(repository)) undone += 1;
    return `OK ROLLBACK undone=${undone} remaining=${journal.records.length}`;
  }

  return { execute };
}

module.exports = { createEngine };
