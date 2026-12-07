"""Report rendering and clinical summary formatting."""

from domain import alerts_for, grade_for, lesion_points, status_of, study_score


def _finding_line(number, lesion):
    return (f"FINDING n={number} type={lesion.kind} size={lesion.size} "
            f"confidence={lesion.confidence} points={lesion_points(lesion)}")


def inspect_lines(study):
    """Render one study with its ordered finding list."""
    score = study_score(study)
    lines = [
        f"OK INSPECT id={study.ident} modality={study.modality} "
        f"region={study.region} quality={study.quality} status={status_of(study)} "
        f"lesions={len(study.lesions)} score={score} grade={grade_for(score)} "
        f"alerts={alerts_for(study)}"
    ]
    for index, lesion in enumerate(study.lesions, 1):
        lines.append(_finding_line(index, lesion))
    return lines


def report_lines(study):
    """Render a detailed structured analysis report."""
    score = study_score(study)
    lines = [
        f"BEGIN_REPORT id={study.ident} modality={study.modality} "
        f"region={study.region} quality={study.quality}"
    ]
    for index, lesion in enumerate(study.lesions, 1):
        lines.append(_finding_line(index, lesion))
    lines.append(
        f"SUMMARY lesions={len(study.lesions)} score={score} "
        f"grade={grade_for(score)} alerts={alerts_for(study)}"
    )
    lines.append(f"END_REPORT id={study.ident} status={status_of(study)}")
    return lines
