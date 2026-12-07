#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

class ProfilerApp {
public:
    ProfilerApp() : engine_(registry_, journal_) {}

    vector<string> dispatch(const string &command, const Params &params) {
        if (command == "REGISTER") return {engine_.registerDataset(params)};
        if (command == "UPDATE") return {engine_.updateDataset(params)};
        if (command == "REMOVE") return {engine_.removeDataset(params)};
        if (command == "ROLLBACK") return {engine_.rollback(params)};
        if (command == "PROFILE") {
            rejectUnknown(params, {"id", "band"});
            requireKeys(params, {"id"});
            Dataset *dataset = registry_.get(decodeId(params.at("id")));
            if (dataset == nullptr) throw ProtocolError("NOT_FOUND");
            i64 band = params.count("band") != 0
                ? decodeInt64(params.at("band"), "band", 0, 1000000000) : 0;
            return {formatProfile(*dataset, band)};
        }
        if (command == "RANK") return rankDatasets(registry_, params);
        if (command == "FILTER") return filterDatasets(registry_, params);
        throw ProtocolError("UNKNOWN_CMD");
    }

    int run() {
        string line;
        while (getline(cin, line)) {
            try {
                ParsedLine parsed = tokenizeLine(line);
                if (parsed.command.empty()) continue;
                if (parsed.command == "EXIT" || parsed.command == "QUIT") break;
                vector<string> lines = dispatch(parsed.command, parsed.params);
                for (const string &output : lines) cout << output << '\n';
            } catch (const ProtocolError &error) {
                cout << "ERR " << error.code() << '\n';
            } catch (const exception &) {
                cout << "ERR INTERNAL" << '\n';
            }
        }
        return 0;
    }

private:
    Registry registry_;
    Journal journal_;
    OperationEngine engine_;
};

int main() {
    ios::sync_with_stdio(false);
    ProfilerApp app;
    return app.run();
}
