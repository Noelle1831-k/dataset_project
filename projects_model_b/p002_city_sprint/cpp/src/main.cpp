#include "common.hpp"

using namespace std;
using namespace engine;

bool dispatch(const Command &command, Repository &repository, JournalLog &journal,
              OperationEngine &engine) {
    const string &cmd = command.name;
    if (cmd == "REGISTER") {
        checkKeys(command, {"id", "car", "pace", "grip"});
        string id = decodeId(command);
        Car car = decodeCar(command, "car");
        int pace = static_cast<int>(decodeInt(command, "pace", 0, 100));
        int grip = static_cast<int>(decodeInt(command, "grip", 0, 100));
        Racer racer = engine.registerRacer(id, car, pace, grip);
        cout << "OK REGISTER id=" << racer.id << " status=" << statusName(racer.status)
             << " score=0 best=-1 penalty=0\n";
    } else if (cmd == "SPRINT") {
        checkKeys(command, {"id", "laps", "traffic", "weather"});
        string id = decodeId(command);
        int laps = static_cast<int>(decodeInt(command, "laps", 1, 8));
        int traffic = static_cast<int>(decodeInt(command, "traffic", 0, 100));
        Weather weather = decodeWeather(command, "weather", false);
        SprintResult result = engine.sprint(id, laps, traffic, weather);
        cout << "OK SPRINT id=" << result.racer.id << " time=" << result.time
             << " points=" << result.points << " best=" << result.racer.bestMs
             << " runs=" << result.racer.runs << " score=" << result.racer.score
             << " status=" << statusName(result.racer.status) << "\n";
    } else if (cmd == "PENALTY") {
        checkKeys(command, {"id", "points"});
        string id = decodeId(command);
        int points = static_cast<int>(decodeInt(command, "points", 1, 50));
        Racer racer = engine.penalty(id, points);
        cout << "OK PENALTY id=" << racer.id << " penalty=" << racer.penalty
             << " status=" << statusName(racer.status) << "\n";
    } else if (cmd == "UNDO") {
        checkKeys(command, {});
        if (!journal.undo(repository)) throw OperationError("EMPTY_JOURNAL");
        cout << "OK UNDO remaining=" << journal.depth() << "\n";
    } else if (cmd == "FILTER") {
        checkKeys(command, {"status", "car", "min_net"});
        FilterSpec spec;
        spec.hasStatus = command.pairs.count("status") != 0;
        spec.hasCar = command.pairs.count("car") != 0;
        spec.hasMinNet = command.pairs.count("min_net") != 0;
        if (spec.hasStatus) spec.status = decodeStatus(command, "status");
        if (spec.hasCar) spec.car = decodeCar(command, "car");
        if (spec.hasMinNet) spec.minNet = decodeInt(command, "min_net", -1000000000, 1000000000);
        for (const string &line : renderFilter(filterRacers(repository, spec))) cout << line << "\n";
    } else if (cmd == "LEADERBOARD") {
        checkKeys(command, {"metric", "k"});
        Metric metric = decodeMetric(command, "metric", false);
        int limit = static_cast<int>(decodeInt(command, "k", 1, 20, false, 5));
        for (const string &line : renderLeaderboard(metric, leaderRows(repository, metric, limit))) {
            cout << line << "\n";
        }
    } else if (cmd == "INSPECT") {
        checkKeys(command, {"id"});
        string id = decodeId(command);
        Racer *racer = repository.get(id);
        if (racer == nullptr) throw OperationError("NOT_FOUND");
        cout << inspectLine(*racer) << "\n";
    } else if (cmd == "REPORT") {
        checkKeys(command, {});
        cout << renderReport(repository) << "\n";
    } else if (cmd == "EXIT" || cmd == "QUIT") {
        if (!command.pairs.empty()) throw ParseError("BAD_ARG");
        return true;
    } else {
        throw ParseError("UNKNOWN_COMMAND");
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    Repository repository;
    JournalLog journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            Command command = parseLine(line);
            if (dispatch(command, repository, journal, engine)) break;
        } catch (const ParseError &error) {
            cout << "ERR " << error.code() << "\n";
        } catch (const OperationError &error) {
            cout << "ERR " << error.code() << "\n";
        }
    }
    return 0;
}
