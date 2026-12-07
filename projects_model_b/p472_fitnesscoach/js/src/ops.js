"use strict";
const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");
const registry = require("./registry");

function createEngine(reg, log) {
  let step = 0;

  function record(label) {
    step += 1;
    journal.pushSnapshot(log, registry.cloneRegistry(reg), label, step);
  }

  function register(pairs) {
    const client = domain.buildClient(pairs);
    if (Object.prototype.hasOwnProperty.call(reg.clients, client.id)) throw new lexer.CliError("DUP");
    record("REGISTER");
    reg.clients[client.id] = client;
    return ["OK REGISTER id=" + client.id + " goal=" + client.goal + " users=" + registry.clientCount(reg)];
  }

  function addExercise(pairs) {
    const exercise = domain.buildExercise(pairs);
    if (Object.prototype.hasOwnProperty.call(reg.exercises, exercise.id)) throw new lexer.CliError("DUP");
    record("ADDEX");
    reg.exercises[exercise.id] = exercise;
    return ["OK ADDEX id=" + exercise.id + " count=" + registry.exerciseCount(reg)];
  }

  function removeExercise(pairs) {
    lexer.requireKeys(pairs, ["id"]);
    const id = lexer.asId(pairs, "id");
    if (!Object.prototype.hasOwnProperty.call(reg.exercises, id)) throw new lexer.CliError("NOT_FOUND");
    record("REMOVEEX");
    delete reg.exercises[id];
    return ["OK REMOVEEX id=" + id + " count=" + registry.exerciseCount(reg)];
  }

  function plan(pairs) {
    lexer.requireKeys(pairs, ["id", "weeks", "days"]);
    const id = lexer.asId(pairs, "id");
    const weeks = lexer.asInt(pairs, "weeks", 1, 4);
    const days = lexer.asInt(pairs, "days", 1, 5);
    const client = reg.clients[id];
    if (client === undefined) throw new lexer.CliError("NOT_FOUND");
    const pool = registry.usableExercises(reg, client);
    if (!pool.length) throw new lexer.CliError("NO_EXERCISES");
    const cycle = domain.FOCUS[client.goal];
    const lines = ["PLAN user=" + id + " weeks=" + weeks + " days=" + days + " pool=" + pool.length];
    let total = 0;
    for (let index = 0; index < weeks * days; index += 1) {
      const week = Math.floor(index / days) + 1;
      const day = (index % days) + 1;
      const focus = cycle[index % cycle.length];
      const ranked = pool.slice().sort((left, right) =>
        (Number(left.muscle !== focus) - Number(right.muscle !== focus))
        || (right.dur - left.dur)
        || (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
      const picked = ranked.slice(0, 3);
      const minutes = picked.reduce((sum, exercise) => sum + exercise.dur, 0);
      total += minutes;
      const names = picked.map((exercise) => exercise.id).join(",");
      const prescription = domain.PRESCRIBE[client.goal];
      lines.push("DAY w=" + week + " d=" + day + " focus=" + focus + " ex=" + names
        + " min=" + minutes + " sets=" + prescription[0] + " reps=" + prescription[1]);
    }
    lines.push("OK PLAN user=" + id + " days=" + weeks * days + " total=" + total + " pool=" + pool.length);
    record("PLAN");
    client.plan = [weeks, days, total];
    return lines;
  }

  function logSession(pairs) {
    lexer.requireKeys(pairs, ["id", "ex", "reps", "load"]);
    const id = lexer.asId(pairs, "id");
    const exerciseId = lexer.asId(pairs, "ex");
    const reps = lexer.asInt(pairs, "reps", 1, 50);
    const load = lexer.asInt(pairs, "load", 0, 500);
    const client = reg.clients[id];
    if (client === undefined) throw new lexer.CliError("NOT_FOUND");
    const exercise = reg.exercises[exerciseId];
    if (exercise === undefined) throw new lexer.CliError("NOT_FOUND");
    if (!domain.compatible(client, exercise)) throw new lexer.CliError("NOT_ELIGIBLE");
    const volume = reps * load;
    record("LOG");
    client.sessions.push(volume);
    if (client.sessions.length > domain.MAX_SESSIONS) client.sessions.shift();
    client.count += 1;
    client.total += volume;
    client.best = Math.max(client.best, volume);
    client.muscles[exercise.muscle] += volume;
    return ["OK LOG user=" + id + " ex=" + exerciseId + " volume=" + volume
      + " sessions=" + client.count + " total=" + client.total];
  }

  function rollback() {
    const entry = journal.popSnapshot(log);
    if (entry === null) throw new lexer.CliError("NO_HISTORY");
    journal.restoreSnapshot(reg, entry);
    return ["OK ROLLBACK step=" + entry.step + " depth=" + journal.journalDepth(log)];
  }

  return { state: reg, register, addExercise, removeExercise, plan, logSession, rollback };
}

module.exports = { createEngine };
