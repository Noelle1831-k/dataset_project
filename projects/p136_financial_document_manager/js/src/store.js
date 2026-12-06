const { TODAY } = require("./parser");

class Document {
  constructor(id, dtype, amount, due, tag) {
    this.id = id;
    this.dtype = dtype;
    this.amount = amount;
    this.due = due;
    this.tag = tag;
  }

  copy() {
    return new Document(this.id, this.dtype, this.amount, this.due, this.tag);
  }

  status() {
    return this.due >= TODAY ? "ACTIVE" : "EXPIRED";
  }

  line() {
    return `DOC ${this.id} ${this.dtype} ${this.amount} ${this.due} ${this.tag} ${this.status()}`;
  }
}

class Store {
  constructor() {
    this.docs = [];
  }

  find(docId) {
    for (let index = 0; index < this.docs.length; index += 1) {
      if (this.docs[index].id === docId) {
        return index;
      }
    }
    return -1;
  }

  get(docId) {
    const index = this.find(docId);
    if (index < 0) {
      return null;
    }
    return this.docs[index];
  }

  contains(docId) {
    return this.find(docId) >= 0;
  }

  add(doc) {
    this.docs.push(doc);
  }

  removeAt(index) {
    const removed = this.docs[index];
    this.docs.splice(index, 1);
    return removed;
  }

  snapshot() {
    return this.docs.map((doc) => doc.copy());
  }

  restore(snapshot) {
    this.docs = snapshot.map((doc) => doc.copy());
  }
}

module.exports = { Document, Store };
