#include "app.hpp"

Aggregate aggregate(const Battlefield &bf) {
  Aggregate agg;
  agg.alive = 0;
  agg.hpTotal = 0;
  agg.atkTotal = 0;
  std::vector<Unit> live = bf.live();
  for (std::size_t i = 0; i < live.size(); i += 1) {
    agg.alive += 1;
    agg.hpTotal += live[i].hp;
    agg.atkTotal += live[i].atk;
  }
  agg.allies = countSide(bf, 0);
  agg.enemies = countSide(bf, 1);
  agg.hpAvg = 0;
  if (agg.alive > 0) {
    agg.hpAvg = agg.hpTotal / agg.alive;
  }
  agg.atkAvg = 0;
  if (agg.alive > 0) {
    agg.atkAvg = agg.atkTotal / agg.alive;
  }
  agg.kills = bf.kills;
  agg.tick = bf.tick;
  return agg;
}

std::vector<int> kindHistogram(const Battlefield &bf) {
  std::vector<int> hist(3, 0);
  std::vector<Unit> live = bf.live();
  for (std::size_t i = 0; i < live.size(); i += 1) {
    if (live[i].kind == 0) {
      hist[0] += 1;
    } else if (live[i].kind == 1) {
      hist[1] += 1;
    } else if (live[i].kind == 2) {
      hist[2] += 1;
    }
  }
  return hist;
}

std::vector<std::string> stats(const Battlefield &bf) {
  std::vector<std::string> out;
  Aggregate agg = aggregate(bf);
  std::vector<int> hist = kindHistogram(bf);
  out.push_back("STATS alive=" + std::to_string(agg.alive) + " allies=" +
                std::to_string(agg.allies) + " enemies=" +
                std::to_string(agg.enemies) + " hp_total=" +
                std::to_string(agg.hpTotal) + " hp_avg=" +
                std::to_string(agg.hpAvg));
  out.push_back("KINDS inf=" + std::to_string(hist[0]) + " cav=" +
                std::to_string(hist[1]) + " art=" + std::to_string(hist[2]) +
                " kills=" + std::to_string(agg.kills) + " tick=" +
                std::to_string(agg.tick));
  out.push_back("END 2");
  return out;
}
