"use strict";

const CONV_LIMIT = 50;

class History {
  constructor() {
    this.log = [];
    this.convs = [];
    this.undone = 0;
  }

  recordDefine(rec) {
    this.log.push({ kind: "define", rec: Object.assign({}, rec) });
  }

  recordRemove(rec) {
    this.log.push({ kind: "remove", rec: Object.assign({}, rec) });
  }

  recordConv(src, dst, value, out) {
    this.convs.push({ src: src, dst: dst, value: value, out: out });
    if (this.convs.length > CONV_LIMIT) {
      this.convs.shift();
    }
  }

  undo(store, count) {
    const available = this.log.length;
    const take = count > available ? available : count;
    let done = 0;
    while (done < take) {
      const entry = this.log.pop();
      const rec = entry.rec;
      if (entry.kind === "define") {
        store.delete(rec.name);
      } else {
        store.insert(rec.name, rec.dim, rec.factor, rec.offset, false);
      }
      done += 1;
      this.undone += 1;
    }
    return done;
  }

  recent(count) {
    const total = this.convs.length;
    const take = count > total ? total : count;
    const out = [];
    let index = total - 1;
    while (index >= 0 && out.length < take) {
      out.push(this.convs[index]);
      index -= 1;
    }
    return out;
  }

  convCount() {
    return this.convs.length;
  }
}

module.exports = { History, CONV_LIMIT };
