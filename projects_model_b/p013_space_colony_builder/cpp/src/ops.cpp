#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

namespace engine {

namespace {
Reply okReply(const string &text) {
    return {Status::Ok, "", text};
}

Reply errReply(const string &code) {
    return {Status::BadArg, code, ""};
}
} // namespace

OperationEngine::OperationEngine(Registry &repo, Journal &journal)
    : repo_(repo), journal_(journal) {}

Reply OperationEngine::found(const string &id, const string &planet) {
    if (repo_.find(id) != nullptr) {
        return errReply("DUPLICATE");
    }
    if (planetInfo(planet) == nullptr) {
        return errReply("PLANET");
    }
    Colony colony = createColony(id, planet);
    repo_.add(colony);
    return okReply("FOUND id=" + id + " planet=" + planet + " tick=0 score="
                   + to_string(colonyScore(colony)));
}

Reply OperationEngine::build(const string &id, const string &kind) {
    Colony *colony = repo_.find(id);
    if (colony == nullptr) {
        return errReply("NOT_FOUND");
    }
    const StructureInfo *base = structureInfo(kind);
    if (base == nullptr) {
        return errReply("STRUCTURE");
    }
    i64 current = structureLevel(*colony, kind);
    if (current >= 5) {
        return errReply("MAX_LEVEL");
    }
    i64 credits = base->credits * (current + 1);
    i64 minerals = base->minerals * (current + 1);
    if (colony->credits < credits || colony->minerals < minerals) {
        return errReply("RESOURCES");
    }
    journal_.record(*colony);
    colony->credits -= credits;
    colony->minerals -= minerals;
    Structure *target = nullptr;
    for (Structure &entry : colony->structures) {
        if (entry.type == kind) {
            target = &entry;
        }
    }
    if (target == nullptr) {
        colony->structures.push_back({kind, 1});
    } else {
        target->level += 1;
    }
    if (!invariantsHold(*colony)) {
        return errReply("ARG");
    }
    return okReply("BUILD id=" + id + " structure=" + kind + " level="
                   + to_string(current + 1) + " credits=" + to_string(colony->credits)
                   + " minerals=" + to_string(colony->minerals));
}

Reply OperationEngine::advance(const string &id, i64 ticks) {
    Colony *colony = repo_.find(id);
    if (colony == nullptr) {
        return errReply("NOT_FOUND");
    }
    journal_.record(*colony);
    const PlanetInfo *info = planetInfo(colony->planet);
    for (i64 step = 0; step < ticks; ++step) {
        i64 pop = colony->pop;
        i64 farm = structureLevel(*colony, "farm");
        i64 habitat = structureLevel(*colony, "habitat");
        i64 extractor = structureLevel(*colony, "extractor");
        i64 lab = structureLevel(*colony, "lab");
        i64 solar = structureLevel(*colony, "solar");
        colony->food += farm * 8 - pop / 10;
        colony->oxygen += habitat * 5 - pop / 12;
        colony->minerals += extractor * (8 + info->mineral);
        colony->credits += solar * 12 + pop / 10;
        colony->research += lab * 6 + pop / 25;
        if (colony->food < 0) {
            colony->food = 0;
            colony->pop = max<i64>(0, colony->pop - 2);
        }
        if (colony->oxygen < 0) {
            colony->oxygen = 0;
            colony->pop = max<i64>(0, colony->pop - 2);
        }
        i64 capacity = colonyCapacity(*colony);
        if (colony->food >= 6 && colony->oxygen >= 6 && colony->pop < capacity) {
            colony->pop = min(capacity, colony->pop + 2);
        }
        colony->tick += 1;
    }
    if (!invariantsHold(*colony)) {
        return errReply("ARG");
    }
    return okReply("ADVANCE id=" + id + " ticks=" + to_string(ticks) + " tick="
                   + to_string(colony->tick) + " pop=" + to_string(colony->pop)
                   + " food=" + to_string(colony->food) + " oxygen="
                   + to_string(colony->oxygen) + " score=" + to_string(colonyScore(*colony)));
}

Reply OperationEngine::demolish(const string &id, const string &kind) {
    Colony *colony = repo_.find(id);
    if (colony == nullptr) {
        return errReply("NOT_FOUND");
    }
    i64 level = structureLevel(*colony, kind);
    if (level == 0) {
        return errReply("NOT_FOUND");
    }
    const StructureInfo *base = structureInfo(kind);
    i64 refundCredits = base->credits * level / 2;
    i64 refundMinerals = base->minerals * level / 4;
    journal_.record(*colony);
    colony->credits += refundCredits;
    colony->minerals += refundMinerals;
    for (Structure &entry : colony->structures) {
        if (entry.type == kind) {
            entry.level -= 1;
        }
    }
    vector<Structure> kept;
    for (const Structure &entry : colony->structures) {
        if (entry.level > 0) {
            kept.push_back(entry);
        }
    }
    colony->structures = kept;
    return okReply("DEMOLISH id=" + id + " structure=" + kind + " level="
                   + to_string(level - 1) + " credits=" + to_string(colony->credits)
                   + " minerals=" + to_string(colony->minerals));
}

Reply OperationEngine::undo(const string &id) {
    if (repo_.find(id) == nullptr) {
        return errReply("NOT_FOUND");
    }
    optional<Colony> restored = journal_.undo(repo_, id);
    if (!restored.has_value()) {
        return errReply("EMPTY");
    }
    return okReply("UNDO id=" + id + " tick=" + to_string(restored->tick)
                   + " score=" + to_string(colonyScore(*restored)));
}

} // namespace engine
