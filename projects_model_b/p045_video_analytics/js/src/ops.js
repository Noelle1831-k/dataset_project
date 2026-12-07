"use strict";

const { COUNT_SPIKE, DWELL_LONG, aggregateFor, createFeed, buildFeed, decodeWindow } = require("./domain");
const { createEntry } = require("./journal");
const { checkKeys, decodeInt, decodeLabel, take, lexError } = require("./lexer");

const JOP = Object.freeze({
  REGISTER: "register",
  UPDATE: "update",
  REMOVE: "remove",
  INGEST: "ingest",
});

function badArg(key) {
  return lexError("ERR BAD_ARG", `field=${key}`);
}

function noId(cam) {
  return lexError("ERR NO_ID", `cam=${cam}`);
}

function applyRecord(registry, entry) {
  if (entry.op === JOP.REGISTER) {
    if (registry.get(entry.cam) === null) {
      registry.add(createFeed(entry.cam, entry.zone, entry.fps, entry.conf));
    }
    return;
  }
  const feed = registry.get(entry.cam);
  if (feed === null) {
    return;
  }
  if (entry.op === JOP.UPDATE) {
    feed.zone = entry.zone;
    feed.fps = entry.fps;
    feed.conf = entry.conf;
  } else if (entry.op === JOP.REMOVE) {
    registry.drop(entry.cam);
  } else if (entry.op === JOP.INGEST) {
    if (entry.obs < feed.conf) {
      feed.rejected += 1;
      return;
    }
    const target = aggregateFor(feed, entry.cls);
    target.count += entry.count;
    target.dwell += entry.dwell;
    target.motion += entry.motion;
    feed.count += entry.count;
    feed.dwell += entry.dwell;
    feed.motion += entry.motion;
    feed.windows += 1;
    if (entry.count >= COUNT_SPIKE) {
      feed.alerts += 1;
    }
    if (entry.dwell >= DWELL_LONG) {
      feed.alerts += 1;
    }
  }
}

function createEngine(registry, journal) {
  function register(fields) {
    checkKeys(fields, ["cam", "zone", "fps", "conf"]);
    const feed = buildFeed(take(fields, "cam"), take(fields, "zone"), take(fields, "fps"), take(fields, "conf"));
    if (!registry.add(feed)) {
      throw lexError("ERR DUP_ID", `cam=${feed.cam}`);
    }
    journal.record(createEntry(JOP.REGISTER, feed.cam, {
      zone: feed.zone,
      fps: feed.fps,
      conf: feed.conf,
    }));
    return [`OK REGISTER cam=${feed.cam} zone=${feed.zone} fps=${feed.fps} conf=${feed.conf}`];
  }

  function update(fields) {
    checkKeys(fields, ["cam", "key", "value"]);
    const cam = decodeLabel(take(fields, "cam"), "cam");
    const feed = registry.get(cam);
    if (feed === null) {
      throw noId(cam);
    }
    const key = take(fields, "key");
    const raw = take(fields, "value");
    let value;
    if (key === "zone") {
      value = decodeLabel(raw, "zone");
      feed.zone = value;
    } else if (key === "fps") {
      value = decodeInt(raw, 1, 120, "fps");
      feed.fps = value;
    } else if (key === "conf") {
      value = decodeInt(raw, 0, 10000, "conf");
      feed.conf = value;
    } else {
      throw badArg("key");
    }
    journal.record(createEntry(JOP.UPDATE, cam, {
      zone: feed.zone,
      fps: feed.fps,
      conf: feed.conf,
    }));
    return [`OK UPDATE cam=${cam} key=${key} value=${raw}`];
  }

  function ingest(fields) {
    checkKeys(fields, ["cam", "cls", "conf", "count", "dwell", "motion"]);
    const cam = decodeLabel(take(fields, "cam"), "cam");
    const feed = registry.get(cam);
    if (feed === null) {
      throw noId(cam);
    }
    const observation = decodeWindow(take(fields, "cls"), take(fields, "conf"), take(fields, "count"), take(fields, "dwell"), take(fields, "motion"));
    journal.record(createEntry(JOP.INGEST, cam, {
      obs: observation.conf,
      cls: observation.cls,
      count: observation.count,
      dwell: observation.dwell,
      motion: observation.motion,
    }));
    if (observation.conf < feed.conf) {
      feed.rejected += 1;
      return [`OK INGEST cam=${cam} cls=${observation.cls} status=rejected rejected=${feed.rejected}`];
    }
    const aggregate = aggregateFor(feed, observation.cls);
    aggregate.count += observation.count;
    aggregate.dwell += observation.dwell;
    aggregate.motion += observation.motion;
    feed.count += observation.count;
    feed.dwell += observation.dwell;
    feed.motion += observation.motion;
    feed.windows += 1;
    const lines = [`OK INGEST cam=${cam} cls=${observation.cls} status=accepted windows=${feed.windows} count=${aggregate.count}`];
    if (observation.count >= COUNT_SPIKE) {
      feed.alerts += 1;
      lines.push(`ALERT cam=${cam} code=COUNT_SPIKE value=${observation.count}`);
    }
    if (observation.dwell >= DWELL_LONG) {
      feed.alerts += 1;
      lines.push(`ALERT cam=${cam} code=DWELL_LONG value=${observation.dwell}`);
    }
    return lines;
  }

  function remove(fields) {
    checkKeys(fields, ["cam"]);
    const cam = decodeLabel(take(fields, "cam"), "cam");
    const feed = registry.get(cam);
    if (feed === null) {
      throw noId(cam);
    }
    const lines = [`OK REMOVE cam=${cam} windows=${feed.windows} count=${feed.count}`];
    registry.drop(cam);
    journal.record(createEntry(JOP.REMOVE, cam));
    return lines;
  }

  function rollback(fields) {
    checkKeys(fields, ["n"]);
    const n = decodeInt(take(fields, "n"), 1, 1000, "n");
    const available = journal.available();
    if (n > available) {
      throw lexError("ERR RANGE", `n=${n} available=${available}`);
    }
    journal.dropLast(n);
    const applied = journal.replay(registry, applyRecord);
    return [`OK ROLLBACK n=${n} feeds=${registry.size()} records=${applied}`];
  }

  return { register, update, ingest, remove, rollback };
}

module.exports = { JOP, applyRecord, createEngine };
