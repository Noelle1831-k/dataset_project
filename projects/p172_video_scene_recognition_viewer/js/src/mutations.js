"use strict";

const { parseInteger, isIdent, isTitle } = require("./parser");
const { Frame, Video, MAX_VIDEOS, MAX_FRAMES, buildScenes } = require("./store");
const { remember } = require("./history");

function handleVideo(store, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const action = args[0].toUpperCase();
  if (action === "NEW") {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const ident = args[1];
    const title = args[2];
    const duration = parseInteger(args[3], 1000, 3600000);
    if (!isIdent(ident) || !isTitle(title)) {
      return ["ERR ARG"];
    }
    if (duration === null) {
      return ["ERR ARG"];
    }
    if (store.findVideo(ident) !== null) {
      return ["ERR DUP"];
    }
    if (store.videos.length >= MAX_VIDEOS) {
      return ["ERR CAPACITY"];
    }
    remember(store);
    store.videos.push(new Video(ident, title, duration));
    return ["OK VIDEO " + ident];
  }
  if (action === "SET") {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const ident = args[1];
    const title = args[2];
    const duration = parseInteger(args[3], 1000, 3600000);
    if (!isIdent(ident) || !isTitle(title) || duration === null) {
      return ["ERR ARG"];
    }
    const video = store.findVideo(ident);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    if (video.frames.length > 0) {
      let largest = 0;
      for (const frame of video.frames) {
        if (frame.ts > largest) {
          largest = frame.ts;
        }
      }
      if (duration <= largest) {
        return ["ERR ARG"];
      }
    }
    remember(store);
    video.title = title;
    video.duration = duration;
    return ["OK UPDATE " + ident];
  }
  if (action === "DEL") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const video = store.findVideo(args[1]);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    remember(store);
    const count = video.frames.length;
    const index = store.videos.indexOf(video);
    store.videos.splice(index, 1);
    return ["OK DEL " + video.ident + " " + String(count)];
  }
  if (action === "GET") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const video = store.findVideo(args[1]);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    const scenes = buildScenes(video);
    let row = "DETAIL " + video.ident + " " + video.title + " " + String(video.duration);
    row += " " + String(video.frames.length) + " " + String(scenes.length);
    return [row];
  }
  return ["ERR ARG"];
}

function handleFrame(store, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const action = args[0].toUpperCase();
  if (action === "PUT") {
    if (args.length !== 6) {
      return ["ERR SYNTAX"];
    }
    const ident = args[1];
    const ts = parseInteger(args[2], 0, 3600000);
    const bright = parseInteger(args[3], 0, 100);
    const motion = parseInteger(args[4], 0, 100);
    const hue = parseInteger(args[5], 0, 359);
    if (!isIdent(ident) || ts === null || bright === null) {
      return ["ERR ARG"];
    }
    if (motion === null || hue === null) {
      return ["ERR ARG"];
    }
    const video = store.findVideo(ident);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    if (ts >= video.duration) {
      return ["ERR ARG"];
    }
    const existing = store.findFrame(video, ts);
    if (existing === null && video.frames.length >= MAX_FRAMES) {
      return ["ERR CAPACITY"];
    }
    remember(store);
    if (existing !== null) {
      existing.brightness = bright;
      existing.motion = motion;
      existing.hue = hue;
    } else {
      video.frames.push(new Frame(ts, bright, motion, hue));
      video.frames.sort((a, b) => a.ts - b.ts);
    }
    const count = buildScenes(video).length;
    return ["OK FRAME " + ident + " " + String(ts) + " " + String(count)];
  }
  if (action === "DEL") {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const ident = args[1];
    const ts = parseInteger(args[2], 0, 3600000);
    if (!isIdent(ident) || ts === null) {
      return ["ERR ARG"];
    }
    const video = store.findVideo(ident);
    if (video === null) {
      return ["ERR NOTFOUND"];
    }
    const frame = store.findFrame(video, ts);
    if (frame === null) {
      return ["ERR NOTFOUND"];
    }
    remember(store);
    const index = video.frames.indexOf(frame);
    video.frames.splice(index, 1);
    const count = buildScenes(video).length;
    return ["OK FRAME DEL " + ident + " " + String(ts) + " " + String(count)];
  }
  return ["ERR ARG"];
}

module.exports = { handleVideo, handleFrame };
