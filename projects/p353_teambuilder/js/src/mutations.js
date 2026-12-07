"use strict";

const { begin, commit } = require("./history");
const { clamp, isName, isRole, parseBounded } = require("./parser");
const { attackRating, defenseRating } = require("./ranking");
const {
  CAPACITY,
  addAthlete,
  findAthlete,
  makeAthlete,
  removeAthlete,
} = require("./store");

const TRAIN_FEE = 2;
const MAX_UNITS = 20;
const MAX_SKILL = 100;
const REFUND_NUM = 2;
const REFUND_DEN = 5;
const REWARD_WIN = 50;
const REWARD_DRAW = 20;
const REWARD_LOSS = 5;

function cmdScout(state, args) {
  if (args.length < 4 || args.length > 5) {
    return ["ERR SYNTAX"];
  }
  const aid = parseBounded(args[0], 1, 9999);
  if (aid === null) {
    return ["ERR RANGE"];
  }
  const role = args[1];
  if (!isRole(role)) {
    return ["ERR ROLE"];
  }
  const cost = parseBounded(args[2], 0, 10000);
  const skill = parseBounded(args[3], 0, MAX_SKILL);
  if (cost === null || skill === null) {
    return ["ERR RANGE"];
  }
  let name = `P${aid}`;
  if (args.length === 5) {
    name = args[4];
    if (!isName(name)) {
      return ["ERR SYNTAX"];
    }
  }
  if (findAthlete(state, aid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (state.roster.length >= CAPACITY) {
    return ["ERR CAPACITY"];
  }
  if (cost > state.budget) {
    return ["ERR BUDGET"];
  }
  begin(state, "SCOUT", String(aid));
  state.budget -= cost;
  addAthlete(state, makeAthlete(aid, name, role, cost, skill));
  state.tick += 1;
  commit(state);
  return [`OK SCOUT ${aid} budget=${state.budget}`];
}

function trainGain(skill) {
  return 1 + Math.floor((MAX_SKILL - skill) / 25);
}

function cmdTrain(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const aid = parseBounded(args[0], 1, 9999);
  const units = parseBounded(args[1], 1, MAX_UNITS);
  if (aid === null || units === null) {
    return ["ERR RANGE"];
  }
  const athlete = findAthlete(state, aid);
  if (athlete === null) {
    return ["ERR NO_ID"];
  }
  const fee = units * TRAIN_FEE;
  if (fee > state.budget) {
    return ["ERR BUDGET"];
  }
  begin(state, "TRAIN", String(aid));
  state.budget -= fee;
  let done = 0;
  while (done < units && athlete.skill < MAX_SKILL) {
    athlete.skill = clamp(athlete.skill + trainGain(athlete.skill), 0, MAX_SKILL);
    done += 1;
  }
  state.tick += 1;
  commit(state);
  return [`OK TRAIN ${aid} skill=${athlete.skill} cost=${fee}`];
}

function cmdCut(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const aid = parseBounded(args[0], 1, 9999);
  if (aid === null) {
    return ["ERR RANGE"];
  }
  const athlete = findAthlete(state, aid);
  if (athlete === null) {
    return ["ERR NO_ID"];
  }
  const refund = Math.floor((athlete.cost * REFUND_NUM) / REFUND_DEN);
  begin(state, "CUT", String(aid));
  removeAthlete(state, aid);
  state.budget += refund;
  state.tick += 1;
  commit(state);
  return [`OK CUT ${aid} refund=${refund}`];
}

function cmdMatch(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const power = parseBounded(args[0], 1, 100);
  const defense = parseBounded(args[1], 1, 100);
  if (power === null || defense === null) {
    return ["ERR RANGE"];
  }
  if (state.roster.length === 0) {
    return ["ERR EMPTY"];
  }
  const atk = attackRating(state);
  const dfn = defenseRating(state);
  begin(state, "MATCH", `${power}/${defense}`);
  state.tick += 1;
  const ours = Math.floor((atk * 3) / (defense + 60));
  const theirs = Math.floor((power * 3) / (dfn + 60));
  let result = "LOSS";
  let points = 0;
  let reward = REWARD_LOSS;
  if (ours > theirs) {
    result = "WIN";
    points = 3;
    reward = REWARD_WIN;
  } else if (ours === theirs) {
    result = "DRAW";
    points = 1;
    reward = REWARD_DRAW;
  }
  state.budget += reward;
  state.matches.push([state.tick, power, defense, ours, theirs, result, points]);
  for (const athlete of state.roster) {
    athlete.matches += 1;
  }
  commit(state);
  return [
    `OK MATCH ours=${ours} theirs=${theirs} result=${result} ` +
      `points=${points} budget=${state.budget}`,
  ];
}

const HANDLERS = {
  SCOUT: cmdScout,
  TRAIN: cmdTrain,
  CUT: cmdCut,
  MATCH: cmdMatch,
};

module.exports = {
  TRAIN_FEE,
  MAX_UNITS,
  MAX_SKILL,
  cmdScout,
  trainGain,
  cmdTrain,
  cmdCut,
  cmdMatch,
  HANDLERS,
};
