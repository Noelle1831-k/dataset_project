const { SCORE_MAX, SENT_ABS_MAX, VIEWS_MAX, VIEW_DELTA_MAX } = require("./parser");
const { classifyInt, validId, validTopic, validCategory } = require("./parser");
const { storeGet, storeHas, storePut, storeRemove, makeItem, copyItem } = require("./store");
const { trendOf } = require("./ranking");

function frameOf(kind, aid, before) {
  return { kind: kind, id: aid, before: copyItem(before) };
}

function doAdd(store, hist, args) {
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const aid = args[0];
  const topic = args[1];
  const cat = args[2];
  if (!validId(aid)) {
    return "ERR ID";
  }
  if (!validTopic(topic)) {
    return "ERR ARGS";
  }
  if (!validCategory(cat)) {
    return "ERR CAT";
  }
  const scoreCheck = classifyInt(args[3], 0, SCORE_MAX);
  if (scoreCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (scoreCheck.code === "range") {
    return "ERR RANGE";
  }
  const sentCheck = classifyInt(args[4], -SENT_ABS_MAX, SENT_ABS_MAX);
  if (sentCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (sentCheck.code === "range") {
    return "ERR RANGE";
  }
  if (storeHas(store, aid)) {
    return "ERR EXISTS";
  }
  const item = makeItem(aid, topic, cat, scoreCheck.value, sentCheck.value, 0, 0);
  hist.push(frameOf("ADD", aid, null));
  storePut(store, item);
  return "OK ADD " + aid + " " + trendOf(item);
}

function doUpdate(store, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const aid = args[0];
  const scoreCheck = classifyInt(args[1], 0, SCORE_MAX);
  if (scoreCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (scoreCheck.code === "range") {
    return "ERR RANGE";
  }
  const sentCheck = classifyInt(args[2], -SENT_ABS_MAX, SENT_ABS_MAX);
  if (sentCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (sentCheck.code === "range") {
    return "ERR RANGE";
  }
  const item = storeGet(store, aid);
  if (item === null) {
    return "ERR NOTFOUND";
  }
  hist.push(frameOf("UPD", aid, item));
  item.score = scoreCheck.value;
  item.sent = sentCheck.value;
  return "OK UPD " + aid + " " + trendOf(item);
}

function doView(store, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const aid = args[0];
  const deltaCheck = classifyInt(args[1], 0, VIEW_DELTA_MAX);
  if (deltaCheck.code === "bad") {
    return "ERR ARGS";
  }
  if (deltaCheck.code === "range") {
    return "ERR RANGE";
  }
  const item = storeGet(store, aid);
  if (item === null) {
    return "ERR NOTFOUND";
  }
  if (item.views + deltaCheck.value > VIEWS_MAX) {
    return "ERR RANGE";
  }
  hist.push(frameOf("VIEW", aid, item));
  item.views = item.views + deltaCheck.value;
  return "OK VIEW " + aid + " " + item.views;
}

function doDelete(store, hist, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const aid = args[0];
  if (!validId(aid)) {
    return "ERR ID";
  }
  const item = storeGet(store, aid);
  if (item === null) {
    return "ERR NOTFOUND";
  }
  hist.push(frameOf("DEL", aid, item));
  storeRemove(store, aid);
  return "OK DEL " + aid;
}

module.exports = { doAdd, doUpdate, doView, doDelete };
