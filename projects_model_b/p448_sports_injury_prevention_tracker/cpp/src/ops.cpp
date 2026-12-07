#include "common.hpp"
#include <sstream>
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository& repository) : repository_(repository) {}

bool OperationEngine::register_athlete(const Args& args, const string& sport,
                                       vector<string>& lines) {
    if (!unknown_arg(args, {"id", "sport", "readiness", "name"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    string athlete_id;
    string error = as_token(args, "id", athlete_id);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    i64 readiness = 0;
    error = as_int(args, "readiness", 0, 100, true, readiness);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    if (repository_.athlete(athlete_id) != nullptr) {
        lines.push_back("ERR DUP_ID");
        return false;
    }
    string name;
    if (args.count("name") > 0) {
        error = as_token(args, "name", name);
        if (!error.empty()) {
            lines.push_back("ERR " + error);
            return false;
        }
    } else {
        name = "";
    }
    repository_.add_athlete_from(athlete_id, sport, readiness, name);
    lines.push_back("OK REGISTER athlete=" + athlete_id + " sport=" + sport +
                    " readiness=" + to_string(readiness));
    return true;
}

bool OperationEngine::log_injury(const Args& args, vector<string>& lines) {
    if (!unknown_arg(args, {"athlete", "injury", "severity", "days"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    string athlete_id;
    string injury;
    string error = as_token(args, "athlete", athlete_id);
    if (error.empty()) {
        error = as_token(args, "injury", injury);
    }
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    i64 severity = 0;
    i64 days = 0;
    error = as_int(args, "severity", 1, 5, true, severity);
    if (error.empty()) {
        error = as_int(args, "days", 1, 365, true, days);
    }
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    if (repository_.athlete(athlete_id) == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    Episode episode = repository_.add_episode(athlete_id, injury, severity, days);
    lines.push_back("OK LOG episode=" + episode.episode_id + " athlete=" + athlete_id +
                    " status=" + status_for(episode.progress));
    return true;
}

bool OperationEngine::update_progress(const Args& args, vector<string>& lines) {
    if (!unknown_arg(args, {"episode", "progress"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    string episode_id;
    string error = as_token(args, "episode", episode_id);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    i64 progress = 0;
    error = as_int(args, "progress", 0, 100, true, progress);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    Episode* episode = repository_.mutable_episode(episode_id);
    if (episode == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    episode->progress = progress;
    lines.push_back("OK UPDATE episode=" + episode_id + " progress=" + to_string(progress) +
                    " status=" + status_for(progress));
    return true;
}

bool OperationEngine::plan(const Args& args, vector<string>& lines) {
    if (!unknown_arg(args, {"athlete"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    string athlete_id;
    string error = as_token(args, "athlete", athlete_id);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    const Athlete* athlete = repository_.athlete(athlete_id);
    if (athlete == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    vector<Episode> episodes = repository_.episodes_for(athlete_id);
    i64 score = prevention_score(*athlete, episodes);
    Summary stats = summarize(episodes);
    i64 active = stats.open + stats.rehab;
    ostringstream output;
    output << "OK PLAN athlete=" << athlete_id << " score=" << score
           << " open=" << stats.open << " rehab=" << stats.rehab
           << " cleared=" << stats.cleared << " avg_severity=" << stats.avg_severity
           << " median_days=" << stats.median_days
           << " advice=" << advice_for(score, active);
    lines.push_back(output.str());
    return true;
}
