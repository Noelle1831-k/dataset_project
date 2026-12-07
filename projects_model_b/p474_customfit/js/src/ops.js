"use strict";

const { createUser, createSession, createPlan, eligibleExercises, seedOf } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { readInt, readChoice, validId } = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

const PROFILE_FIELDS = ["level", "goal", "days", "minutes", "equipment", "adherence"];

function checkKeys(args, required, optional = []) {
  const allowed = new Set(required.concat(optional));
  for (const key of Object.keys(args)) {
    if (!allowed.has(key)) {
      return "FIELD";
    }
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      return "VALUE";
    }
  }
  return "";
}

function profileValues(args) {
  const checks = [
    ["level", 1, 5], ["minutes", 20, 120], ["days", 2, 7],
  ];
  const values = {};
  for (const [key, low, high] of checks) {
    const decoded = readInt(args[key], low, high);
    if (decoded.code) {
      return { values: null, code: decoded.code };
    }
    values[key] = decoded.value;
  }
  const goal = readChoice(args.goal, ["strength", "endurance", "weight_loss", "mobility"]);
  if (goal.code) {
    return { values: null, code: goal.code };
  }
  const equipment = readChoice(args.equipment, ["bodyweight", "basic", "gym"]);
  if (equipment.code) {
    return { values: null, code: equipment.code };
  }
  values.goal = goal.value;
  values.equipment = equipment.value;
  return { values, code: "" };
}

function planSessions(user) {
  const pool = eligibleExercises(user.goal, user.level, user.equipment);
  if (pool.length === 0) {
    return null;
  }
  const count = Math.min(4, 2 + (user.minutes >= 60 ? 1 : 0) + (user.level >= 4 ? 1 : 0));
  const seed = seedOf(user.userId);
  const sessions = [];
  for (let day = 1; day <= user.days; day += 1) {
    const chosen = [];
    for (let slot = 0; slot < count; slot += 1) {
      let index = (seed + 3 * day + 5 * slot) % pool.length;
      let hops = 0;
      while (hops < pool.length && chosen.some((item) => item.code === pool[index].code)) {
        index = (index + 1) % pool.length;
        hops += 1;
      }
      chosen.push(pool[index]);
    }
    const load = chosen.reduce((sum, item) => sum + item.load, user.minutes / 10 | 0) + 0;
    sessions.push(createSession(day, user.minutes, load, chosen.map((item) => item.code).join("+")));
  }
  return sessions;
}

function createEngine() {
  const repo = createRegistry();
  const journal = createJournal();

  function execute(command, args) {
    if (command === "REGISTER") return register(args);
    if (command === "UPDATE") return update(args);
    if (command === "REMOVE") return removeUser(args);
    if (command === "GENERATE") return generate(args);
    if (command === "FILTER") return search.filterUsers(repo, args);
    if (command === "LEADERBOARD") return search.leaderboard(repo, args);
    if (command === "REPORT") return metrics.reportUser(repo, args);
    if (command === "ROLLBACK") return rollback(args);
    return ["ERR UNKNOWN"];
  }

  function register(args) {
    const code = checkKeys(args, ["user", "level", "goal", "days", "minutes", "equipment"], ["adherence"]);
    if (code) return ["ERR " + code];
    if (!validId(args.user)) return ["ERR VALUE"];
    const decoded = profileValues(args);
    if (decoded.code) return ["ERR " + decoded.code];
    const adherence = readInt(args.adherence === undefined ? "0" : args.adherence, 0, 100);
    if (adherence.code) return ["ERR " + adherence.code];
    if (repo.has(args.user)) return ["ERR EXISTS"];
    journal.record(repo, "register");
    repo.add(createUser(args.user, decoded.values.level, decoded.values.goal,
      decoded.values.days, decoded.values.minutes, decoded.values.equipment, adherence.value));
    return ["OK REGISTERED " + args.user];
  }

  function update(args) {
    const code = checkKeys(args, ["user"], PROFILE_FIELDS);
    if (code) return ["ERR " + code];
    if (Object.keys(args).length < 2) return ["ERR VALUE"];
    if (!validId(args.user)) return ["ERR VALUE"];
    const user = repo.getUser(args.user);
    if (!user) return ["ERR NOT_FOUND"];
    const parsed = {};
    for (const field of PROFILE_FIELDS) {
      if (!Object.prototype.hasOwnProperty.call(args, field)) continue;
      let decoded;
      if (field === "level") decoded = readInt(args[field], 1, 5);
      else if (field === "days") decoded = readInt(args[field], 2, 7);
      else if (field === "minutes") decoded = readInt(args[field], 20, 120);
      else if (field === "adherence") decoded = readInt(args[field], 0, 100);
      else if (field === "goal") decoded = readChoice(args[field], ["strength", "endurance", "weight_loss", "mobility"]);
      else decoded = readChoice(args[field], ["bodyweight", "basic", "gym"]);
      if (decoded.code) return ["ERR " + decoded.code];
      parsed[field] = decoded.value;
    }
    journal.record(repo, "update");
    let profileChanged = false;
    for (const field of Object.keys(parsed)) {
      user[field] = parsed[field];
      if (field !== "adherence") profileChanged = true;
    }
    if (profileChanged) user.revision += 1;
    return ["OK UPDATED " + args.user + " fields=" + Object.keys(parsed).length];
  }

  function removeUser(args) {
    const code = checkKeys(args, ["user"]);
    if (code) return ["ERR " + code];
    if (!validId(args.user)) return ["ERR VALUE"];
    if (!repo.has(args.user)) return ["ERR NOT_FOUND"];
    journal.record(repo, "remove");
    repo.remove(args.user);
    return ["OK REMOVED " + args.user];
  }

  function generate(args) {
    const code = checkKeys(args, ["user"]);
    if (code) return ["ERR " + code];
    if (!validId(args.user)) return ["ERR VALUE"];
    const user = repo.getUser(args.user);
    if (!user) return ["ERR NOT_FOUND"];
    const planId = "P" + String(repo.peekNextPlan()).padStart(4, "0");
    const sessions = planSessions(user);
    if (!sessions) return ["ERR EMPTY"];
    journal.record(repo, "generate");
    repo.allocatePlanId();
    const plan = createPlan(planId, user.revision);
    plan.sessions = sessions;
    plan.restDays = 7 - user.days;
    plan.weeklyMinutes = user.minutes * user.days;
    plan.totalLoad = sessions.reduce((sum, session) => sum + session.load, 0);
    user.plan = plan;
    const lines = ["OK PLAN " + planId + " user=" + args.user + " sessions=" + sessions.length +
      " rest=" + plan.restDays + " weekly=" + plan.weeklyMinutes + " load=" + plan.totalLoad];
    for (const session of plan.sessions) {
      lines.push("DAY " + session.day + " min=" + session.minutes + " load=" +
        session.load + " " + session.routine);
    }
    return lines;
  }

  function rollback(args) {
    const code = checkKeys(args, [], ["steps"]);
    if (code) return ["ERR " + code];
    const decoded = readInt(args.steps === undefined ? "1" : args.steps, 1, 20);
    if (decoded.code) return ["ERR " + decoded.code];
    const applied = journal.rollback(repo, decoded.value);
    if (applied === null) return ["ERR RANGE"];
    return ["OK ROLLBACK steps=" + applied + " users=" + repo.count()];
  }

  return { execute, repo };
}

module.exports = { createEngine };
