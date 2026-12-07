#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const vector<string> ENLIST_KEYS = {"id", "rifle", "skill", "stealth", "range"};
const vector<string> LOADOUT_KEYS = {"id", "rifle", "skill", "stealth", "range"};
const vector<string> FILTER_KEYS = {"status", "min_skill", "sort", "limit"};

vector<string> payload(const vector<string> &tokens, size_t from) {
    vector<string> args;
    for (size_t index = from; index < tokens.size(); ++index) {
        args.push_back(tokens[index]);
    }
    return args;
}

}  // namespace

class CliEngine {
  public:
    CliEngine() : registry_(), engine_(registry_), journal_() {}

    bool dispatch(const vector<string> &tokens, vector<string> &lines);

  private:
    using Handler = Status (CliEngine::*)(const Fields &, vector<string> &);

    Status handleEnlist(const Fields &fields, vector<string> &lines);
    Status handleLoadout(const Fields &fields, vector<string> &lines);
    Status handleEngage(const Fields &fields, vector<string> &lines);
    Status handleStanddown(const Fields &fields, vector<string> &lines);
    Status handleReplay(const Fields &fields, vector<string> &lines);
    Status handleQuery(const Fields &fields, vector<string> &lines);
    Status handleFilter(const Fields &fields, vector<string> &lines);
    Status handleStats(const Fields &fields, vector<string> &lines);

    Registry registry_;
    OperationEngine engine_;
    JournalLog journal_;
};

bool CliEngine::dispatch(const vector<string> &tokens, vector<string> &lines) {
    const string verb = toUpperAscii(tokens[0]);
    if (tokens.size() == 1 && (verb == "EXIT" || verb == "QUIT")) {
        return false;
    }
    static const map<string, Handler> handlers = {
        {"ENLIST", &CliEngine::handleEnlist},
        {"LOADOUT", &CliEngine::handleLoadout},
        {"ENGAGE", &CliEngine::handleEngage},
        {"STANDDOWN", &CliEngine::handleStanddown},
        {"REPLAY", &CliEngine::handleReplay},
        {"QUERY", &CliEngine::handleQuery},
        {"FILTER", &CliEngine::handleFilter},
        {"STATS", &CliEngine::handleStats},
    };
    const auto found = handlers.find(verb);
    if (found == handlers.end()) {
        lines.push_back("ERR " + string(statusCode(Status::UnknownCmd)));
        return true;
    }
    Fields fields;
    if (!decodeFields(payload(tokens, 1), fields)) {
        lines.push_back("ERR " + string(statusCode(Status::BadArg)));
        return true;
    }
    const Status status = (this->*(found->second))(fields, lines);
    if (status != Status::Ok) {
        lines.push_back("ERR " + string(statusCode(status)));
    }
    return true;
}

Status CliEngine::handleEnlist(const Fields &fields, vector<string> &lines) {
    for (const string &key : ENLIST_KEYS) {
        if (!fields.has(key)) {
            return Status::BadArg;
        }
    }
    if (!fields.only(ENLIST_KEYS)) {
        return Status::BadArg;
    }
    const string *id = fields.find("id");
    if (id == nullptr || !isIdentifier(*id)) {
        return Status::BadArg;
    }
    const string *rifle = fields.find("rifle");
    if (rifle == nullptr || !isValidRifle(*rifle)) {
        return Status::UnknownRifle;
    }
    i64 skill = 0;
    i64 stealth = 0;
    i64 rng = 0;
    const string *skillText = fields.find("skill");
    const string *stealthText = fields.find("stealth");
    const string *rangeText = fields.find("range");
    if (skillText == nullptr ||
        !boundedI64(*skillText, MIN_SKILL, MAX_SKILL, skill)) {
        return Status::BadArg;
    }
    if (stealthText == nullptr ||
        !boundedI64(*stealthText, MIN_STEALTH, MAX_STEALTH, stealth)) {
        return Status::BadArg;
    }
    if (rangeText == nullptr ||
        !boundedI64(*rangeText, MIN_RANGE, MAX_RANGE, rng)) {
        return Status::BadArg;
    }
    Operative operative;
    if (!buildOperative(fields, *id, operative)) {
        return Status::BadArg;
    }
    const Status status = engine_.enlist(operative);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record("ENLIST", *id);
    lines.push_back("OK ENLIST " + *id);
    return Status::Ok;
}

Status CliEngine::handleLoadout(const Fields &fields, vector<string> &lines) {
    if (!fields.has("id") || !fields.only(LOADOUT_KEYS)) {
        return Status::BadArg;
    }
    const string *id = fields.find("id");
    if (id == nullptr || !isIdentifier(*id)) {
        return Status::BadArg;
    }
    LoadoutPatch patch;
    const string *rifle = fields.find("rifle");
    if (rifle != nullptr) {
        if (!isValidRifle(*rifle)) {
            return Status::UnknownRifle;
        }
        patch.setRifle = true;
        patch.rifle = *rifle;
    }
    const string *skillText = fields.find("skill");
    if (skillText != nullptr) {
        if (!boundedI64(*skillText, MIN_SKILL, MAX_SKILL, patch.skill)) {
            return Status::BadArg;
        }
        patch.setSkill = true;
    }
    const string *stealthText = fields.find("stealth");
    if (stealthText != nullptr) {
        if (!boundedI64(*stealthText, MIN_STEALTH, MAX_STEALTH,
                        patch.stealth)) {
            return Status::BadArg;
        }
        patch.setStealth = true;
    }
    const string *rangeText = fields.find("range");
    if (rangeText != nullptr) {
        if (!boundedI64(*rangeText, MIN_RANGE, MAX_RANGE, patch.range)) {
            return Status::BadArg;
        }
        patch.setRange = true;
    }
    if (!patch.setRifle && !patch.setSkill && !patch.setStealth &&
        !patch.setRange) {
        return Status::BadArg;
    }
    const Status status = engine_.reload(registry_.find(*id), patch);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record("LOADOUT", *id);
    lines.push_back("OK LOADOUT " + *id);
    return Status::Ok;
}

