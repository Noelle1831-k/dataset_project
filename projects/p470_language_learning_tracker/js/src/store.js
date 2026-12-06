const GOAL_MAX = 64;
const SESSION_MAX = 256;
const WORD_MAX = 128;

function newState() {
  return { goals: [], sessions: [], words: [] };
}

function cloneState(state) {
  return {
    goals: state.goals.map((goal) => ({ ...goal })),
    sessions: state.sessions.map((session) => ({ ...session })),
    words: state.words.map((word) => ({ ...word })),
  };
}

function findGoal(state, gid) {
  return state.goals.find((goal) => goal.id === gid) || null;
}

function findSession(state, sid) {
  return state.sessions.find((session) => session.id === sid) || null;
}

function findWord(state, wid) {
  return state.words.find((word) => word.id === wid) || null;
}

function addGoal(state, gid, target) {
  const goal = findGoal(state, gid);
  if (goal) {
    goal.target = target;
    return true;
  }
  if (state.goals.length >= GOAL_MAX) {
    return false;
  }
  state.goals.push({ id: gid, target });
  return true;
}

function addSession(state, sid, gid, minutes, day) {
  if (findSession(state, sid) || state.sessions.length >= SESSION_MAX) {
    return false;
  }
  state.sessions.push({ id: sid, gid, minutes, day });
  return true;
}

function upsertWord(state, wid, gid, term, mastery) {
  const word = findWord(state, wid);
  if (word) {
    word.gid = gid;
    word.term = term;
    word.mastery = mastery;
    return true;
  }
  if (state.words.length >= WORD_MAX) {
    return false;
  }
  state.words.push({ id: wid, gid, term, mastery });
  return true;
}

module.exports = { GOAL_MAX, SESSION_MAX, WORD_MAX, newState, cloneState, findGoal, findSession, findWord, addGoal, addSession, upsertWord };
