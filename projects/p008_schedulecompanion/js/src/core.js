const { parseLine, isStatus, isField, parseInteger, checkRange, fmt2 } = require("./parser");
const algo = require("./algo");

const UNDO_LIMIT = 100;

function cloneTask(task) {
  return { id: task.id, title: task.title, priority: task.priority, duration: task.duration, slot: task.slot, progress: task.progress };
}

function taskStatus(task) {
  if (task.progress >= 100) {
    return "done";
  }
  if (task.progress >= 70) {
    return "progressing";
  }
  if (task.progress >= 30) {
    return "active";
  }
  return "plan";
}

function taskEnd(task) {
  if (task.slot <= 0) {
    return 0;
  }
  return task.slot + task.duration;
}

class Engine {
  constructor() {
    this.tasks = new Map();
    this.history = [];
    this.lines = [];
  }

  out(text) {
    this.lines.push(text);
  }

  snapshot() {
    const snap = new Map();
    this.tasks.forEach((value, key) => {
      snap.set(key, cloneTask(value));
    });
    return snap;
  }

  pushUndo(op, snap) {
    this.history.push({ op, snap });
    if (this.history.length > UNDO_LIMIT) {
      this.history = this.history.slice(this.history.length - UNDO_LIMIT);
    }
  }

  sortedTasks() {
    const ids = Array.from(this.tasks.keys()).sort((a, b) => a - b);
    return ids.map((id) => this.tasks.get(id));
  }

  handle(line) {
    const parsed = parseLine(line);
    if (parsed.skip) {
      return;
    }
    const cmd = parsed.cmd;
    const args = parsed.args;
    if (cmd === "ADD") {
      this.doAdd(args);
    } else if (cmd === "SET") {
      this.doSet(args);
    } else if (cmd === "DEL") {
      this.doDel(args);
    } else if (cmd === "ALLOC") {
      this.doAlloc(args);
    } else if (cmd === "PROGRESS") {
      this.doProgress(args);
    } else if (cmd === "RECOMMEND") {
      this.doRecommend(args);
    } else if (cmd === "QUERY") {
      this.doQuery(args);
    } else if (cmd === "STATS") {
      this.doStats(args);
    } else if (cmd === "REPORT") {
      this.doReport(args);
    } else if (cmd === "UNDO") {
      this.doUndo(args);
    } else {
      this.out("ERR UNKNOWN");
    }
  }

  parseFields(pTok, dTok) {
    const p = parseInteger(pTok);
    const d = parseInteger(dTok);
    if (p === null || d === null) {
      return { err: "BAD_INT" };
    }
    if (!checkRange(p, 0, 10) || !checkRange(d, 1, 480)) {
      return { err: "RANGE" };
    }
    return { p, d };
  }

  doAdd(args) {
    if (args.length !== 4) {
      this.out("ERR ARGS");
      return;
    }
    const id = parseInteger(args[0]);
    if (id === null || id <= 0) {
      this.out("ERR BAD_ID");
      return;
    }
    const title = args[1];
    if (this.tasks.has(id)) {
      this.out("ERR DUP_ID");
      return;
    }
    const fields = this.parseFields(args[2], args[3]);
    if (fields.err !== undefined) {
      this.out("ERR " + fields.err);
      return;
    }
    if (title.length === 0) {
      this.out("ERR BAD_TITLE");
      return;
    }
    this.pushUndo("ADD", this.snapshot());
    this.tasks.set(id, { id, title, priority: fields.p, duration: fields.d, slot: 0, progress: 0 });
    this.out(`OK ADD ${id} ${fields.p} ${fields.d}`);
  }

  freeSlot(task, start) {
    for (const other of this.tasks.values()) {
      if (other.id === task.id || other.slot <= 0) {
        continue;
      }
      if (start < taskEnd(other) && other.slot < start + task.duration) {
        return start + 1;
      }
    }
    return start;
  }

  doSet(args) {
    if (args.length !== 3) {
      this.out("ERR ARGS");
      return;
    }
    const id = parseInteger(args[0]);
    if (id === null || id <= 0) {
      this.out("ERR BAD_ID");
      return;
    }
    const field = args[1];
    if (!isField(field)) {
      this.out("ERR FIELD");
      return;
    }
    if (!this.tasks.has(id)) {
      this.out("ERR NO_ID");
      return;
    }
    const task = this.tasks.get(id);
    const value = args[2];
    if (field === "title") {
      this.pushUndo("SET", this.snapshot());
      task.title = value;
      this.out(`OK SET ${id} title ${value}`);
      return;
    }
    const num = parseInteger(value);
    if (num === null) {
      this.out("ERR BAD_INT");
      return;
    }
    let range = [0, 10];
    if (field === "duration") {
      range = [1, 480];
    } else if (field === "slot") {
      range = [0, 1440];
    } else if (field === "progress") {
      range = [0, 100];
    }
    if (!checkRange(num, range[0], range[1])) {
      this.out("ERR RANGE");
      return;
    }
    let applied = num;
    if (field === "slot" && num > 0) {
      applied = this.freeSlot(task, num);
    }
    this.pushUndo("SET", this.snapshot());
    task[field] = applied;
    this.out(`OK SET ${id} ${field} ${applied}`);
  }