Status CliEngine::handleEngage(const Fields &fields, vector<string> &lines) {
    if (!fields.has("id") || !fields.has("distance")) {
        return Status::BadArg;
    }
    if (!fields.only({"id", "distance"})) {
        return Status::BadArg;
    }
    const string *id = fields.find("id");
    if (id == nullptr || !isIdentifier(*id)) {
        return Status::BadArg;
    }
    const string *distanceText = fields.find("distance");
    i64 distance = 0;
    if (distanceText == nullptr ||
        !boundedI64(*distanceText, MIN_DISTANCE, MAX_DISTANCE, distance)) {
        return Status::BadArg;
    }
    i64 hit = 0;
    i64 points = 0;
    i64 total = 0;
    const Status status =
        engine_.engage(registry_.find(*id), distance, hit, points, total);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record("ENGAGE", *id);
    lines.push_back(renderEngage(*id, hit, points, total));
    return Status::Ok;
}

Status CliEngine::handleStanddown(const Fields &fields, vector<string> &lines) {
    if (!fields.has("id") || !fields.only({"id"})) {
        return Status::BadArg;
    }
    const string *id = fields.find("id");
    if (id == nullptr || !isIdentifier(*id)) {
        return Status::BadArg;
    }
    i64 shots = 0;
    i64 hits = 0;
    const Status status = engine_.standdown(registry_.find(*id), shots, hits);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record("STANDDOWN", *id);
    lines.push_back("OK STANDDOWN " + *id + " shots=" + formatI64(shots) +
                    " hits=" + formatI64(hits));
    return Status::Ok;
}

Status CliEngine::handleQuery(const Fields &fields, vector<string> &lines) {
    if (!fields.has("id") || !fields.only({"id"})) {
        return Status::BadArg;
    }
    const string *id = fields.find("id");
    if (id == nullptr || !isIdentifier(*id)) {
        return Status::BadArg;
    }
    Operative *operative = registry_.find(*id);
    if (operative == nullptr) {
        return Status::NotFound;
    }
    journal_.record("QUERY", *id);
    lines.push_back(renderQuery(*operative));
    return Status::Ok;
}

Status CliEngine::handleReplay(const Fields &fields, vector<string> &lines) {
    if (!fields.has("steps") || !fields.only({"steps"})) {
        return Status::BadArg;
    }
    const string *stepsText = fields.find("steps");
    i64 steps = 0;
    if (stepsText == nullptr ||
        !boundedI64(*stepsText, 1, MAX_STEPS, steps)) {
        return Status::BadArg;
    }
    const vector<Entry> entries = journal_.tail(steps);
    if (entries.empty()) {
        return Status::Empty;
    }
    for (const string &line : renderHistory(entries)) {
        lines.push_back(line);
    }
    lines.push_back("OK REPLAY " + formatI64(static_cast<i64>(entries.size())));
    journal_.record("REPLAY", formatI64(steps));
    return Status::Ok;
}

Status CliEngine::handleFilter(const Fields &fields, vector<string> &lines) {
    if (!fields.has("status") || !fields.only(FILTER_KEYS)) {
        return Status::BadArg;
    }
    const string *statusText = fields.find("status");
    if (statusText == nullptr) {
        return Status::BadArg;
    }
    const string status = toUpperAscii(*statusText);
    if (!statusIsValid(status)) {
        return Status::BadArg;
    }
    i64 minSkill = 0;
    const string *minSkillText = fields.find("min_skill");
    if (minSkillText != nullptr &&
        !boundedI64(*minSkillText, 0, MAX_SKILL, minSkill)) {
        return Status::BadArg;
    }
    string sortKey = "id";
    const string *sortText = fields.find("sort");
    if (sortText != nullptr) {
        sortKey = toLowerAscii(*sortText);
        if (sortKey != "skill" && sortKey != "score" && sortKey != "id") {
            return Status::BadArg;
        }
    }
    bool hasLimit = false;
    i64 limit = 0;
    const string *limitText = fields.find("limit");
    if (limitText != nullptr) {
        if (!boundedI64(*limitText, 1, FILTER_LIMIT_MAX, limit)) {
            return Status::BadArg;
        }
        hasLimit = true;
    }
    const vector<Operative *> rows =
        selectRows(registry_, status, minSkill, sortKey, hasLimit, limit);
    for (const Operative *row : rows) {
        lines.push_back(renderRow(*row));
    }
    lines.push_back(renderFilterResult(rows.size()));
    journal_.record("FILTER", status);
    return Status::Ok;
}

Status CliEngine::handleStats(const Fields &fields, vector<string> &lines) {
    if (!fields.values.empty()) {
        return Status::BadArg;
    }
    const Summary summary = computeSummary(registry_);
    journal_.record("STATS", "-");
    lines.push_back(renderStats(summary));
    return Status::Ok;
}

void runStream(std::istream &stream) {
    CliEngine engine;
    string raw;
    while (std::getline(stream, raw)) {
        const vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        const bool keepGoing = engine.dispatch(tokens, lines);
        for (const string &line : lines) {
            std::cout << line << "\n";
        }
        if (!keepGoing) {
            break;
        }
    }
}

}  // namespace engine

int main() {
    engine::runStream(std::cin);
    return 0;
}
