"use strict";

const fs = require("fs");
const { STATUSES } = require("./domain");
const {
  splitCommand,
  decodeInt,
  decodeToken,
  decodeRole,
  exactKeys,
  optionalKeys,
} = require("./lexer");
const { createEngine } = require("./ops");
const {
  filterQuests,
  filterMembers,
  sortQuests,
  sortMembers,
  bounded,
} = require("./search");
const {
  summaryLines,
  questLines,
  memberLines,
  questDetailLines,
  historyLines,
} = require("./metrics");

function decodeEnum(raw, allowed) {
  if (typeof raw !== "string") {
    return { value: "", error: "BAD_ARG" };
  }
  const value = raw.toLowerCase();
  if (!allowed.includes(value)) {
    return { value: "", error: "BAD_ARG" };
  }
  return { value, error: null };
}

function handleReport(engine, args) {
  const rawView = args.view === undefined ? "" : args.view;
  const viewResult = decodeEnum(rawView, ["summary", "quests", "members", "quest", "history"]);
  if (viewResult.error !== null) {
    return { lines: null, error: viewResult.error };
  }
  const optional = ["status", "role", "min_difficulty", "sort", "limit", "id", "min_points"];
  const keyError = optionalKeys(args, ["view"], optional);
  if (keyError !== null) {
    return { lines: null, error: keyError };
  }
  if (viewResult.value === "summary") {
    const summaryError = exactKeys(args, ["view"]);
    if (summaryError !== null) {
      return { lines: null, error: summaryError };
    }
    return { lines: summaryLines(engine), error: null };
  }
  const roleMap = {};
  for (const member of Object.values(engine.state.members)) {
    roleMap[member.memberId] = member.role;
  }
  if (viewResult.value === "history") {
    const historyError = optionalKeys(args, ["view"], ["limit"]);
    if (historyError !== null) {
      return { lines: null, error: historyError };
    }
    let limit = null;
    if (args.limit !== undefined) {
      const decoded = decodeInt(args.limit, 1, 80);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      limit = decoded.value;
    }
    return { lines: historyLines(engine.journal.historyRows(limit)), error: null };
  }
  if (viewResult.value === "quest") {
    const questError = optionalKeys(args, ["view"], ["id"]);
    if (questError !== null || args.id === undefined) {
      return { lines: null, error: "SYNTAX" };
    }
    const decoded = decodeToken(args.id, 16);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    const item = engine.repo.quest(decoded.value);
    if (item === null) {
      return { lines: null, error: "NOT_FOUND" };
    }
    const rows = engine.repo.questRows().filter((row) => row.id === decoded.value);
    return { lines: questDetailLines(rows[0]), error: null };
  }
  let limit = null;
  if (args.limit !== undefined) {
    const decoded = decodeInt(args.limit, 1, 20);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    limit = decoded.value;
  }
  let role = null;
  if (args.role !== undefined) {
    const decoded = decodeRole(args.role);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    role = decoded.value;
  }
  if (viewResult.value === "quests") {
    let status = null;
    if (args.status !== undefined) {
      const decoded = decodeEnum(args.status, STATUSES);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      status = decoded.value;
    }
    let floor = null;
    if (args.min_difficulty !== undefined) {
      const decoded = decodeInt(args.min_difficulty, 1, 5);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      floor = decoded.value;
    }
    let mode = "id";
    if (args.sort !== undefined) {
      const decoded = decodeEnum(args.sort, ["id", "status", "reward", "progress", "difficulty"]);
      if (decoded.error !== null) {
        return { lines: null, error: decoded.error };
      }
      mode = decoded.value;
    }
    let rows = filterQuests(engine.repo.questRows(), roleMap, status, role, floor);
    rows = bounded(sortQuests(rows, mode), limit);
    return { lines: questLines(rows), error: null };
  }
  let minPoints = null;
  if (args.min_points !== undefined) {
    const decoded = decodeInt(args.min_points, 0, 100000);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    minPoints = decoded.value;
  }
  let mode = "id";
  if (args.sort !== undefined) {
    const decoded = decodeEnum(args.sort, ["id", "points", "completed", "active"]);
    if (decoded.error !== null) {
      return { lines: null, error: decoded.error };
    }
    mode = decoded.value;
  }
  let rows = filterMembers(engine.repo.memberRows(), role, minPoints);
  rows = bounded(sortMembers(rows, mode), limit);
  return { lines: memberLines(rows), error: null };
}

