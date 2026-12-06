// State transitions for representatives, territories, assignments and sales.

const parser = require("./parser");
const storeMod = require("./store");

function commit(storeObj, hist) {
  if (hist !== null) {
    hist.push(storeObj.snapshot());
  }
}

function cmdAddRep(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 1);
  if (fields.length !== 1) {
    return ["ERR ARGS"];
  }
  const rid = fields[0];
  if (!parser.validId(rid)) {
    return ["ERR SYNTAX"];
  }
  if (!parser.validName(tail)) {
    return ["ERR ARGS"];
  }
  if (storeObj.rep(rid) !== null) {
    return ["ERR DUP"];
  }
  commit(storeObj, hist);
  storeObj.addRep(rid, tail);
  return ["OK REP " + rid];
}

function cmdAddTerr(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 3);
  if (fields.length !== 3) {
    return ["ERR ARGS"];
  }
  const tid = fields[0];
  const quota = parser.parseNonNegative(fields[1]);
  const region = fields[2];
  if (!parser.validId(tid)) {
    return ["ERR SYNTAX"];
  }
  if (quota === null || !parser.validRegion(region)) {
    return ["ERR ARGS"];
  }
  if (!parser.validName(tail)) {
    return ["ERR ARGS"];
  }
  if (storeObj.terr(tid) !== null) {
    return ["ERR DUP"];
  }
  commit(storeObj, hist);
  storeObj.addTerr(tid, tail, quota, region);
  return ["OK TERR " + tid];
}

function cmdAssign(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 2);
  if (fields.length !== 2 || tail !== "") {
    return ["ERR ARGS"];
  }
  const terr = storeObj.terr(fields[0]);
  if (terr === null) {
    return ["ERR NOENT"];
  }
  const rep = storeObj.rep(fields[1]);
  if (rep === null) {
    return ["ERR NOENT"];
  }
  if (!rep.active) {
    return ["ERR INACTIVE"];
  }
  if (terr.rep !== null) {
    return ["ERR CONFLICT"];
  }
  commit(storeObj, hist);
  terr.rep = rep.rid;
  return ["OK ASSIGN " + terr.tid + " " + rep.rid];
}

function cmdRecord(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 2);
  if (fields.length !== 2 || tail !== "") {
    return ["ERR ARGS"];
  }
  const terr = storeObj.terr(fields[0]);
  if (terr === null) {
    return ["ERR NOENT"];
  }
  const amount = parser.parseIntStrict(fields[1]);
  if (amount === null) {
    return ["ERR ARGS"];
  }
  const total = terr.sales + amount;
  if (total < 0 || total > storeMod.MAX_SALES) {
    return ["ERR DOMAIN"];
  }
  commit(storeObj, hist);
  terr.sales = total;
  return ["OK RECORD " + terr.tid + " " + total];
}

function cmdUnassign(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 1);
  if (fields.length !== 1 || tail !== "") {
    return ["ERR ARGS"];
  }
  const terr = storeObj.terr(fields[0]);
  if (terr === null || terr.rep === null) {
    return ["ERR NOENT"];
  }
  commit(storeObj, hist);
  terr.rep = null;
  return ["OK UNASSIGN " + terr.tid];
}

function cmdSetActive(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 2);
  if (fields.length !== 2 || tail !== "") {
    return ["ERR ARGS"];
  }
  const rep = storeObj.rep(fields[0]);
  if (rep === null) {
    return ["ERR NOENT"];
  }
  const flag = parser.parseNonNegative(fields[1]);
  if (flag === null || flag > 1) {
    return ["ERR DOMAIN"];
  }
  if (flag === 0 && rep.active) {
    const held = storeObj.assignedTerrs(rep.rid);
    if (held.length > 0) {
      return ["ERR CONFLICT"];
    }
  }
  commit(storeObj, hist);
  rep.active = flag === 1;
  return ["OK ACTIVE " + rep.rid + " " + flag];
}

function cmdDelRep(storeObj, hist, rest) {
  const { fields, tail } = parser.splitFields(rest, 1);
  if (fields.length !== 1 || tail !== "") {
    return ["ERR ARGS"];
  }
  const rep = storeObj.rep(fields[0]);
  if (rep === null) {
    return ["ERR NOENT"];
  }
  if (storeObj.assignedTerrs(rep.rid).length > 0) {
    return ["ERR CONFLICT"];
  }
  commit(storeObj, hist);
  storeObj.dropRep(rep.rid);
  return ["OK DEL " + rep.rid];
}

module.exports = {
  commit,
  cmdAddRep,
  cmdAddTerr,
  cmdAssign,
  cmdRecord,
  cmdUnassign,
  cmdSetActive,
  cmdDelRep,
};
