const { GOAL_MAX, WORD_MAX, addGoal, addSession, findGoal, findSession, findWord, upsertWord } = require("./store");
const { remember } = require("./history");

function setGoal(state, history, gid, target) {
  if (!findGoal(state, gid) && state.goals.length >= GOAL_MAX) {
    return "FULL";
  }
  remember(history, state, "GOAL");
  addGoal(state, gid, target);
  return null;
}

function createSession(state, history, sid, gid, minutes, day) {
  if (findSession(state, sid)) {
    return "DUP_ID";
  }
  remember(history, state, "SESSION");
  if (!addSession(state, sid, gid, minutes, day)) {
    history.pop();
    return "FULL";
  }
  return null;
}

function putWord(state, history, wid, gid, term, mastery) {
  if (!findWord(state, wid) && state.words.length >= WORD_MAX) {
    return "FULL";
  }
  remember(history, state, "WORD");
  if (!upsertWord(state, wid, gid, term, mastery)) {
    history.pop();
    return "FULL";
  }
  return null;
}

function removeGoal(state, history, gid) {
  if (!findGoal(state, gid)) {
    return "NO_GOAL";
  }
  remember(history, state, "DROP_G");
  state.goals = state.goals.filter((goal) => goal.id !== gid);
  state.sessions = state.sessions.filter((session) => session.gid !== gid);
  state.words = state.words.filter((word) => word.gid !== gid);
  return null;
}

function removeSession(state, history, sid) {
  if (!findSession(state, sid)) {
    return "NO_SESSION";
  }
  remember(history, state, "DROP_S");
  state.sessions = state.sessions.filter((session) => session.id !== sid);
  return null;
}

function removeWord(state, history, wid) {
  if (!findWord(state, wid)) {
    return "NO_WORD";
  }
  remember(history, state, "DROP_W");
  state.words = state.words.filter((word) => word.id !== wid);
  return null;
}

module.exports = { setGoal, createSession, putWord, removeGoal, removeSession, removeWord };
