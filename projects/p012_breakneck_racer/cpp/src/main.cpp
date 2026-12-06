#include "app.hpp"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

static string upper_of(const string &text) {
    string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
        out.push_back(ch);
    }
    return out;
}

static string err_of(const string &code) {
    return "ERR " + code;
}

class Engine {
public:
    Store store;
    History history;

    string do_init(const vector<string> &tok) {
        if (tok.size() != 1) {
            return err_of("ARG");
        }
        ll cap = 0;
        if (!int_parse(tok[0], cap)) {
            return err_of("ARG");
        }
        if (cap < 8 || cap > 512) {
            return err_of("RANGE");
        }
        store.reset(static_cast<int>(cap));
        history.clear();
        return "OK INIT";
    }

    string do_car(const vector<string> &tok) {
        if (tok.size() != 6) {
            return err_of("ARG");
        }
        if (!ident_ok(tok[0])) {
            return err_of("ID");
        }
        Car car;
        string err;
        if (!car_build(tok, car, err)) {
            return err_of(err);
        }
        history.push(take_snapshot(store));
        if (!car_put(store, car)) {
            history.undo(store, 1);
            return err_of("CAP");
        }
        return "OK CAR " + car.cid;
    }

    string do_track(const vector<string> &tok) {
        if (tok.size() != 4) {
            return err_of("ARG");
        }
        if (!ident_ok(tok[0])) {
            return err_of("ID");
        }
        Track track;
        string err;
        if (!track_build(tok, track, err)) {
            return err_of(err);
        }
        history.push(take_snapshot(store));
        if (!track_put(store, track)) {
            history.undo(store, 1);
            return err_of("CAP");
        }
        return "OK TRACK " + track.tid;
    }

    string do_race(const vector<string> &tok) {
        if (tok.size() < 4) {
            return err_of("ARG");
        }
        if (!ident_ok(tok[0])) {
            return err_of("ID");
        }
        Race race;
        string err;
        if (!race_build(store, tok, race, err)) {
            return err_of(err);
        }
        history.push(take_snapshot(store));
        if (!race_put(store, race)) {
            history.undo(store, 1);
            return err_of("CAP");
        }
        ostringstream os;
        os << "OK RACE " << race.rid << " " << race.cars.size();
        return os.str();
    }

    string do_tick(const vector<string> &tok) {
        if (tok.size() != 2) {
            return err_of("ARG");
        }
        map<string, Race>::iterator it = store.races.find(tok[0]);
        if (it == store.races.end()) {
            return err_of("NOENT");
        }
        ll steps = 0;
        if (!int_parse(tok[1], steps)) {
            return err_of("ARG");
        }
        if (steps < 1 || steps > 50) {
            return err_of("RANGE");
        }
        Race &race = it->second;
        history.push(take_snapshot(store));
        RaceCar *leader = advance_race(store, race, static_cast<int>(steps));
        ostringstream os;
        os << "OK TICK " << race.rid << " " << race.tick << " " << leader->cid
           << " " << leader->progress;
        return os.str();
    }

    string do_undo(const vector<string> &tok) {
        if (tok.size() != 1) {
            return err_of("ARG");
        }
        ll want = 0;
        if (!int_parse(tok[0], want)) {
            return err_of("ARG");
        }
        if (want < 1 || want > 32) {
            return err_of("RANGE");
        }
        if (history.depth() == 0) {
            return err_of("STATE");
        }
        int done = history.undo(store, static_cast<int>(want));
        ostringstream os;
        os << "OK UNDO " << done;
        return os.str();
    }

    string do_stats(const vector<string> &tok) {
        if (tok.size() != 1) {
            return err_of("ARG");
        }
        map<string, Race>::const_iterator it = store.races.find(tok[0]);
        if (it == store.races.end()) {
            return err_of("NOENT");
        }
        return stats_line(it->second);
    }

    string dispatch(const string &line) {
        vector<string> tokens = tokens_split(line);
        if (tokens.empty()) {
            return "";
        }
        string name = upper_of(tokens[0]);
        vector<string> payload(tokens.begin() + 1, tokens.end());
        if (name == "QUIT") {
            return "__EXIT__";
        }
        if (name == "INIT") {
            return do_init(payload);
        }
        if (!store.initialized) {
            return err_of("STATE");
        }
        if (name == "CAR") {
            return do_car(payload);
        }
        if (name == "TRACK") {
            return do_track(payload);
        }
        if (name == "RACE") {
            return do_race(payload);
        }
        if (name == "TICK") {
            return do_tick(payload);
        }
        if (name == "UNDO") {
            return do_undo(payload);
        }
        if (name == "QUERY") {
            return query_handle(store, payload);
        }
        if (name == "STATS") {
            return do_stats(payload);
        }
        return err_of("ARG");
    }
};

int main(void) {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        string result = engine.dispatch(line);
        if (result.empty()) {
            continue;
        }
        if (result == "__EXIT__") {
            return 0;
        }
        cout << result << "\n";
    }
    return 0;
}
