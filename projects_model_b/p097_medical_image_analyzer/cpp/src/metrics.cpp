#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string finding_line(size_t number, const Lesion &lesion) {
    return "FINDING n=" + to_string(number) + " type=" + lesion.kind +
           " size=" + to_string(lesion.size) + " confidence=" +
           to_string(lesion.confidence) + " points=" +
           to_string(dom_lesion_points(lesion));
}
}  // namespace

vector<string> engine::met_inspect(const Study &study) {
    i64 score = dom_score(study);
    vector<string> lines;
    lines.push_back("OK INSPECT id=" + study.ident + " modality=" + study.modality +
                    " region=" + study.region + " quality=" +
                    to_string(study.quality) + " status=" + dom_status(study) +
                    " lesions=" + to_string(study.lesions.size()) + " score=" +
                    to_string(score) + " grade=" + dom_grade(score) + " alerts=" +
                    dom_alerts(study));
    for (size_t index = 0; index < study.lesions.size(); ++index) {
        lines.push_back(finding_line(index + 1, study.lesions[index]));
    }
    return lines;
}

vector<string> engine::met_report(const Study &study) {
    i64 score = dom_score(study);
    vector<string> lines;
    lines.push_back("BEGIN_REPORT id=" + study.ident + " modality=" +
                    study.modality + " region=" + study.region + " quality=" +
                    to_string(study.quality));
    for (size_t index = 0; index < study.lesions.size(); ++index) {
        lines.push_back(finding_line(index + 1, study.lesions[index]));
    }
    lines.push_back("SUMMARY lesions=" + to_string(study.lesions.size()) +
                    " score=" + to_string(score) + " grade=" +
                    dom_grade(score) + " alerts=" + dom_alerts(study));
    lines.push_back("END_REPORT id=" + study.ident + " status=" +
                    dom_status(study));
    return lines;
}
