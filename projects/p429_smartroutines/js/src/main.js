const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handleEx(state, tokens) {
  if (tokens.length < 2) {
    return ["SYNTAX", []];
  }
  const action = tokens[1];
  if (action === "ADD") {
    const [values, error] = parser.parseExercise(tokens.slice(2));
    if (error !== null) {
      return [error, []];
    }
    const err = mutations.addExercise(state, values);
    return [err, err === null ? [`OK EX ADD ${values.id}`] : []];
  }
  if (action === "UPD") {
    if (tokens.length !== 6 || !parser.validId(tokens[2])) {
      return ["SYNTAX", []];
    }
    const numbers = tokens.slice(3, 6).map(parser.parseInteger);
    if (numbers.some((value) => value === null)) {
      return ["BAD_RANGE", []];
    }
    const [minutes, intensity, calories] = numbers;
    if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 || calories < 0 || calories > 5000) {
      return ["BAD_RANGE", []];
    }
    const err = mutations.updateExercise(state, tokens[2], minutes, intensity, calories);
    return [err, err === null ? [`OK EX UPD ${tokens[2]}`] : []];
  }
  if (action === "DEL") {
    if (tokens.length !== 3 || !parser.validId(tokens[2])) {
      return ["SYNTAX", []];
    }
    const err = mutations.deleteExercise(state, tokens[2]);
    return [err, err === null ? [`OK EX DEL ${tokens[2]}`] : []];
  }
  if (action === "LIST") {
    if (tokens.length > 3) {
      return ["SYNTAX", []];
    }
    if (tokens.length === 3 && !parser.CATEGORIES.has(tokens[2])) {
      return ["BAD_CATEGORY", []];
    }
    return [null, query.exerciseLines(state, tokens.length === 3 ? tokens[2] : undefined)];
  }
  return ["SYNTAX", []];
}

function handleUser(state, tokens) {
  if (tokens.length < 2) {
    return ["SYNTAX", []];
  }
  if (tokens[1] === "SET") {
    const [values, error] = parser.parseProfile(tokens.slice(2));
    if (error !== null) {
      return [error, []];
    }
    const err = mutations.setProfile(state, values);
    return [err, err === null ? [`OK USER SET ${values.id}`] : []];
  }
  if (tokens[1] === "SHOW") {
    if (tokens.length !== 3 || !parser.validId(tokens[2])) {
      return ["SYNTAX", []];
    }
    const user = store.getUser(state, tokens[2]);
    if (user === undefined) {
      return ["USER_NOT_FOUND", []];
    }
    return [null, [query.profileLine(user)]];
  }
  return ["SYNTAX", []];
}

function handleGen(state, tokens) {
  if (tokens.length !== 3 || !parser.validId(tokens[1]) || !parser.validId(tokens[2])) {
    return ["SYNTAX", []];
  }
  const [err, plan] = mutations.generatePlan(state, tokens[1], tokens[2]);
  return err === null ? [null, query.planLines(plan)] : [err, []];
}

function handleLog(state, tokens) {
  if (tokens.length !== 4 || !parser.validId(tokens[1]) || !parser.validId(tokens[2])) {
    return ["SYNTAX", []];
  }
  const minutes = parser.parseInteger(tokens[3]);
  if (minutes === null || minutes < 1 || minutes > 600) {
    return ["BAD_RANGE", []];
  }
  const [err, data] = mutations.logPlan(state, tokens[1], tokens[2], minutes);
  return err === null ? [null, [`LOG ${tokens[2]} ${minutes} ${data.earned}`]] : [err, []];
}

function handleTop(state, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return ["SYNTAX", []];
  }
  const count = parser.parseInteger(tokens[1]);
  if (count === null || count < 1 || count > 50) {
    return ["BAD_RANGE", []];
  }
  let category;
  if (tokens.length === 3) {
    if (!parser.CATEGORIES.has(tokens[2])) {
      return ["BAD_CATEGORY", []];
    }
    category = tokens[2];
  }
  return [null, analytics.topLines(ranking.topExercises(state, count, category))];
}

function handleStats(state, tokens) {
  if (tokens.length === 1) {
    return [null, [analytics.globalStats(state)]];
  }
  if (tokens.length === 2 && parser.validId(tokens[1])) {
    const line = analytics.userStats(state, tokens[1]);
    return line === null ? ["USER_NOT_FOUND", []] : [null, [line]];
  }
  return ["SYNTAX", []];
}

function dispatch(state, tokens) {
  const command = tokens[0];
  if (command === "EX") {
    return handleEx(state, tokens);
  }
  if (command === "USER") {
    return handleUser(state, tokens);
  }
  if (command === "GEN") {
    return handleGen(state, tokens);
  }
  if (command === "LOG") {
    return handleLog(state, tokens);
  }
  if (command === "TOP") {
    return handleTop(state, tokens);
  }
  if (command === "STATS") {
    return handleStats(state, tokens);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["SYNTAX", []];
    }
    const [kind, target] = history.undo(state);
    return kind === null ? [target, []] : [null, [`OK UNDO ${kind} ${target}`]];
  }
  return ["SYNTAX", []];
}

function main() {
  const state = store.makeStore();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const output = [];
  for (const raw of lines) {
    const tokens = parser.splitLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const [err, resultLines] = dispatch(state, tokens);
    if (err !== null) {
      output.push(`ERR ${err}`);
    } else {
      for (const line of resultLines) {
        output.push(line);
      }
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

main();
