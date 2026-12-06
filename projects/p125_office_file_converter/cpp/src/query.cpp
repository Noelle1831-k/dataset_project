#include "app.hpp"

namespace app {

std::vector<Job> select_jobs(const Store &store, const std::string &scope) {
    std::vector<std::string> keys = store.ids();
    std::vector<Job> picked;
    for (std::size_t index = 0; index < keys.size(); ++index) {
        const Job *job = store.find(keys[index]);
        if (job == nullptr) {
            continue;
        }
        if (scope == "ALL" || job->dst == scope) {
            picked.push_back(*job);
        }
    }
    return picked;
}

std::string format_row(const Job &job) {
    return "JOB " + job.id + " " + job.src + " " + job.dst + " " + job.status + " " +
           std::to_string(job.priority) + " " + std::to_string(job.bytes);
}

std::vector<std::string> cmd_list(const Store &store,
                                  const std::vector<std::string> &args) {
    expect_args(args, 1);
    std::string scope = to_upper(args[0]);
    bool known = scope == "ALL" || scope == "DOCX" || scope == "PDF" ||
                 scope == "XLSX" || scope == "CSV" || scope == "PPTX" ||
                 scope == "PNG" || scope == "JPG" || scope == "TXT";
    if (!known) {
        throw AppError("FORMAT");
    }
    std::vector<Job> jobs = select_jobs(store, scope);
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(jobs.size()));
    for (std::size_t index = 0; index < jobs.size(); ++index) {
        lines.push_back(format_row(jobs[index]));
    }
    return lines;
}

long long count_where(const Store &store, const std::string &field,
                      const std::string &value) {
    long long total = 0;
    std::vector<std::string> keys = store.ids();
    for (std::size_t index = 0; index < keys.size(); ++index) {
        const Job *job = store.find(keys[index]);
        if (job == nullptr) {
            continue;
        }
        if (field == "status" && job->status == value) {
            total += 1;
        }
    }
    return total;
}

}  // namespace app
