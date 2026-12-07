#include "app.hpp"

using namespace std;

long long meanHp(World &w) {
  long long total = 0;
  int count = 0;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    const Entity &ent = w.entities[i];
    if (!ent.active) {
      continue;
    }
    total += ent.hp;
    count += 1;
  }
  if (count == 0) {
    return 0;
  }
  return total / count;
}

Entity *bestScore(World &w) {
  Entity *best = NULL;
  for (size_t i = 0; i < w.entities.size(); i += 1) {
    Entity &ent = w.entities[i];
    if (!ent.active) {
      continue;
    }
    if (best == NULL) {
      best = &ent;
      continue;
    }
    if (ent.score > best->score) {
      best = &ent;
      continue;
    }
    if (ent.score == best->score && ent.eid < best->eid) {
      best = &ent;
    }
  }
  return best;
}

vector<string> statsReport(World &w, History &h) {
  vector<string> out;
  char buf[200];
  int active = activeCount(w);
  snprintf(buf, sizeof(buf), "STATS tick=%lld entities=%d active=%d projectiles=%d", w.tick,
           static_cast<int>(w.entities.size()), active, static_cast<int>(w.shots.size()));
  out.push_back(string(buf));
  snprintf(buf, sizeof(buf), "SCORE total=%lld kills=%lld losses=%lld", w.score, w.kills, w.losses);
  out.push_back(string(buf));
  snprintf(buf, sizeof(buf), "KINDS player=%d alien=%d boss=%d powerup=%d",
           kindCount(w, "player"), kindCount(w, "alien"), kindCount(w, "boss"),
           kindCount(w, "powerup"));
  out.push_back(string(buf));
  snprintf(buf, sizeof(buf), "MEAN hp=%lld", meanHp(w));
  out.push_back(string(buf));
  Entity *champ = bestScore(w);
  if (champ == NULL) {
    out.push_back("MAXSCORE id=- score=0");
  } else {
    snprintf(buf, sizeof(buf), "MAXSCORE id=%s score=%d", champ->eid.c_str(), champ->score);
    out.push_back(string(buf));
  }
  snprintf(buf, sizeof(buf), "UNDO depth=%d", historyDepth(h));
  out.push_back(string(buf));
  return out;
}

vector<string> stateReport(World &w, History &h) {
  vector<string> out;
  if (!w.inited) {
    out.push_back("ERR NOINIT");
    return out;
  }
  char buf[200];
  snprintf(buf, sizeof(buf), "STATE %lld %d %d %d %lld %lld %lld %d", w.tick,
           static_cast<int>(w.entities.size()), activeCount(w), static_cast<int>(w.shots.size()),
           w.score, w.kills, w.losses, historyDepth(h));
  out.push_back(string(buf));
  return out;
}

long long capacity(World &w) {
  return MAX_ENTITIES - static_cast<long long>(w.entities.size());
}
