const store = require("./store");
const history = require("./history");
const query = require("./query");

function doNew(app, name, cap) {
  if (store.findDs(app, name) >= 0) {
    console.log("ERR EXISTS");
    return;
  }
  const index = store.createDs(app, name, cap);
  if (index < 0) {
    console.log("ERR LIMIT");
    return;
  }
  history.push(app, history.ACT_NEW, index, 0, 0, cap);
  console.log("OK NEW " + name + " " + cap);
}

function doAdd(app, name, value) {
  const index = store.findDs(app, name);
  if (index < 0) {
    console.log("ERR NOENT");
    return;
  }
  const ds = app.sets[index];
  if (ds.values.length >= ds.cap) {
    console.log("ERR CAP");
    return;
  }
  const slot = ds.values.length;
  ds.values.push(value);
  history.push(app, history.ACT_ADD, index, slot, 0, value);
  console.log("OK ADD " + name + " " + ds.values.length);
}

function doDel(app, name, value) {
  const index = store.findDs(app, name);
  if (index < 0) {
    console.log("ERR NOENT");
    return;
  }
  const ds = app.sets[index];
  const slot = query.findFirst(ds, value);
  if (slot < 0) {
    console.log("ERR NOVAL");
    return;
  }
  const old = store.removeAt(ds, slot);
  history.push(app, history.ACT_DEL, index, slot, old, 0);
  console.log("OK DEL " + name + " " + ds.values.length);
}

function doSet(app, name, slot, value) {
  const index = store.findDs(app, name);
  if (index < 0) {
    console.log("ERR NOENT");
    return;
  }
  const ds = app.sets[index];
  if (slot < 0 || slot >= ds.values.length) {
    console.log("ERR IDX");
    return;
  }
  const old = store.setAt(ds, slot, value);
  history.push(app, history.ACT_SET, index, slot, old, value);
  console.log("OK SET " + name + " " + slot + " " + value);
}

module.exports = { doNew, doAdd, doDel, doSet };
