#include "common.hpp"
using namespace std;
using namespace engine;

void Repository::add_athlete_from(const string& athlete_id, const string& sport,
                                  i64 readiness, const string& name) {
    Athlete athlete;
    athlete.athlete_id = athlete_id;
    athlete.sport = sport;
    athlete.readiness = readiness;
    athlete.name = name;
    athletes_[athlete_id] = athlete;
}

Episode Repository::add_episode(const string& athlete_id, const string& injury,
                                i64 severity, i64 days, i64 progress) {
    Episode episode;
    episode.episode_id = "E" + to_string(next_episode_);
    episode.athlete_id = athlete_id;
    episode.injury = injury;
    episode.severity = severity;
    episode.days = days;
    episode.progress = progress;
    next_episode_ += 1;
    episodes_[episode.episode_id] = episode;
    return episode;
}

const Athlete* Repository::athlete(const string& athlete_id) const {
    auto found = athletes_.find(athlete_id);
    return found == athletes_.end() ? nullptr : &found->second;
}

const Episode* Repository::episode(const string& episode_id) const {
    auto found = episodes_.find(episode_id);
    return found == episodes_.end() ? nullptr : &found->second;
}

Episode* Repository::mutable_episode(const string& episode_id) {
    auto found = episodes_.find(episode_id);
    return found == episodes_.end() ? nullptr : &found->second;
}

vector<Episode> Repository::episodes_for(const string& athlete_id) const {
    vector<Episode> result;
    for (const auto& item : episodes_) {
        if (item.second.athlete_id == athlete_id) {
            result.push_back(item.second);
        }
    }
    sort(result.begin(), result.end(), [](const Episode& left, const Episode& right) {
        return left.episode_id < right.episode_id;
    });
    return result;
}

vector<Episode> Repository::all_episodes() const {
    vector<Episode> result;
    for (const auto& item : episodes_) {
        result.push_back(item.second);
    }
    return result;
}

vector<Athlete> Repository::all_athletes() const {
    vector<Athlete> result;
    for (const auto& item : athletes_) {
        result.push_back(item.second);
    }
    return result;
}

pair<i64, i64> Repository::counts() const {
    return {static_cast<i64>(athletes_.size()), static_cast<i64>(episodes_.size())};
}

Snapshot Repository::snapshot() const {
    Snapshot state;
    state.athletes = athletes_;
    state.episodes = episodes_;
    state.next_episode = next_episode_;
    return state;
}

void Repository::restore(const Snapshot& state) {
    athletes_ = state.athletes;
    episodes_ = state.episodes;
    next_episode_ = state.next_episode;
}
