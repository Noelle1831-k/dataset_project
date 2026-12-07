"use strict";

const parser = require("./parser");
const history = require("./history");
const { Quest } = require("./store");

function cmdAdd(store, args) {
  if (args.length !== 4) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const qid = args[0];
  if (!parser.validId(qid)) {
    console.log("ERR BAD_ID");
    return;
  }
  const params = parser.parseQuestParams(args.slice(1));
  if (params === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (!parser.paramsInRange(params)) {
    console.log("ERR RANGE");
    return;
  }
  if (store.find(qid) !== null) {
    console.log("ERR ID_EXISTS");
    return;
  }
  const quest = new Quest(qid, params.enemy, params.skills, params.limit);
  store.add(quest);
  history.recordAdd(store, qid);
  console.log(`OK ADD ${qid}`);
}

function cmdUpdate(store, args) {
  if (args.length !== 4) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const qid = args[0];
  const quest = store.findActive(qid);
  if (quest === null) {
    console.log("ERR NO_ENTRY");
    return;
  }
  const params = parser.parseQuestParams(args.slice(1));
  if (params === null) {
    console.log("ERR BAD_ARGS");
    return;
  }
  if (!parser.paramsInRange(params)) {
    console.log("ERR RANGE");
    return;
  }
  const previous = quest.snapshot();
  quest.enemy = params.enemy;
  quest.skills = params.skills;
  quest.timeLimit = params.limit;
  quest.revision += 1;
  history.recordUpdate(store, qid, previous);
  console.log(`OK UPDATE ${qid} ${quest.revision}`);
}

function cmdDelete(store, args) {
  if (args.length !== 1) {
    console.log("ERR BAD_ARGS");
    return;
  }
  const qid = args[0];
  const quest = store.findActive(qid);
  if (quest === null) {
    console.log("ERR NO_ENTRY");
    return;
  }
  store.markDeleted(qid, true);
  history.recordDelete(store, qid);
  console.log(`OK DELETE ${qid}`);
}

module.exports = { cmdAdd, cmdUpdate, cmdDelete };
