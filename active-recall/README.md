# Active Recall question bank

`question-bank.json` retains the supplied source records, their answer statuses, provenance and duplicate metadata. Its original `summary` describes the supplied snapshot, not the current number of records. Newly authored questions are appended to `questions`; they identify their source QMD in `source.file`. The original supplied file should be retained separately when available.

The `pilot.questions` array is the current reviewed allowlist (its name is retained for compatibility with the original pilot). Each entry supplies the Norwegian feedback and review note. The component only grades allowlisted, single-answer questions with a valid option ID; `needs_review` questions remain excluded. `pilot.held` records examples that were intentionally held back. Other records outside the allowlist have not been approved for automatic grading.

Questions were checked against their mapped local QMD content. The original exam and quiz PDF files were unavailable during the full rollout, so inferred answer keys are not represented as official keys. Questions requiring unavailable diagrams or context, ambiguous keys, exact duplicates and unsuitable mappings were not selected. Full coverage does not imply that every original source record has been independently audited.

Page association uses the QMD path and Quarto's relative site offset. The component is included globally but mounts only on mapped Operating Systems chapter pages with reviewed questions. No QMD files need quiz markup. Option IDs and question IDs stay stable when order is shuffled.
