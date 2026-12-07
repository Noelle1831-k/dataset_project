"use strict";

const parser = require("./parser");
const store = require("./store");

function listQuests(state, tokens) {
  let tag = null;
  if (tokens.length === 3) {
    if (!parser.validTag(tokens[2])) {
      return ["ERR ARG"];
    }
    tag = tokens[2];
  }
  const lines = [];
  let count = 0;
  for (const qid of store.questIds(state)) {
    const quest = state.quests.get(qid);
    if (tag !== null && quest.tag !== tag) {
      continue;
    }
    lines.push(
      `Q ${qid} ${quest.name} ${quest.status} ${quest.tag} ${quest.diff} ${quest.deadline} ${quest.team.length} ${quest.work}`
    );
    count += 1;
  }
  lines.push(count === 0 ? "OK EMPTY" : `OK ${count}`);
  return lines;
}

function listMembers(state, tokens) {
  let role = null;
  if (tokens.length === 3) {
    const index = parser.roleIndex(tokens[2]);
    if (index < 0) {
      return ["ERR ARG"];
    }
    role = store.ROLES[index];
  }
  const lines = [];
  let count = 0;
  for (const mid of store.memberIds(state)) {
    const member = state.members.get(mid);
    if (role !== null && member.role !== role) {
      continue;
    }
    lines.push(`M ${mid} ${member.name} ${member.role} ${member.power} ${member.quest}`);
    count += 1;
  }
  lines.push(count === 0 ? "OK EMPTY" : `OK ${count}`);
  return lines;
}

function cmdList(state, hist, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    return ["ERR SYNTAX"];
  }
  const kind = tokens[1].toUpperCase();
  if (kind === "QUESTS") {
    return listQuests(state, tokens);
  }
  if (kind === "MEMBERS") {
    return listMembers(state, tokens);
  }
  return ["ERR SYNTAX"];
}

module.exports = {
  cmdList
};
