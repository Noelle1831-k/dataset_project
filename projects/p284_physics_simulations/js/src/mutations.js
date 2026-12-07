"use strict";

const { ParseError, parseInteger, parseId, parseEnvArgs, parseBodyArgs } = require("./parser");
const store = require("./store");
const history = require("./history");

const MAX_BODIES = 200;

function handleEnvCreate(tokens, environments) {
  const args = parseEnvArgs(tokens);
  if (store.getEnvironment(environments, args.envId) !== undefined) {
    throw new ParseError("ENV_EXISTS");
  }
  const env = store.createEnvironment(environments, args.envId, args.width,
    args.height, args.gravity, args.friction);
  return "OK ENV_CREATE " + env.envId;
}

function handleEnvDelete(tokens, environments) {
  if (tokens.length !== 1) {
    throw new ParseError("SYNTAX");
  }
  const envId = parseId(tokens[0]);
  const env = store.getEnvironment(environments, envId);
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  const count = env.bodies.size;
  environments.delete(envId);
  return "OK ENV_DELETE " + envId + " " + count;
}

function handleEnvShow(tokens, environments) {
  if (tokens.length !== 1) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  return "ENV " + env.envId + " " + env.width + " " + env.height + " " +
    env.gravity + " " + env.friction + " " + env.bodies.size + " " + env.tick;
}

function loadForBody(tokens, environments, expected) {
  if (tokens.length < 1) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  if (tokens.length !== expected) {
    throw new ParseError("SYNTAX");
  }
  return env;
}

function handleBodyAdd(tokens, environments) {
  const env = loadForBody(tokens, environments, 7);
  const args = parseBodyArgs(tokens, env);
  if (env.bodies.size >= MAX_BODIES) {
    throw new ParseError("CAPACITY");
  }
  if (store.getBody(env, args.bodyId) !== undefined) {
    throw new ParseError("BODY_EXISTS");
  }
  history.record(env);
  store.addBody(env, new store.Body(args.bodyId, args.mass, args.x,
    args.y, args.vx, args.vy));
  return "OK BODY_ADD " + env.envId + " " + args.bodyId;
}

function handleBodySet(tokens, environments) {
  const env = loadForBody(tokens, environments, 7);
  const args = parseBodyArgs(tokens, env);
  const body = store.getBody(env, args.bodyId);
  if (body === undefined) {
    throw new ParseError("NO_BODY");
  }
  history.record(env);
  body.mass = args.mass;
  body.x = args.x;
  body.y = args.y;
  body.vx = args.vx;
  body.vy = args.vy;
  return "OK BODY_SET " + env.envId + " " + args.bodyId;
}

function handleBodyDel(tokens, environments) {
  const env = loadForBody(tokens, environments, 2);
  const bodyId = parseId(tokens[1]);
  if (store.getBody(env, bodyId) === undefined) {
    throw new ParseError("NO_BODY");
  }
  history.record(env);
  store.removeBody(env, bodyId);
  return "OK BODY_DEL " + env.envId + " " + bodyId;
}

function frictionVelocity(vx, friction) {
  if (vx === 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(vx) * (10000 - friction) / 10000);
  return vx > 0 ? magnitude : -magnitude;
}

function reflectPosition(value, limit) {
  if (value >= 0 && value <= limit) {
    return { position: value, direction: 1 };
  }
  const negative = value < 0;
  if (negative) {
    value = -value;
  }
  const period = 2 * limit;
  const quotient = Math.floor(value / period);
  const remainder = value - quotient * period;
  let position = 0;
  let flips = 0;
  if (remainder === 0) {
    flips = 2 * quotient - 1;
  } else if (remainder <= limit) {
    position = remainder;
    flips = 2 * quotient;
  } else {
    position = period - remainder;
    flips = 2 * quotient + 1;
  }
  if (negative) {
    flips += 1;
  }
  return { position: position, direction: flips % 2 === 1 ? -1 : 1 };
}

function advanceBody(body, env) {
  body.vy += env.gravity;
  body.vx = frictionVelocity(body.vx, env.friction);
  body.x += body.vx;
  body.y += body.vy;
  const sx = reflectPosition(body.x, env.width);
  const sy = reflectPosition(body.y, env.height);
  body.x = sx.position;
  body.y = sy.position;
  if (sx.direction < 0) {
    body.vx = -body.vx;
  }
  if (sy.direction < 0) {
    body.vy = -body.vy;
  }
}

function handleStep(tokens, environments) {
  if (tokens.length !== 2) {
    throw new ParseError("SYNTAX");
  }
  const env = store.getEnvironment(environments, parseId(tokens[0]));
  if (env === undefined) {
    throw new ParseError("NO_ENV");
  }
  const ticks = parseInteger(tokens[1], 1, 1000);
  history.record(env);
  for (let step = 0; step < ticks; step += 1) {
    for (const body of env.bodies.values()) {
      advanceBody(body, env);
    }
    env.tick += 1;
  }
  return "OK STEP " + env.envId + " " + env.tick;
}

function handleBody(tokens, environments, subcommand) {
  if (subcommand === "ADD") {
    return handleBodyAdd(tokens, environments);
  }
  if (subcommand === "SET") {
    return handleBodySet(tokens, environments);
  }
  if (subcommand === "DEL") {
    return handleBodyDel(tokens, environments);
  }
  throw new ParseError("UNKNOWN");
}

module.exports = {
  MAX_BODIES,
  handleEnvCreate,
  handleEnvDelete,
  handleEnvShow,
  handleBodyAdd,
  handleBodySet,
  handleBodyDel,
  handleBody,
  handleStep,
  frictionVelocity,
  reflectPosition,
  advanceBody
};
