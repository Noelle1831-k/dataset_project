#include "common.hpp"

using namespace std;

namespace engine {

const char *status_text(Status status) {
    switch (status) {
        case Status::Ok: return "OK";
        case Status::BadSyntax: return "BAD_SYNTAX";
        case Status::UnknownCommand: return "UNKNOWN_CMD";
        case Status::InvalidId: return "INVALID_ID";
        case Status::BadField: return "BAD_FIELD";
        case Status::DuplicateField: return "DUP_FIELD";
        case Status::MissingField: return "MISSING_FIELD";
        case Status::BadValue: return "BAD_VALUE";
        case Status::Exists: return "EXISTS";
        case Status::NotFound: return "NOT_FOUND";
        case Status::BadArgument: return "BAD_ARG";
        case Status::NoHistory: return "NO_HISTORY";
        case Status::Underflow: return "UNDERFLOW";
        case Status::Full: return "FULL";
    }
    return "INTERNAL";
}

Estimate dom_estimate(const Project &project) {
    Estimate result;
    result.compile = (project.loc * project.complexity + 999) / 1000;
    result.link = project.modules * 3;
    result.coordination = (project.modules * 8 + project.team - 1) / project.team;
    result.total = 5 + result.compile + result.link + result.coordination;
    return result;
}

string dom_status_for(i64 total) {
    if (total <= 60) {
        return "FAST";
    }
    if (total <= 180) {
        return "NORMAL";
    }
    return "SLOW";
}

Status dom_build(const string &ident, const Fields &fields, Project &out) {
    for (const string &key : {"modules", "loc", "complexity", "team"}) {
        if (fields.values.count(key) == 0) {
            return Status::MissingField;
        }
    }
    out.ident = ident;
    out.modules = stoll(fields.values.at("modules"));
    out.loc = stoll(fields.values.at("loc"));
    out.complexity = stoll(fields.values.at("complexity"));
    out.team = stoll(fields.values.at("team"));
    return dom_check(out);
}

Status dom_apply(Project &project, const Fields &fields) {
    for (const auto &entry : fields.values) {
        const i64 value = stoll(entry.second);
        if (entry.first == "modules") {
            project.modules = value;
        } else if (entry.first == "loc") {
            project.loc = value;
        } else if (entry.first == "complexity") {
            project.complexity = value;
        } else if (entry.first == "team") {
            project.team = value;
        } else {
            return Status::BadField;
        }
    }
    return dom_check(project);
}

Status dom_check(const Project &project) {
    if (project.modules < 1 || project.modules > 100000) {
        return Status::BadValue;
    }
    if (project.loc < 0 || project.loc > 10000000) {
        return Status::BadValue;
    }
    if (project.complexity < 1 || project.complexity > 1000) {
        return Status::BadValue;
    }
    if (project.team < 1 || project.team > 100000) {
        return Status::BadValue;
    }
    return Status::Ok;
}

}  // namespace engine