function dispatch(engine, command, args) {
  if (command === "INIT") {
    const keyError = exactKeys(args, ["party", "capacity"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const party = decodeToken(args.party, 24);
    const capacity = decodeInt(args.capacity, 1, 12);
    if (party.error !== null) {
      return { lines: null, error: party.error, stop: false };
    }
    if (capacity.error !== null) {
      return { lines: null, error: capacity.error, stop: false };
    }
    const data = engine.initParty(party.value, capacity.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "REGISTER") {
    const keyError = exactKeys(args, ["member", "name", "role"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const memberId = decodeToken(args.member, 16);
    const name = decodeToken(args.name, 24);
    const role = decodeRole(args.role);
    const error = memberId.error || name.error || role.error;
    if (error !== null) {
      return { lines: null, error, stop: false };
    }
    const data = engine.registerMember(memberId.value, name.value, role.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "QUEST") {
    const keyError = exactKeys(args, ["quest", "title", "difficulty", "reward"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const questId = decodeToken(args.quest, 16);
    const title = decodeToken(args.title, 24);
    const difficulty = decodeInt(args.difficulty, 1, 5);
    const reward = decodeInt(args.reward, 10, 500);
    const error = questId.error || title.error || difficulty.error || reward.error;
    if (error !== null) {
      return { lines: null, error, stop: false };
    }
    const data = engine.createQuest(questId.value, title.value, difficulty.value, reward.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "ASSIGN") {
    const keyError = exactKeys(args, ["quest", "member"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const questId = decodeToken(args.quest, 16);
    const memberId = decodeToken(args.member, 16);
    const error = questId.error || memberId.error;
    if (error !== null) {
      return { lines: null, error, stop: false };
    }
    const data = engine.assignMember(questId.value, memberId.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "ADVANCE") {
    const keyError = exactKeys(args, ["quest", "points"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const questId = decodeToken(args.quest, 16);
    const points = decodeInt(args.points, 1, 100);
    const error = questId.error || points.error;
    if (error !== null) {
      return { lines: null, error, stop: false };
    }
    const data = engine.advanceQuest(questId.value, points.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "ROLLBACK") {
    const keyError = exactKeys(args, ["steps"]);
    if (keyError !== null) {
      return { lines: null, error: keyError, stop: false };
    }
    const steps = decodeInt(args.steps, 1, 8);
    if (steps.error !== null) {
      return { lines: null, error: steps.error, stop: false };
    }
    const data = engine.rollback(steps.value);
    return { lines: data.lines, error: data.code, stop: false };
  }
  if (command === "REPORT") {
    const report = handleReport(engine, args);
    return { lines: report.lines, error: report.error, stop: false };
  }
  return { lines: null, error: "UNKNOWN_CMD", stop: false };
}

function run() {
  const engine = createEngine();
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const line = lines[index].trim();
    if (line === "") {
      continue;
    }
    const parsed = splitCommand(line);
    if (parsed === null || parsed.error !== null) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (parsed.cmd === "EXIT" || parsed.cmd === "QUIT") {
      if (Object.keys(parsed.args).length > 0) {
        console.log("ERR SYNTAX");
        continue;
      }
      console.log("BYE");
      return;
    }
    const outcome = dispatch(engine, parsed.cmd, parsed.args);
    if (outcome.error !== null) {
      console.log(`ERR ${outcome.error}`);
    } else {
      for (let i = 0; i < outcome.lines.length; i += 1) {
        console.log(outcome.lines[i]);
      }
    }
    if (outcome.stop) {
      return;
    }
  }
}

if (require.main === module) {
  run();
}

module.exports = { run, dispatch, handleReport };
