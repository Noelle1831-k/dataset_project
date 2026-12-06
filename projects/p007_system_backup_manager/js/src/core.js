"use strict";

const algo = require("./algo");
const { MAX_SIZE, MAX_ITEMS, parseUint } = require("./parser");

const ERR_ARGS = "ERR ARGS";
const ERR_RANGE = "ERR RANGE";
const ERR_DUP = "ERR DUP";
const ERR_NOTFOUND = "ERR NOTFOUND";
const ERR_KIND = "ERR KIND";
const ERR_STATE = "ERR STATE";
const ERR_SNAP = "ERR SNAP";
const ERR_CMD = "ERR CMD";

class Snapshot {
  constructor(sid, kind, items, logical, stored, parent, origin) {
    this.sid = sid;
    this.kind = kind;
    this.items = items;
    this.logical = logical;
    this.stored = stored;
    this.parent = parent;
    this.origin = origin;
  }

  savings() {
    return this.logical - this.stored;
  }

  label() {
    return this.kind === "full" ? "F" : "I" + this.parent;
  }
}

class Volume {
  constructor(vid, name, size, comp) {
    this.vid = vid;
    this.num = parseInt(vid.slice(1), 10);
    this.name = name;
    this.size = size;
    this.comp = comp;
    this.snaps = [];
  }

  ratio() {
    return this.comp === 1 ? 35 : 0;
  }

  hasFull() {
    for (const s of this.snaps) {
      if (s.kind === "full") {
        return true;
      }
    }
    return false;
  }

  totals() {
    let logical = 0;
    let stored = 0;
    for (const s of this.snaps) {
      logical += s.logical;
      stored += s.stored;
    }
    return { logical, stored };
  }

  savings() {
    const t = this.totals();
    return t.logical - t.stored;
  }
}

class Vault {
  constructor() {
    this.volumes = new Map();
    this.nextVid = 1;
    this.history = [];
  }

  allocVid() {
    const vid = "V" + this.nextVid;
    this.nextVid += 1;
    return vid;
  }

  find(vid) {
    return this.volumes.get(vid);
  }

  findName(name) {
    for (const v of this.volumes.values()) {
      if (v.name === name) {
        return v;
      }
    }
    return null;
  }

  pushHistory(record) {
    this.history.push(record);
    while (this.history.length > 64) {
      this.history.shift();
    }
  }

  popHistory() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }

  sortedVolumes() {
    return Array.from(this.volumes.values()).sort((a, b) => a.num - b.num);
  }

  totalSnaps() {
    let n = 0;
    for (const v of this.volumes.values()) {
      n += v.snaps.length;
    }
    return n;
  }
}

class Engine {
  constructor() {
    this.vault = new Vault();
  }

  handle(line) {
    const tokens = line.trim().split(/\s+/);
    if (tokens.length === 0 || tokens[0] === "") {
      return null;
    }
    const cmd = tokens[0].toUpperCase();
    const out = [];
    if (cmd === "CREATE") {
      this.doCreate(tokens, out);
    } else if (cmd === "BACKUP") {
      this.doBackup(tokens, out);
    } else if (cmd === "SNAP") {
      this.doSnap(tokens, out);
    } else if (cmd === "RESTORE") {
      this.doRestore(tokens, out);
    } else if (cmd === "UNDO") {
      this.doUndo(tokens, out);
    } else if (cmd === "LIST") {
      this.doList(tokens, out);
    } else if (cmd === "STATS") {
      this.doStats(tokens, out);
    } else {
      return ERR_CMD;
    }
    if (out.length === 0) {
      return ERR_ARGS;
    }
    return out.join("\n");
  }

  capture(vol, kind, items, explicit) {
    const stored = algo.storedBytes(items, vol.ratio());
    const parent = vol.snaps.length - 1;
    const sid = vol.snaps.length + 1;
    const snap = new Snapshot(sid, kind, items, items, stored, parent, explicit ? "SNAP" : "BACKUP");
    vol.snaps.push(snap);
    return snap;
  }

  doCreate(tokens, out) {
    if (tokens.length !== 4) {
      out.push(ERR_ARGS);
      return;
    }
    const name = tokens[1];
    if (name.length > 24) {
      out.push(ERR_RANGE);
      return;
    }
    const size = parseUint(tokens[2]);
    if (size === null || size > MAX_SIZE) {
      out.push(ERR_RANGE);
      return;
    }
    const comp = parseUint(tokens[3]);
    if (comp === null || (comp !== 0 && comp !== 1)) {
      out.push(ERR_RANGE);
      return;
    }
    if (this.vault.findName(name) !== null) {
      out.push(ERR_DUP);
      return;
    }
    const vid = this.vault.allocVid();
    const vol = new Volume(vid, name, size, comp);
    this.vault.volumes.set(vid, vol);
    this.vault.pushHistory(["CREATE", vid]);
    const gain = algo.compressionGain(size, vol.ratio());
    out.push(`CREATE ${vid} name=${name} size=${size} comp=${comp} gain=${gain}`);
  }

