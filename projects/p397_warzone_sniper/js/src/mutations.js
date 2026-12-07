"use strict";

const store = require("./store");
const history = require("./history");
const parser = require("./parser");

function parseTargetArgs(args) {
  if (args.length !== 4) {
    return { parsed: null, error: "ERR ARGS" };
  }
  if (!parser.validIdentifier(args[0])) {
    return { parsed: null, error: "ERR ID" };
  }
  const priority = parser.parseInteger(args[1]);
  const distance = parser.parseInteger(args[2]);
  const value = parser.parseInteger(args[3]);
  if (priority === null || distance === null || value === null) {
    return { parsed: null, error: "ERR ARGS" };
  }
  if (!parser.within(priority, 1, 100) || !parser.within(distance, 1, 1500)) {
    return { parsed: null, error: "ERR RANGE" };
  }
  if (!parser.within(value, 0, 10000)) {
    return { parsed: null, error: "ERR RANGE" };
  }
  return {
    parsed: { id: args[0], priority, distance, value }, error: null,
  };
}

function commandInit(args, state, snapshots) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const wind = parser.parseInteger(args[0]);
  const visibility = parser.parseInteger(args[1]);
  if (wind === null || visibility === null) {
    return ["ERR ARGS"];
  }
  if (!parser.within(wind, -20, 20) || !parser.within(visibility, 1, 100)) {
    return ["ERR RANGE"];
  }
  store.resetState(state);
  history.clear(snapshots);
  state.initialized = true;
  state.wind = wind;
  state.visibility = visibility;
  return [`OK INIT wind=${wind} vis=${visibility} ammo=${state.ammo} alert=${state.alert} score=${state.score}`];
}

function commandAdd(args, state, snapshots) {
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (state.failed) {
    return ["ERR FAILED"];
  }
  const result = parseTargetArgs(args);
  if (result.error) {
    return [result.error];
  }
  const target = result.parsed;
  if (store.findTarget(state, target.id) >= 0) {
    return ["ERR DUP"];
  }
  if (state.targets.length >= store.MAX_TARGETS) {
    return ["ERR FULL"];
  }
  history.record(snapshots, state);
  store.addTarget(state, target.id, target.priority, target.distance, target.value);
  return [`OK ADD ${target.id}`];
}

function commandUpdate(args, state, snapshots) {
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (state.failed) {
    return ["ERR FAILED"];
  }
  const result = parseTargetArgs(args);
  if (result.error) {
    return [result.error];
  }
  const target = result.parsed;
  const index = store.findTarget(state, target.id);
  if (index < 0) {
    return ["ERR NOTFOUND"];
  }
  if (state.targets[index].status !== store.ACTIVE) {
    return ["ERR STATE"];
  }
  history.record(snapshots, state);
  state.targets[index].priority = target.priority;
  state.targets[index].distance = target.distance;
  state.targets[index].value = target.value;
  return [`OK UPDATE ${target.id}`];
}

function commandShot(args, state, snapshots) {
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (state.failed) {
    return ["ERR FAILED"];
  }
  if (args.length !== 1 || !parser.validIdentifier(args[0])) {
    return ["ERR ARGS"];
  }
  const index = store.findTarget(state, args[0]);
  if (index < 0) {
    return ["ERR NOTFOUND"];
  }
  const target = state.targets[index];
  if (target.status !== store.ACTIVE) {
    return ["ERR STATE"];
  }
  if (state.ammo <= 0) {
    return ["ERR NOAMMO"];
  }
  history.record(snapshots, state);
  state.ammo -= 1;
  state.shots += 1;
  const drift = Math.floor(Math.abs(state.wind) * target.distance / 100);
  const bonus = Math.floor(state.visibility / 4);
  const effective = target.distance + drift - bonus;
  let prefix;
  if (target.distance <= 1200 && effective <= 1000) {
    let points = target.value + target.priority * 10;
    points -= Math.floor(target.distance / 10) + Math.abs(state.wind) * 5;
    points = Math.max(0, points);
    state.score += points;
    state.hits += 1;
    state.alert = Math.max(0, state.alert - 1);
    target.status = store.NEUTRALIZED;
    prefix = `HIT ${target.id} +${points}`;
  } else {
    state.score = Math.max(0, state.score - 25);
    state.alert += 1;
    if (state.alert >= 5) {
      state.failed = 1;
    }
    prefix = `MISS ${target.id}`;
  }
  return [`${prefix} ammo=${state.ammo} alert=${state.alert} score=${state.score} failed=${state.failed}`];
}

module.exports = {
  parseTargetArgs, commandInit, commandAdd, commandUpdate, commandShot,
};
