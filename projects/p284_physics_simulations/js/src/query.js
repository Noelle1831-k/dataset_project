"use strict";

const { ParseError, parseInteger, parseId } = require("./parser");
const store = require("./store");

const ORDERS = ["id", "x", "y", "speed", "energy"];

function compareId(left, right) {
  if (left.bodyId < right.bodyId) {
    return -1;
  }
  if (left.bodyId > right.bodyId) {
    return 1;
  }
  return 0;
}

function bodyRow(body) {
  return "ROW " + body.bodyId + " " + body.mass + " " + body.x + " " +
    body.y + " " + body.vx + " " + body.vy + " " + body.speed2() + " " +
    body.energy();
}

function findEnv(tokens, environments, expected) {
  if (tokens.length !== expected) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  return env;
}

function queryBody(tokens, environments) {
  const env = findEnv(tokens, environments, 2);
  const body = store.getBody(env, parseId(tokens[1]));
  if (body === undefined) {
    throw new ParseError("NO_BODY");
  }
  return [bodyRow(body)];
}

function queryList(tokens, environments) {
  const env = findEnv(tokens, environments, 3);
  const order = tokens[1];
  if (!ORDERS.includes(order)) {
    throw new ParseError("SYNTAX");
  }
  const limit = parseInteger(tokens[2], 1, 200);
  const bodies = env.bodyList();
  bodies.sort((left, right) => {
    let first = 0;
    if (order === "x") {
      first = left.x - right.x;
    } else if (order === "y") {
      first = left.y - right.y;
    } else if (order === "speed") {
      first = right.speed2() - left.speed2();
    } else if (order === "energy") {
      first = right.energy() - left.energy();
    }
    return first !== 0 ? first : compareId(left, right);
  });
  const selected = bodies.slice(0, limit);
  const rows = selected.map(bodyRow);
  rows.push("END " + rows.length);
  return rows;
}

function queryRange(tokens, environments) {
  const env = findEnv(tokens, environments, 3);
  const low = parseInteger(tokens[1], -1000000, 1000000);
  const high = parseInteger(tokens[2], -1000000, 1000000);
  if (low > high) {
    throw new ParseError("RANGE");
  }
  const bodies = env.bodyList().filter((body) => low <= body.x && body.x <= high);
  bodies.sort((left, right) => {
    const byX = left.x - right.x;
    return byX !== 0 ? byX : compareId(left, right);
  });
  const rows = bodies.map(bodyRow);
  rows.push("END " + rows.length);
  return rows;
}

function handleQuery(tokens, environments, mode) {
  if (mode === "BODY") {
    return queryBody(tokens, environments);
  }
  if (mode === "LIST") {
    return queryList(tokens, environments);
  }
  if (mode === "RANGE") {
    return queryRange(tokens, environments);
  }
  throw new ParseError("UNKNOWN");
}

module.exports = { ORDERS, bodyRow, queryBody, queryList, queryRange, handleQuery };
