// stdin-to-stdout command dispatcher for the Quest Companion engine.
const fs = require("fs");
const {
  MAX_ID,
  MAX_TITLE,
  MAX_CATEGORY,
  MAX_DESC,
  tokenize,
  parseNumber,
  validText,
  commandOf,
  countIs,
  errorLine,
} = require("./parser");
const { newState, resetState, findQuest } = require("./store");
const {
  createQuest,
  attachObjective,
  completeObjective,
  mutationResult,
} = require("./mutations");
const { undo } = require("./history");
const { queryList, detailLines } = require("./query");
const { rankLines } = require("./ranking");
const { statsLine } = require("./analytics");

function routeQuery(state, tokens) {
  if (tokens.length < 2) {
    return [errorLine("SYNTAX")];
  }
  const mode = tokens[1];
  if (mode === "ALL" || mode === "OPEN" || mode === "DONE") {
    if (tokens.length !== 2) {
      return [errorLine("SYNTAX")];
    }
    return queryList(state, mode);
  }
  if (mode === "CAT") {
    if (tokens.length !== 3) {
      return [errorLine("SYNTAX")];
    }
    if (!validText(tokens[2], MAX_CATEGORY)) {
      return [errorLine("ARG")];
    }
    return queryList(state, "CAT", tokens[2]);
  }
  if (mode === "ID") {
    if (tokens.length !== 3) {
      return [errorLine("SYNTAX")];
    }
    const questId = parseNumber(tokens[2], 1, MAX_ID);
    if (questId === null) {
      return [errorLine("ARG")];
    }
    const lines = detailLines(state, questId);
    return lines === undefined ? [errorLine("NO_QUEST")] : lines;
  }
  return [errorLine("MODE")];
}

function runCommand(state, tokens) {
  const command = commandOf(tokens);
  if (command === "INIT") {
    if (!countIs(tokens, 1)) {
      return [errorLine("SYNTAX")];
    }
    resetState(state);
    return ["OK INIT"];
  }
  if (command === "QUEST") {
    if (!countIs(tokens, 6)) {
      return [errorLine("SYNTAX")];
    }
    const questId = parseNumber(tokens[1], 1, MAX_ID);
    const difficulty = parseNumber(tokens[4], 1, 5);
    const reward = parseNumber(tokens[5], 0, 10000);
    if (questId === null || difficulty === null || reward === null) {
      return [errorLine("ARG")];
    }
    if (!validText(tokens[2], MAX_TITLE) || !validText(tokens[3], MAX_CATEGORY)) {
      return [errorLine("ARG")];
    }
    const code = createQuest(state, questId, tokens[2], tokens[3], difficulty, reward);
    return code === null ? [`OK QUEST ${questId}`] : [errorLine(code)];
  }
  if (command === "OBJ") {
    if (!countIs(tokens, 4)) {
      return [errorLine("SYNTAX")];
    }
    const questId = parseNumber(tokens[1], 1, MAX_ID);
    const weight = parseNumber(tokens[2], 1, 100);
    if (questId === null || weight === null) {
      return [errorLine("ARG")];
    }
    if (!validText(tokens[3], MAX_DESC)) {
      return [errorLine("ARG")];
    }
    const code = attachObjective(state, questId, weight, tokens[3]);
    if (code !== null) {
      return [errorLine(code)];
    }
    const quest = findQuest(state, questId);
    return [`OK OBJ ${questId} ${quest.objectives.length}`];
  }
  if (command === "DO") {
    if (!countIs(tokens, 3)) {
      return [errorLine("SYNTAX")];
    }
    const questId = parseNumber(tokens[1], 1, MAX_ID);
    const index = parseNumber(tokens[2], 1, 1000);
    if (questId === null || index === null) {
      return [errorLine("ARG")];
    }
    const code = completeObjective(state, questId, index);
    if (code !== null) {
      return [errorLine(code)];
    }
    const result = mutationResult(state, questId);
    return [`OK DO ${questId} ${index} ${result[0]} ${result[1]}`];
  }
  if (command === "UNDO") {
    if (!countIs(tokens, 1)) {
      return [errorLine("SYNTAX")];
    }
    const entry = undo(state);
    return entry === undefined ? [errorLine("EMPTY")] : [`OK UNDO ${entry.kind} ${entry.id}`];
  }
  if (command === "QUERY") {
    return routeQuery(state, tokens);
  }
  if (command === "RANK") {
    if (!countIs(tokens, 2)) {
      return [errorLine("SYNTAX")];
    }
    const limit = parseNumber(tokens[1], 1, 500);
    return limit === null ? [errorLine("ARG")] : rankLines(state, limit);
  }
  if (command === "STATS") {
    if (!countIs(tokens, 1)) {
      return [errorLine("SYNTAX")];
    }
    return [statsLine(state)];
  }
  return [errorLine("SYNTAX")];
}

function main() {
  let text = "";
  try {
    text = fs.readFileSync(0, "utf8");
  } catch (error) {
    text = "";
  }
  const lines = text.split(/\r\n|\n|\r/);
  const output = [];
  const state = newState();
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      output.push(errorLine("SYNTAX"));
      continue;
    }
    const result = runCommand(state, tokens);
    for (const item of result) {
      output.push(item);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();

module.exports = { runCommand, routeQuery, main };