  doBackup(tokens, out) {
    if (tokens.length !== 3) {
      out.push(ERR_ARGS);
      return;
    }
    const vol = this.vault.find(tokens[1]);
    if (vol === undefined || vol === null) {
      out.push(ERR_NOTFOUND);
      return;
    }
    const items = parseUint(tokens[2]);
    if (items === null || items > MAX_ITEMS) {
      out.push(ERR_RANGE);
      return;
    }
    const kind = vol.snaps.length > 0 ? "incr" : "full";
    const snap = this.capture(vol, kind, items, false);
    this.vault.pushHistory(["BACKUP", vol.vid, snap.sid]);
    out.push(`BACKUP ${vol.vid} S${snap.sid} kind=${kind} stored=${snap.stored} saving=${snap.savings()}`);
  }

  doSnap(tokens, out) {
    if (tokens.length !== 4) {
      out.push(ERR_ARGS);
      return;
    }
    const vol = this.vault.find(tokens[1]);
    if (vol === undefined || vol === null) {
      out.push(ERR_NOTFOUND);
      return;
    }
    const kind = tokens[2].toLowerCase();
    if (kind !== "full" && kind !== "incr") {
      out.push(ERR_KIND);
      return;
    }
    const items = parseUint(tokens[3]);
    if (items === null || items > MAX_ITEMS) {
      out.push(ERR_RANGE);
      return;
    }
    if (kind === "incr" && !vol.hasFull()) {
      out.push(ERR_STATE);
      return;
    }
    const snap = this.capture(vol, kind, items, true);
    this.vault.pushHistory(["SNAP", vol.vid, snap.sid, kind, items]);
    out.push(`SNAP ${vol.vid} S${snap.sid} kind=${kind} stored=${snap.stored} saving=${snap.savings()}`);
  }

  doRestore(tokens, out) {
    if (tokens.length !== 3) {
      out.push(ERR_ARGS);
      return;
    }
    const vol = this.vault.find(tokens[1]);
    if (vol === undefined || vol === null) {
      out.push(ERR_NOTFOUND);
      return;
    }
    const sid = parseUint(tokens[2]);
    if (sid === null || sid < 1 || sid > vol.snaps.length) {
      out.push(ERR_SNAP);
      return;
    }
    const snap = vol.snaps[sid - 1];
    const cost = algo.restoreCost(vol.snaps, sid);
    const ck = algo.checksum(cost, snap.logical);
    const ok = snap.stored > 0 || snap.kind === "full" ? 1 : 0;
    out.push(`RESTORE ${vol.vid} S${sid} cost=${cost} kind=${snap.kind} ok=${ok} ck=${ck}`);
  }

  doUndo(tokens, out) {
    if (tokens.length !== 1) {
      out.push(ERR_ARGS);
      return;
    }
    const record = this.vault.popHistory();
    if (record === null) {
      out.push("UNDO empty");
      return;
    }
    const op = record[0];
    const vol = this.vault.find(record[1]);
    if (vol === undefined || vol === null) {
      out.push("UNDO failed");
      return;
    }
    if (op === "CREATE") {
      this.vault.volumes.delete(vol.vid);
      out.push("UNDO ok");
    } else if (op === "BACKUP" || op === "SNAP") {
      while (vol.snaps.length >= record[2]) {
        vol.snaps.pop();
      }
      out.push("UNDO ok");
    } else {
      out.push("UNDO failed");
    }
  }

  doList(tokens, out) {
    if (tokens.length !== 3) {
      out.push(ERR_ARGS);
      return;
    }
    const vol = this.vault.find(tokens[1]);
    if (vol === undefined || vol === null) {
      out.push(ERR_NOTFOUND);
      return;
    }
    const limit = parseUint(tokens[2]);
    if (limit === null) {
      out.push(ERR_RANGE);
      return;
    }
    const cap = algo.limitClamp(limit);
    if (cap === null) {
      out.push(ERR_RANGE);
      return;
    }
    const t = vol.totals();
    out.push(`LIST ${vol.vid} n=${vol.snaps.length} total=${t.logical} stored=${t.stored}`);
    let shown = 0;
    let idx = vol.snaps.length - 1;
    while (idx >= 0 && shown < cap) {
      const s = vol.snaps[idx];
      out.push(`  S${s.sid} kind=${s.kind} label=${s.label()} stored=${s.stored} saving=${s.savings()}`);
      idx -= 1;
      shown += 1;
    }
    if (shown < vol.snaps.length) {
      out.push(`  ... ${vol.snaps.length - shown} more`);
    }
  }

  doStats(tokens, out) {
    if (tokens.length !== 1) {
      out.push(ERR_ARGS);
      return;
    }
    const vols = this.vault.sortedVolumes();
    let logical = 0;
    let stored = 0;
    const best = algo.rankBest(vols);
    for (const v of vols) {
      const t = v.totals();
      logical += t.logical;
      stored += t.stored;
    }
    const bestId = best === null ? "-" : best.vid;
    out.push(`STATS volumes=${vols.length} snaps=${this.vault.totalSnaps()} logical=${logical} stored=${stored} best=${bestId}`);
    for (const v of vols) {
      const t = v.totals();
      const mark = best !== null && v.vid === best.vid ? "*" : "-";
      out.push(`  ${v.vid} name=${v.name} comp=${v.comp} snaps=${v.snaps.length} logical=${t.logical} saving=${t.logical - t.stored} ${mark}`);
    }
  }
}

module.exports = { Engine, Snapshot, Volume, Vault };
