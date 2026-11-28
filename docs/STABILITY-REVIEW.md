# Application-level stability review

Baseline: 15e41f54c9452e5c36e514f9b330c7b6e3e47703; both Windows workflows passed. Previous suite included 1,000 isolated icon renders, tray update reuse, bounded menu labels, error formatting.

## Changed in this review
- Error dialog: explicit termination, fallback; entry point annotations.
- UI: initialize tray rebuild flag; bound tooltip and balloon text; validate popup owner, menu and cursor position; avoid redundant temporary menu ownership.
- Logging: safe reverse scan, bounded text formatting, move 16 KiB display buffer off stack, retain file logging if display allocation fails, timestamp fallback.
- Window state: initialize WINDOWPLACEMENT length and check result.
- CI: Debug and Release compilation, add isolated log-history test.

## Outstanding validation
- New commits' Windows build and regression jobs; no full application execution in CI.
- Manual GUI/locale review and fault-injection coverage; independent review.
- Remaining compiler warnings must be checked against new logs. Deprecated APIs in bundled third-party tray code require license and compatibility review. Timer warnings in cooling-related code require qualified hardware/firmware validation; do not change timer or control semantics solely to silence a warning.
- Broader malformed configuration audit remains open. Display labels are bounded; no claim about validation of control settings.
- No hardware/driver or fan-control algorithm changes. No release or installer published.

## Follow-up: bounded log history and CSV (2026-11-28)
- Baseline 6a02866: Debug and Release MSVC analysis both passed, isolated regression passed (GDI 9→9, USER 1→1, menu labels, error text, history). Six distinct MSVC warning sites remained per build: three timing sites, two third-party API diagnostics, one tooltip copy.
- Fixed tooltip copy only; other sites remain deferred as above.
- Preserve newest display history when capacity is reached; count partial final lines; reject oversized CSV rows rather than output corrupt partial records. Normal CSV format unchanged. These changes affect reporting only.
- Local isolated GCC check: baseline partial-tail test failed as expected; corrected helper passed 14 checks with undefined-behaviour and bounds sanitizers. Windows integration verification pending at commit time.

## Zero-warning target (2026-11-28)
- Baseline 0989656: Debug and Release passed; five distinct MSVC diagnostics per configuration remained. Three are timing-related and two concern one deprecated API in the bundled tray library.
- The bundled SystemTraySDK.h has a separate copyright notice and permits unmodified redistribution; the repository-level Unlicense does not establish permission to distribute changes to that component. Do not modify it without establishing applicable rights or use of an independently licensed replacement.
- Added a log-based warning audit to both full build configurations. It reports all matched warnings, rejects new file/code categories or increased counts, and explicitly reports that the zero-warning target is unmet while debt remains. It does not suppress compiler warnings or claim the application is warning-free. The isolated test suite has separate diagnostics and is not included in this full-build metric.
- Six local audit unit tests passed; CI integration remains to be verified. No cooling-related changes or third-party source changes were made. Physical compatibility validation and licensing remain open.
