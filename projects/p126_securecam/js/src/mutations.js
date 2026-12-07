"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function do_add(state, tokens) {
  if (tokens.length !== 7) {
    return ["ERR ARG_COUNT"];
  }
  const cid = tokens[1];
  const zone = tokens[2];
  if (!parser.is_valid_id(cid)) {
    return ["ERR BAD_ID"];
  }
  if (!parser.is_valid_id(zone)) {
    return ["ERR BAD_ID"];
  }
  const tier = parser.parse_bounded(tokens[3], 1, 5);
  if (tier.code !== null) {
    return [tier.code];
  }
  const bitrate = parser.parse_bounded(tokens[4], 0, 100000);
  if (bitrate.code !== null) {
    return [bitrate.code];
  }
  const retention = parser.parse_bounded(tokens[5], 0, 365);
  if (retention.code !== null) {
    return [retention.code];
  }
  const active = parser.parse_bounded(tokens[6], 0, 1);
  if (active.code !== null) {
    return [active.code];
  }
  if (state.find(cid) !== null) {
    return ["ERR DUP_ID"];
  }
  if (state.count() >= store.MAX_CAMS) {
    return ["ERR RANGE"];
  }
  history.push(state);
  state.add(new store.Camera(cid, zone, tier.value, bitrate.value,
    retention.value, active.value));
  return ["OK ADD " + cid];
}

function do_update(state, tokens) {
  if (tokens.length !== 6) {
    return ["ERR ARG_COUNT"];
  }
  const cid = tokens[1];
  if (!parser.is_valid_id(cid)) {
    return ["ERR BAD_ID"];
  }
  const tier = parser.parse_bounded(tokens[2], 1, 5);
  if (tier.code !== null) {
    return [tier.code];
  }
  const bitrate = parser.parse_bounded(tokens[3], 0, 100000);
  if (bitrate.code !== null) {
    return [bitrate.code];
  }
  const retention = parser.parse_bounded(tokens[4], 0, 365);
  if (retention.code !== null) {
    return [retention.code];
  }
  const active = parser.parse_bounded(tokens[5], 0, 1);
  if (active.code !== null) {
    return [active.code];
  }
  const cam = state.find(cid);
  if (cam === null) {
    return ["ERR NO_ID"];
  }
  history.push(state);
  cam.tier = tier.value;
  cam.bitrate = bitrate.value;
  cam.retention = retention.value;
  cam.active = active.value;
  return ["OK UPDATE " + cid];
}

function do_del(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG_COUNT"];
  }
  const cid = tokens[1];
  if (!parser.is_valid_id(cid)) {
    return ["ERR BAD_ID"];
  }
  if (state.find(cid) === null) {
    return ["ERR NO_ID"];
  }
  history.push(state);
  state.drop(cid);
  return ["OK DEL " + cid];
}

function do_event(state, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG_COUNT"];
  }
  const cid = tokens[1];
  if (!parser.is_valid_id(cid)) {
    return ["ERR BAD_ID"];
  }
  const kind = tokens[2];
  if (!parser.is_valid_kind(kind)) {
    return ["ERR BAD_KIND"];
  }
  const severity = parser.parse_bounded(tokens[3], 1, 10);
  if (severity.code !== null) {
    return [severity.code];
  }
  const cam = state.find(cid);
  if (cam === null) {
    return ["ERR NO_ID"];
  }
  if (state.events.length >= store.MAX_EVENTS) {
    return ["ERR RANGE"];
  }
  history.push(state);
  state.append_event(cam, severity.value);
  const label = store.cam_state(cam);
  return ["OK EVENT " + cid + " " + label];
}

module.exports = {
  do_add,
  do_update,
  do_del,
  do_event,
};