  doDel(args) {
    if (args.length !== 1) {
      this.out("ERR ARGS");
      return;
    }
    const id = parseInteger(args[0]);
    if (id === null || id <= 0) {
      this.out("ERR BAD_ID");
      return;
    }
    if (!this.tasks.has(id)) {
      this.out("ERR NO_ID");
      return;
    }
    this.pushUndo("DEL", this.snapshot());
    this.tasks.delete(id);
    this.out(`OK DEL ${id}`);
  }

  doAlloc(args) {
    if (args.length !== 0) {
      this.out("ERR ARGS");
      return;
    }
    this.pushUndo("ALLOC", this.snapshot());
    const intervals = [];
    for (const task of this.sortedTasks()) {
      if (task.slot > 0) {
        intervals.push([task.slot, taskEnd(task)]);
      }
    }
    const result = algo.greedyAllocate(this.sortedTasks(), intervals);
    const ordered = result.assigned.slice().sort((a, b) => a.id - b.id);
    for (const task of ordered) {
      this.out(`ALLOC ${task.id} ${task.slot} ${taskEnd(task)}`);
    }
    this.out(`ALLOC_DONE ${result.assigned.length} ${result.lastEnd}`);
  }

  doProgress(args) {
    if (args.length !== 2) {
      this.out("ERR ARGS");
      return;
    }
    const id = parseInteger(args[0]);
    const delta = parseInteger(args[1]);
    if (id === null || delta === null) {
      this.out("ERR BAD_INT");
      return;
    }
    if (id <= 0) {
      this.out("ERR BAD_ID");
      return;
    }
    if (!this.tasks.has(id)) {
      this.out("ERR NO_ID");
      return;
    }
    const task = this.tasks.get(id);
    this.pushUndo("PROGRESS", this.snapshot());
    let value = task.progress + delta;
    if (value > 100) {
      value = 100;
    } else if (value < 0) {
      value = 0;
    }
    task.progress = value;
    this.out(`PROGRESS ${id} ${value} ${taskStatus(task)}`);
  }

  doRecommend(args) {
    if (args.length !== 1) {
      this.out("ERR ARGS");
      return;
    }
    const k = parseInteger(args[0]);
    if (k === null || k < 0) {
      this.out("ERR BAD_INT");
      return;
    }
    const ordered = algo.sortByKey(this.sortedTasks(), algo.recommendKey);
    const picked = ordered.slice(0, k);
    this.out(`RECOMMEND ${picked.length}`);
    let rank = 0;
    for (const task of picked) {
      rank += 1;
      this.out(`REC ${rank} ${task.id} ${algo.recommendScore(task)} ${task.title}`);
    }
  }

  doQuery(args) {
    if (args.length !== 3) {
      this.out("ERR ARGS");
      return;
    }
    const status = args[0];
    const lo = parseInteger(args[1]);
    const hi = parseInteger(args[2]);
    if (lo === null || hi === null) {
      this.out("ERR BAD_INT");
      return;
    }
    if (!isStatus(status)) {
      this.out("ERR STATUS");
      return;
    }
    const matches = [];
    for (const task of this.tasks.values()) {
      if (taskStatus(task) === status && algo.inWindow(task.progress, lo, hi)) {
        matches.push(task);
      }
    }
    const ordered = algo.sortByKey(matches, algo.queryKey);
    this.out(`QUERY ${ordered.length}`);
    for (const task of ordered) {
      this.out(`Q ${task.id} ${task.priority} ${task.progress} ${task.title}`);
    }
  }

  doStats(args) {
    if (args.length !== 0) {
      this.out("ERR ARGS");
      return;
    }
    const tasks = this.sortedTasks();
    let totalP = 0;
    let totalG = 0;
    let totalD = 0;
    let allocated = 0;
    const counts = { plan: 0, active: 0, progressing: 0, done: 0 };
    for (const task of tasks) {
      totalP += task.priority;
      totalG += task.progress;
      totalD += task.duration;
      counts[taskStatus(task)] += 1;
      if (task.slot > 0) {
        allocated += 1;
      }
    }
    this.out(`STATS ${tasks.length} ${fmt2(algo.average(totalP, tasks.length))} ${fmt2(algo.average(totalG, tasks.length))} ${totalD} ${allocated}`);
    this.out(`S plan=${counts.plan} active=${counts.active} progressing=${counts.progressing} done=${counts.done}`);
  }

  doReport(args) {
    if (args.length !== 0) {
      this.out("ERR ARGS");
      return;
    }
    const counts = algo.loadBuckets(this.sortedTasks());
    this.out(`REPORT ${counts.length}`);
    for (let i = 0; i < counts.length; i++) {
      this.out(`LOAD ${i * 120} ${counts[i]}`);
    }
    const top = algo.busiest(counts);
    this.out(`BUSIEST ${top.minute} ${top.best}`);
  }

  doUndo(args) {
    if (args.length !== 0) {
      this.out("ERR ARGS");
      return;
    }
    if (this.history.length === 0) {
      this.out("ERR EMPTY");
      return;
    }
    const entry = this.history.pop();
    this.tasks = entry.snap;
    this.out(`UNDO ${entry.op}`);
  }
}

function runLines(lines, engine) {
  const eng = engine || new Engine();
  let i = 0;
  while (i < lines.length) {
    const raw = lines[i].trim();
    i++;
    if (raw.length === 0) {
      continue;
    }
    const word = raw.split(/\s+/)[0];
    if (word === "QUIT" || word === "EOF") {
      break;
    }
    eng.handle(raw);
  }
  return eng;
}

module.exports = { Engine, runLines, taskStatus, taskEnd };
