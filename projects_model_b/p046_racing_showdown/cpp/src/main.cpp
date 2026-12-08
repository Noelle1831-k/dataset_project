#include "common.hpp"
#include <cctype>

using namespace std;
using namespace engine;

class RacingApp {
public:
    RacingApp() : state_(), journal_(), registry_(state_) {}

    Status execute(const string &raw) {
        LexLine line;
        Status status = lexParse(raw, line);
        if (status != Status::Ok) {
            return status;
        }
        if (line.command == "EXIT" || line.command == "QUIT") {
            if (!line.pairs.empty()) return Status::Syntax;
            stop_ = true;
            return Status::Ok;
        }
        if (line.command == "INIT") return initCommand(line);
        if (line.command == "REGISTER") return registerCommand(line);
        if (line.command == "STRATEGY") return strategyCommand(line);
        if (line.command == "STEP") return stepCommand(line);
        if (line.command == "STANDINGS") return standingsCommand(line);
        if (line.command == "INSPECT") return inspectCommand(line);
        if (line.command == "UNDO") return undoCommand(line);
        return Status::Unknown;
    }

    bool stopped() const { return stop_; }

private:
    static DriveMode parseMode(const string &text) {
        if (text == "ATTACK") return DriveMode::Attack;
        if (text == "CONSERVE") return DriveMode::Conserve;
        return DriveMode::Pace;
    }

