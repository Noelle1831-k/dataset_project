"use strict";

const { createState, buildMember, buildQuest, questPct } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function makeResult(ok, code = null, lines = []) {
  return { ok, code, lines };
}

function createEngine() {
  let state = createState();
  const repo = createRegistry(state);
  const journal = createJournal();
  journal.reset(state);

  function commit(command, note) {
    journal.record(state, command, note);
  }

  function initParty(party, capacity) {
    if (state.initialized) {
      return makeResult(false, "DUP_INIT");
    }
    state.initialized = true;
    state.party = party;
    state.capacity = capacity;
    state.tick = 0;
    commit("INIT", `party=${party} capacity=${capacity}`);
    return makeResult(true, null, [`OK INIT party=${party} capacity=${capacity}`]);
  }

  function registerMember(memberId, name, role) {
    if (!state.initialized) {
      return makeResult(false, "NOT_INIT");
    }
    if (repo.member(memberId) !== null) {
      return makeResult(false, "DUP_ID");
    }
    if (Object.keys(state.members).length >= state.capacity) {
      return makeResult(false, "CAPACITY");
    }
    const item = buildMember(memberId, name, role, state.nextSlot);
    repo.addMember(item);
    commit("REGISTER", `member=${memberId} role=${role}`);
    return makeResult(true, null, [
      `OK REGISTER member=${memberId} name=${name} role=${role} slot=${item.slot}`,
    ]);
  }

  function createQuest(questId, title, difficulty, reward) {
    if (!state.initialized) {
      return makeResult(false, "NOT_INIT");
    }
    if (repo.quest(questId) !== null) {
      return makeResult(false, "DUP_ID");
    }
    const item = buildQuest(questId, title, difficulty, reward);
    repo.addQuest(item);
    commit("QUEST", `quest=${questId} difficulty=${difficulty}`);
    return makeResult(true, null, [
      `OK QUEST quest=${questId} difficulty=${difficulty} required=${item.required} reward=${reward}`,
    ]);
  }

  function assignMember(questId, memberId) {
    if (!state.initialized) {
      return makeResult(false, "NOT_INIT");
    }
    const quest = repo.quest(questId);
    if (quest === null || repo.member(memberId) === null) {
      return makeResult(false, "NOT_FOUND");
    }
    if (quest.status === "done") {
      return makeResult(false, "QUEST_STATE");
    }
    if (quest.team.includes(memberId)) {
      return makeResult(false, "DUP_ASSIGN");
    }
    if (quest.team.length >= 3) {
      return makeResult(false, "TEAM_FULL");
    }
    quest.team.push(memberId);
    quest.status = "active";
    commit("ASSIGN", `quest=${questId} member=${memberId}`);
    return makeResult(true, null, [
      `OK ASSIGN quest=${questId} member=${memberId} team=${quest.team.length} state=${quest.status}`,
    ]);
  }

  function advanceQuest(questId, points) {
    const quest = repo.quest(questId);
    if (quest === null) {
      return makeResult(false, "NOT_FOUND");
    }
    if (quest.status !== "active") {
      return makeResult(false, "QUEST_STATE");
    }
    const roles = new Set();
    for (let i = 0; i < quest.team.length; i += 1) {
      roles.add(repo.member(quest.team[i]).role);
    }
    const effective = points + quest.team.length * 3 + roles.size * 2;
    const before = questPct(quest);
    quest.progress = Math.min(quest.required, quest.progress + effective);
    const after = questPct(quest);
    if (quest.progress >= quest.required) {
      quest.status = "done";
      for (let i = 0; i < quest.team.length; i += 1) {
        const member = repo.member(quest.team[i]);
        member.points += quest.reward;
        member.completed += 1;
      }
    }
    state.tick += 1;
    const lines = [
      `OK ADVANCE quest=${questId} applied=${effective} progress=${quest.progress}/${quest.required} state=${quest.status} tick=${state.tick}`,
    ];
    for (const threshold of [25, 50, 75, 100]) {
      if (before < threshold && threshold <= after) {
        lines.push(`ALERT quest=${questId} threshold=${threshold}`);
      }
    }
    commit("ADVANCE", `quest=${questId} applied=${effective} state=${quest.status}`);
    return makeResult(true, null, lines);
  }

  function rollback(steps) {
    const outcome = journal.rollback(steps);
    if (outcome.error !== null) {
      return makeResult(false, outcome.error);
    }
    state = outcome.state;
    repo.bind(state);
    return makeResult(true, null, [`OK ROLLBACK steps=${steps} tick=${outcome.tick}`]);
  }

  return {
    initParty,
    registerMember,
    createQuest,
    assignMember,
    advanceQuest,
    rollback,
    repo,
    journal,
    get state() { return state; },
  };
}

module.exports = { createEngine, makeResult };
