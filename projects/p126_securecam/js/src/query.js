"use strict";

const parser = require("./parser");
const store = require("./store");

function cam_line(cam) {
  return "CAM " + cam.cid + " " + cam.zone + " " + cam.tier + " "
    + cam.bitrate + " " + cam.retention + " " + cam.active + " "
    + store.cam_state(cam) + " " + cam.alerts + " " + cam.warns;
}

function ordered_cams(state) {
  const ids = [];
  state.cams.forEach((cam, key) => {
    ids.push(key);
  });
  ids.sort();
  const out = [];
  for (let i = 0; i < ids.length; i += 1) {
    out.push(state.cams.get(ids[i]));
  }
  return out;
}

function query_id(state, text) {
  if (!parser.is_valid_id(text)) {
    return ["ERR BAD_ID"];
  }
  const cam = state.find(text);
  if (cam === null) {
    return ["ERR NO_ID"];
  }
  return [cam_line(cam)];
}

function query_zone(state, text) {
  if (!parser.is_valid_id(text)) {
    return ["ERR BAD_ID"];
  }
  const lines = [];
  const cams = ordered_cams(state);
  for (let i = 0; i < cams.length; i += 1) {
    if (cams[i].zone === text) {
      lines.push(cam_line(cams[i]));
    }
  }
  if (lines.length === 0) {
    return ["NONE"];
  }
  return lines;
}

function query_tier(state, text) {
  const parsed = parser.parse_bounded(text, 1, 5);
  if (parsed.code !== null) {
    return [parsed.code];
  }
  const lines = [];
  const cams = ordered_cams(state);
  for (let i = 0; i < cams.length; i += 1) {
    if (cams[i].tier === parsed.value) {
      lines.push(cam_line(cams[i]));
    }
  }
  if (lines.length === 0) {
    return ["NONE"];
  }
  return lines;
}

function query_state(state, text) {
  if (text !== "ALERT" && text !== "WARN" && text !== "OK") {
    return ["ERR BAD_SUB"];
  }
  const lines = [];
  const cams = ordered_cams(state);
  for (let i = 0; i < cams.length; i += 1) {
    if (store.cam_state(cams[i]) === text) {
      lines.push(cam_line(cams[i]));
    }
  }
  if (lines.length === 0) {
    return ["NONE"];
  }
  return lines;
}

function do_query(state, tokens) {
  if (tokens.length < 2) {
    return ["ERR ARG_COUNT"];
  }
  const sub = tokens[1];
  if (sub !== "ID" && sub !== "ZONE" && sub !== "TIER" && sub !== "STATE") {
    return ["ERR BAD_SUB"];
  }
  if (tokens.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  if (sub === "ID") {
    return query_id(state, tokens[2]);
  }
  if (sub === "ZONE") {
    return query_zone(state, tokens[2]);
  }
  if (sub === "TIER") {
    return query_tier(state, tokens[2]);
  }
  return query_state(state, tokens[2]);
}

module.exports = {
  cam_line,
  ordered_cams,
  do_query,
};
