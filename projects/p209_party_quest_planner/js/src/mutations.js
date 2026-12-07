"use strict";

const parser = require("./parser");
const store = require("./store");

function cmdMember(state, hist, tokens) {
  if (tokens.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const mid = parser.parseInteger(tokens[1]);
  const power = parser.parseInteger(tokens[4]);
  if (mid === null || power === null) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(mid, 1, parser.MAX_ID)) {
    return ["ERR RANGE"];
  }
  if (!parser.inRange(power, 1, parser.MAX_POWER)) {
    return ["ERR RANGE"];
  }
  const role = parser.roleIndex(tokens[3]);
  if (!parser.validName(tokens[2]) || role < 0) {
    return ["ERR ARG"];
  }
  if (state.members.has(mid)) {
    return ["ERR EXISTS"];
  }
  if (state.members.size >= store.MAX_MEMBERS) {
    return ["ERR CAPACITY"];
  }
  hist.push(state);
  state.members.set(mid, {
    id: mid,
    name: tokens[2],
    role: store.ROLES[role],
    power,
    quest: 0
  });
  return [`OK MEMBER ${mid}`];
}

function cmdQuest(state, hist, tokens) {
  if (tokens.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const qid = parser.parseInteger(tokens[1]);
  const difficulty = parser.parseInteger(tokens[3]);
  const deadline = parser.parseInteger(tokens[4]);
  if (qid === null || difficulty === null || deadline === null) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(qid, 1, parser.MAX_ID)) {
    return ["ERR RANGE"];
  }
  if (!parser.inRange(difficulty, 1, parser.MAX_DIFFICULTY)) {
    return ["ERR RANGE"];
  }
  if (!parser.inRange(deadline, 1, parser.MAX_DEADLINE)) {
    return ["ERR RANGE"];
  }
  if (!parser.validName(tokens[2]) || !parser.validTag(tokens[5])) {
    return ["ERR ARG"];
  }
  if (state.quests.has(qid)) {
    return ["ERR EXISTS"];
  }
  if (state.quests.size >= store.MAX_QUESTS) {
    return ["ERR CAPACITY"];
  }
  hist.push(state);
  state.quests.set(qid, {
    id: qid,
    name: tokens[2],
    diff: difficulty,
    deadline,
    tag: tokens[5],
    status: store.OPEN,
    work: 0,
    team: [],
    warned: false,
    done_tick: 0
  });
  return [`OK QUEST ${qid}`];
}

function cmdAssign(state, hist, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const qid = parser.parseInteger(tokens[1]);
  const mid = parser.parseInteger(tokens[2]);
  if (qid === null || mid === null) {
    return ["ERR ARG"];
  }
  if (!state.quests.has(qid) || !state.members.has(mid)) {
    return ["ERR NOTFOUND"];
  }
  const quest = state.quests.get(qid);
  const member = state.members.get(mid);
  if (quest.status !== store.OPEN) {
    return ["ERR STATE"];
  }
  if (member.quest === qid) {
    return ["ERR EXISTS"];
  }
  if (member.quest !== 0) {
    return ["ERR CONFLICT"];
  }
  if (quest.team.length >= store.MAX_TEAM) {
    return ["ERR CAPACITY"];
  }
  hist.push(state);
  quest.team.push(mid);
  member.quest = qid;
  return [`OK ASSIGN ${qid} ${mid} ${quest.team.length}`];
}

function cmdTick(state, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const ticks = parser.parseInteger(tokens[1]);
  if (ticks === null) {
    return ["ERR ARG"];
  }
  if (!parser.inRange(ticks, 1, parser.MAX_TICKS)) {
    return ["ERR RANGE"];
  }
  hist.push(state);
  let completed = 0;
  let overdue = 0;
  for (let step = 0; step < ticks; step += 1) {
    state.tick += 1;
    for (const qid of store.questIds(state)) {
      const quest = state.quests.get(qid);
      if (quest.status !== store.OPEN) {
        continue;
      }
      const power = store.teamPower(state, quest);
      if (power > 0) {
        quest.work += power;
      }
      if (quest.work >= quest.diff * 200) {
        quest.status = store.DONE;
        quest.done_tick = state.tick;
        store.releaseTeam(state, quest);
        completed += 1;
        continue;
      }
      if (state.tick > quest.deadline) {
        quest.status = store.OVERDUE;
        store.releaseTeam(state, quest);
        overdue += 1;
        continue;
      }
      if (!quest.warned && quest.deadline - state.tick <= 3) {
        quest.warned = true;
        state.alerts += 1;
      }
    }
  }
  return [
    `TICK ${ticks} NOW ${state.tick} DONE ${completed} OVERDUE ${overdue} ALERTS ${state.alerts}`
  ];
}

module.exports = {
  cmdMember,
  cmdQuest,
  cmdAssign,
  cmdTick
};
