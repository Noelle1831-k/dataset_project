#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool onlyId(const Fields &fields) {
    return fields.size() == 1 && fields.count("id") != 0;
}

bool onlySteps(const Fields &fields) {
    return fields.size() == 1 && fields.count("steps") != 0;
}

}  // namespace

Status engine::opsRegister(Registry &registry, Journal &journal,
                           const Fields &fields, string &line) {
    Receipt receipt;
    Status status = domBuild(fields, receipt);
    if (status != Status::Ok) {
        return status;
    }
    if (registry.has(receipt.id)) {
        return Status::Exists;
    }
    journal.record(registry);
    registry.add(receipt);
    line = "OK REGISTER " + receipt.id;
    return Status::Ok;
}

Status engine::opsUpdate(Registry &registry, Journal &journal,
                         const Fields &fields, string &line) {
    if (fields.count("id") == 0) {
        return Status::BadArg;
    }
    string identifier;
    Status status = lexValidateId(fields.at("id"), identifier);
    if (status != Status::Ok) {
        return status;
    }
    const Receipt *base = registry.find(identifier);
    if (base == nullptr) {
        return Status::NotFound;
    }
    Receipt updated;
    status = domUpdate(*base, fields, updated);
    if (status != Status::Ok) {
        return status;
    }
    journal.record(registry);
    registry.replace(updated);
    line = "OK UPDATE " + identifier;
    return Status::Ok;
}

Status engine::opsRemove(Registry &registry, Journal &journal,
                         const Fields &fields, string &line) {
    if (!onlyId(fields)) {
        return Status::BadArg;
    }
    string identifier;
    Status status = lexValidateId(fields.at("id"), identifier);
    if (status != Status::Ok) {
        return status;
    }
    if (!registry.has(identifier)) {
        return Status::NotFound;
    }
    journal.record(registry);
    registry.remove(identifier);
    line = "OK REMOVE " + identifier;
    return Status::Ok;
}

Status engine::opsInspect(const Registry &registry, const Fields &fields,
                          Receipt &out) {
    if (!onlyId(fields)) {
        return Status::BadArg;
    }
    string identifier;
    Status status = lexValidateId(fields.at("id"), identifier);
    if (status != Status::Ok) {
        return status;
    }
    const Receipt *receipt = registry.find(identifier);
    if (receipt == nullptr) {
        return Status::NotFound;
    }
    out = *receipt;
    return Status::Ok;
}

Status engine::opsRollback(Registry &registry, Journal &journal,
                           const Fields &fields, string &line) {
    if (!onlySteps(fields)) {
        return Status::BadArg;
    }
    i64 steps = 0;
    Status status = lexParseInt(fields.at("steps"), 0, 10000, steps);
    if (status != Status::Ok) {
        return status;
    }
    if (!journal.rollback(registry, steps)) {
        return Status::Empty;
    }
    line = "OK ROLLBACK " + to_string(steps);
    return Status::Ok;
}
