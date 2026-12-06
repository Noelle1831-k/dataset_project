function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function exerciseLines(state, category) {
  const ids = Object.keys(state.exercises).sort(compareIds);
  const chosen = [];
  for (const id of ids) {
    const item = state.exercises[id];
    if (category === undefined || item.category === category) {
      chosen.push(item);
    }
  }
  const lines = [`EXLIST ${chosen.length}`];
  for (const item of chosen) {
    lines.push(`EX ${item.id} ${item.name} ${item.category} ${item.minutes} ${item.intensity} ${item.equipment} ${item.calories} ${item.popularity}`);
  }
  return lines;
}

function profileLine(user) {
  return `USER ${user.id} ${user.level} ${user.goal} ${user.maxMinutes} ${user.equipment} ${user.sessions} ${user.totalMinutes} ${user.totalCalories}`;
}

function planLines(plan) {
  const lines = [`PLAN ${plan.id} ${plan.userId} ${plan.items.length} ${plan.minutes} ${plan.calories}`];
  for (const item of plan.items) {
    lines.push(`ITEM ${item.id} ${item.minutes} ${item.intensity}`);
  }
  return lines;
}

module.exports = { exerciseLines, profileLine, planLines };
