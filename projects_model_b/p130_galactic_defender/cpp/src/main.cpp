#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

class Application {
public:
    bool handle(const string &line) {
        string command;
        Fields fields;
        bool blank = false;
        Status status = lex_split_line(line, command, fields, blank);
        if (status != Status::Ok) {
            report(status);
            return false;
        }
        if (blank) return false;
        if (command == "EXIT" || command == "QUIT") {
            if (!fields.empty()) {
                report(Status::BadArg);
                return false;
            }
            cout << "OK BYE\n";
            return true;
        }
        vector<string> lines;
        if (command == "INIT") status = ops_init(engine_, fields, lines);
        else if (command == "REGISTER") status = ops_register(engine_, fields, lines);
        else if (command == "SCAN") status = ops_scan(engine_, fields, lines);
        else if (command == "ENGAGE") status = ops_engage(engine_, fields, lines);
        else if (command == "ROLLBACK") status = ops_rollback(engine_, fields, lines);
        else if (command == "INSPECT") status = inspect(fields, lines);
        else if (command == "RANK") status = rank(fields, lines);
        else status = Status::Unknown;
        if (status != Status::Ok) {
            report(status);
            return false;
        }
        for (const string &output : lines) cout << output << "\n";
        return false;
    }

private:
    Engine engine_;

    void report(Status status) const {
        cout << "ERR " << status_text(status) << "\n";
    }

    Status inspect(const Fields &fields, vector<string> &lines) {
        if (!engine_.registry.initialized) return Status::NotReady;
        if (fields.size() == 1 && fields.count("pilot") != 0) {
            string ident;
            Status status = lex_parse_id(fields.at("pilot"), ident);
            if (status != Status::Ok) return status;
            const Pilot *pilot = reg_find_pilot(engine_.registry, ident);
            if (pilot == nullptr) return Status::NotFound;
            lines.push_back(
                "PILOT id=" + ident + " ship=" + to_string(pilot->ship) +
                " hull=" + to_string(pilot->hull) +
                " max_hull=" + to_string(pilot->max_hull) +
                " status=" + pilot_state_text(pilot->status) +
                " kills=" + to_string(pilot->kills) +
                " score=" + to_string(pilot->score) +
                " shots=" + to_string(pilot->shots));
            return Status::Ok;
        }
        if (fields.size() == 1 && fields.count("sector") != 0) {
            string ident;
            Status status = lex_parse_id(fields.at("sector"), ident);
            if (status != Status::Ok) return status;
            const Sector *sector = reg_find_sector(engine_.registry, ident);
            if (sector == nullptr) return Status::NotFound;
            lines.push_back(
                "SECTOR id=" + ident + " threat=" + to_string(sector->threat) +
                " integrity=" + to_string(sector->integrity) +
                " max_integrity=" + to_string(sector->max_integrity) +
                " reward=" + to_string(sector->reward) +
                " status=" + sector_state_text(sector->status) +
                " visits=" + to_string(sector->visits) +
                " damage=" + to_string(sector->damage));
            return Status::Ok;
        }
        return Status::BadArg;
    }

    Status rank(const Fields &fields, vector<string> &lines) {
        if (!engine_.registry.initialized) return Status::NotReady;
        Status status = lex_require_keys(fields, {"metric", "limit"});
        if (status != Status::Ok) return status;
        string metric = fields.at("metric");
        for (char &ch : metric) ch = static_cast<char>(tolower(ch));
        i64 probe = 0;
        Pilot placeholder;
        if (!srch_metric_value(placeholder, metric, probe)) return Status::BadArg;
        i64 limit = 0;
        status = lex_parse_int(fields.at("limit"), 1, 10, limit);
        if (status != Status::Ok) return status;
        vector<const Pilot *> ranked = srch_rank(engine_.registry, metric, limit);
        lines.push_back("RANK metric=" + metric +
                        " count=" + to_string(ranked.size()));
        i64 place = 1;
        for (const Pilot *pilot : ranked) {
            lines.push_back(met_rank_row(place, *pilot, metric));
            ++place;
        }
        Metrics metrics = met_compute(engine_.registry,
                                      static_cast<i64>(jrn_depth(engine_.journal)));
        lines.push_back(met_stats_line(metrics));
        return Status::Ok;
    }
};

}  // namespace engine

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Application app;
    string line;
    while (getline(cin, line)) {
        if (app.handle(line)) break;
    }
    return 0;
}