    Status initCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"track", "laps", "grip"}) != Status::Ok) return Status::Syntax;
        i64 track = 0, laps = 0, grip = 0;
        Status status = lexGetInt(line, "track", 1000, 5000, true, track);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "laps", 1, 20, true, laps);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "grip", 20, 100, true, grip);
        if (status != Status::Ok) return status;
        state_ = RaceState{};
        state_.config = RaceConfig{track, laps, grip};
        journal_.clear();
        registry_ = Registry(state_);
        cout << "OK INIT track=" << track << " laps=" << laps << " grip=" << grip
             << " tick=0 cars=0\n";
        return Status::Ok;
    }

    Status registerCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"id", "team", "speed", "grip", "boost", "mode", "aggression"}) != Status::Ok) {
            return Status::Syntax;
        }
        string cid, team, modeText;
        i64 speed = 0, grip = 0, boost = 0, aggression = 0;
        Status status = lexGetName(line, "id", true, cid);
        if (status != Status::Ok) return status;
        status = lexGetName(line, "team", true, team);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "speed", 1, 100, true, speed);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "grip", 1, 100, true, grip);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "boost", 1, 100, true, boost);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "aggression", 0, 100, false, aggression);
        if (status != Status::Ok) return status;
        status = lexGetChoice(line, "mode", {"PACE", "ATTACK", "CONSERVE"}, false, modeText);
        if (status != Status::Ok) return status;
        DriveMode mode = modeText.empty() ? DriveMode::Pace : parseMode(modeText);
        Car car = domMakeCar(cid, team, speed, grip, boost, mode, aggression);
        if (!domValid(car)) return Status::BadArg;
        if (registry_.has(cid)) return Status::Duplicate;
        if (registry_.count() >= static_cast<size_t>(MAX_CARS)) return Status::BadArg;
        journal_.push(state_);
        registry_.add(car);
        cout << "OK REGISTER id=" << cid << " team=" << team << " speed=" << speed
             << " grip=" << grip << " boost=" << boost << " mode=" << domModeName(mode)
             << " aggression=" << aggression << "\n";
        return Status::Ok;
    }

    Status strategyCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"id", "mode", "aggression"}) != Status::Ok) return Status::Syntax;
        string cid, modeText;
        i64 aggression = 0;
        Status status = lexGetName(line, "id", true, cid);
        if (status != Status::Ok) return status;
        status = lexGetChoice(line, "mode", {"PACE", "ATTACK", "CONSERVE"}, true, modeText);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "aggression", 0, 100, false, aggression);
        if (status != Status::Ok) return status;
        Car *car = registry_.find(cid);
        if (car == nullptr) return Status::NotFound;
        journal_.push(state_);
        status = opsApplyStrategy(*car, parseMode(modeText), aggression);
        if (status != Status::Ok) {
            journal_.popBack();
            return status;
        }
        cout << "OK STRATEGY id=" << cid << " mode=" << modeText
             << " aggression=" << aggression << "\n";
        return Status::Ok;
    }

    Status stepCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"n"}) != Status::Ok) return Status::Syntax;
        i64 count = 0;
        Status status = lexGetInt(line, "n", 1, 20, true, count);
        if (status != Status::Ok) return status;
        if (registry_.count() == 0) return Status::Empty;
        if (registry_.activeCount() == 0) return Status::Complete;
        journal_.push(state_);
        opsRunSteps(state_, count, cout);
        return Status::Ok;
    }

    Status standingsCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"team", "min_score", "sort", "top"}) != Status::Ok) return Status::Syntax;
        string team, sortMode;
        i64 minScore = 0, top = 0;
        Status status = lexGetName(line, "team", false, team);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "min_score", 0, 1000000, false, minScore);
        if (status != Status::Ok) return status;
        status = lexGetChoice(line, "sort", {"score", "dist", "energy"}, false, sortMode);
        if (status != Status::Ok) return status;
        status = lexGetInt(line, "top", 1, MAX_CARS, false, top);
        if (status != Status::Ok) return status;
        if (sortMode.empty()) sortMode = "score";
        if (top == 0) top = MAX_CARS;
        const string *teamFilter = team.empty() ? nullptr : &team;
        vector<const Car *> cohort = srchSelect(state_, teamFilter, minScore);
        if (cohort.empty()) return Status::Empty;
        vector<const Car *> ranked = srchRank(state_, teamFilter, minScore, sortMode, static_cast<size_t>(top));
        cout << "LEADERBOARD count=" << cohort.size() << " shown=" << ranked.size()
             << " sort=" << sortMode << "\n";
        for (size_t index = 0; index < ranked.size(); ++index) {
            cout << metRankLine(static_cast<i64>(index + 1), *ranked[index]) << "\n";
        }
        cout << metMetricLine(metEvaluate(cohort)) << "\n";
        return Status::Ok;
    }

    Status inspectCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"id"}) != Status::Ok) return Status::Syntax;
        string cid;
        Status status = lexGetName(line, "id", true, cid);
        if (status != Status::Ok) return status;
        Car *car = registry_.find(cid);
        if (car == nullptr) return Status::NotFound;
        cout << metCarLine(*car) << "\n";
        return Status::Ok;
    }

    Status undoCommand(const LexLine &line) {
        if (lexCheckKeys(line, {"steps"}) != Status::Ok) return Status::Syntax;
        i64 steps = 0;
        Status status = lexGetInt(line, "steps", 1, 50, false, steps);
        if (status != Status::Ok) return status;
        if (steps == 0) steps = 1;
        RaceState restored;
        status = journal_.undo(static_cast<int>(steps), restored);
        if (status != Status::Ok) return status;
        state_ = restored;
        registry_ = Registry(state_);
        cout << "OK UNDO steps=" << steps << " tick=" << state_.tick
             << " cars=" << state_.cars.size() << "\n";
        return Status::Ok;
    }

    RaceState state_;
    Journal journal_;
    Registry registry_;
    bool stop_ = false;
};

int main() {
    ios::sync_with_stdio(false);
    RacingApp app;
    string raw;
    while (getline(cin, raw)) {
        bool blank = true;
        for (char ch : raw) {
            if (!isspace(static_cast<unsigned char>(ch))) {
                blank = false;
                break;
            }
        }
        if (blank) continue;
        Status status = Status::Ok;
        try {
            status = app.execute(raw);
        } catch (...) {
            status = Status::Syntax;
        }
        if (status != Status::Ok) {
            cout << "ERR " << statusCode(status) << "\n";
        }
        if (app.stopped()) break;
    }
    return 0;
}
