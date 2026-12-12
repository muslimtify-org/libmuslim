# Hijri Calendar Roadmap

This roadmap covers the development of [`hijri.h`](hijri.h): its astronomical
calculations, local crescent predicates, visibility models, calendar policies,
tests, and validation data.

The roadmap is accuracy-first. A named calendar or authority policy should not
be added merely because its name and headline thresholds are known. It should
be added only when its geographic scope, astronomical conventions, decision
rules, and validation references are sufficiently documented.

## Scope

This roadmap covers [`hijri.h`](hijri.h) only. `prayertimes.h` and
`timezone.h` are tracked here solely as regression-isolation targets under
testing layer 9; neither has a roadmap yet.

One question must be answered before the time-scale documentation work below,
because it decides where that documentation belongs: do the headers
share an astronomy core, or does each carry its own solar code? Both currently
compute solar position independently.

## Current foundation

The library currently provides:

- Dependency-free, single-header C implementation.
- Strict C11 and C++17 compatibility.
- Gregorian, Julian Day, and tabular Hijri calendar arithmetic.
- Solar positions and the full Meeus ch. 47 lunar series.
- Sunset, moonset, and conjunction event calculations with explicit event
  status.
- Candidate-crescent conjunction selection with signed Moon age.
- Explicit evening parameters:
  - geometric Moon-center altitude;
  - apparent Moon upper-limb altitude;
  - geocentric elongation;
  - topocentric elongation;
  - conjunction ordering;
  - Moon age and moonset lag.
- Local MABIMS 1992 and MABIMS 2021 predicates.
- Local Wujudul Hilal predicate.
- Neutrally named five-minute-lag and local 5°/8° research predicates.
- Dedicated six-zone Yallop visibility evaluation.
- Dedicated four-zone Odeh visibility evaluation.
- Explicit Mecca-based Umm al-Qura-style conversion policy.
- Predicate-derived local calendar conversion whose API explicitly requires
  an observer location.
- Synthetic threshold, boundary, unavailable-event, high-latitude, and
  orchestration tests.
- Official-calendar fixtures for all three Indonesian-relevant criteria:
  Umm al-Qura against the tabulated official calendar, MABIMS 2021 against
  the Kemenag calendar, and Wujudul Hilal against the Maklumat PP
  Muhammadiyah record, each with its provenance in `docs/research/`.

The lunar ephemeris is no longer the limiting approximation, but the lunar
position still applies neither nutation nor aberration. A second independent
engine has now confirmed the error bar: the Moon is within 0.0051 deg and the
Sun within 0.0084042 deg of apparent truth in ecliptic longitude. The two
figures have different causes and should not be read together. The Moon's is
dominated by the omitted physics, since the Meeus ch. 47 series itself measures
only 0.0012755 deg. The Sun's is series truncation, because Meeus ch. 25 does
apply nutation and aberration, and at 0.0084042 deg against a documented
~0.01 deg it is now the larger of the two error sources. Results near a
criterion boundary must not be presented as observational-grade or as an
official calendar declaration.

## Before v1.0 — blocks the tag

Items that are expensive or impossible to change after tagging.

### Full Meeus ch. 47 lunar series

**Done (2026-07).** `hijri_moon_position()` implements the complete series
(`de57723`, PR #5): Meeus table 47.A in full (60 rows, longitude and
distance) and table 47.B in full (60 rows, latitude), transcribed one row
per line so the tables stay auditable against the book, with the `E`
eccentricity factor applied to every term in the Sun's mean anomaly and the
additive A1/A2/A3 terms present. No public struct or signature changed and
the library still has no runtime dependency. Validated against Meeus' own
worked example 47.a (`2cfb151`) and a JPL Horizons fixture (`1a90f12`).

**Completion criteria:**

- The longitude, latitude, and distance series are complete, including the
  eccentricity correction applied to terms in the Sun's mean anomaly and the
  additive A1/A2/A3 terms.
- No public struct or function signature changes.
- The library still builds with no runtime dependency.
- Existing synthetic threshold tests continue to pass unchanged.

### Cross-engine numerical comparison

Compare `hijri.h` with at least two independent astronomical implementations
or datasets.

**Depends on:** nothing mechanically. Run it twice: once against the compact
approximation to establish a baseline, then again after the full series lands.
The second run produces the measured error bar that near-boundary reporting
and every fixture tolerance below require.

**Done (2026-08).** Two independent oracles now cover both bodies: JPL
Horizons (retrieved 2026-07-30) and Skyfield 1.54 evaluating JPL DE440 through
`de440s.bsp`, compared in `tests/test_ephemeris_oracle.c` over 24 TT epochs
spanning JD 2415020.5 to 2488069.5. The two oracles agree with each other to
0.0000668 deg in longitude and 0.0 km in distance, which is what verifies the
comparison harness before any library figure is read from it. Against a
mean-of-date DE440 reference, with the deliberately omitted nutation and
aberration taken out of the reference rather than left in the residual, the
Meeus ch. 47 truncation error measures 0.0012755 deg. That is 4.0x smaller
than the 0.0051 deg apparent residual, so the header's claim that the apparent
residual is dominated by omitted nutation rather than by series error is now a
measurement instead of an inference. `hijri_sun_position()` was compared
against an oracle for the first time and measures 0.0084042 deg, inside the
roughly 0.01 deg its documentation claims, with a two-sided signed spread that
indicates truncation noise rather than a structural defect. The Sun is now the
dominant term in the error bar, 6.6x larger than the Moon's truncation error,
which matters because sunset drives every predicate here and elongation is a
Sun-minus-Moon angle. The decomposition, the analytic propagation to altitude
and elongation, and the measured mutation sensitivity of every new fixture are
recorded in
[`docs/research/2026-08-02-cross-engine-error-bar.md`](docs/research/2026-08-02-cross-engine-error-bar.md).

**Completion criteria:**

- Comparisons use identical input conventions.
- Raw astronomical parameters are compared before calendar decisions.
- Systematic offsets are investigated rather than hidden by broad tolerances.

### Status-return conventions

**Done (2026-08).** The three surviving finders return `HijriEventStatus`
with the Julian Day in an out-parameter (`HIJRI_EVENT_NOT_FOUND` on
non-finite input or an empty window); the ambiguous
`hijri_find_conjunction()` was removed while the pre-1.0 window made that
free. Numerical invariance was proven by the byte-unchanged research
baseline and 1e-9-day conjunction pins. The header now reads `v0.1.0`, and so
do `prayertimes.h` and `timezone.h`. The 1.0 number is deliberately not
claimed, and the pre-1.0 window that made the removal above free is still
open, since the remaining API-shaped work listed under Post-v1.0 is reason to
keep it open. Deferred with a recorded disposition: input validation for the
pure-arithmetic tabular converters (garbage-in garbage-out on an invalid
month) was judged out of scope for this gate.

Each header carries its own version and they move independently, following the
stb convention rather than in lockstep, so a header that did not change does
not gain a version. `prayertimes.h` moved to `v0.1.1` for the time formatter
fix in #57 and the field contract in #58, while `hijri.h` and `timezone.h`
stayed at `v0.1.0` because neither changed.

Release tags are separate from header versions and are calendar-dated,
`YYYY.MM.DD`, with a `.N` suffix if a day ever needs a second one. A release
here is a dated snapshot of three independently versioned headers, so a single
semantic version at the repository level would have to describe all three at
once and would mean nothing about any of them. The calendar date makes no such
claim. Semantic versioning still governs each header banner, which is where a
consumer's compatibility question is actually answered.

The first release, `v0.1.0` on 2026-08-18, predates this decision and keeps its
name. It is not renamed or withdrawn, because the published docs and anyone who
has already downloaded it point at that tag. Releases from `2026.08.18` onward
are calendar-dated.

**Completion criteria:**

- Every public function that can fail reports failure through a status value,
  not a sentinel or an unchecked out-parameter.
- The header version string matches the tag that actually exists.
- Examples and tests are updated to check status before using a result.

### Build and compilation enforcement

**Done (2026-07).** `make check` is the single entry point (`b2ac140`,
PR #8, GNU make required per `2fbebb1`). It builds every header, test, and
example with `-std=c11 -Wall -Wextra -Wpedantic` and runs the suites, then
compiles all three headers as C++17 in one translation unit, exceeding the
criterion below, which asked only for `hijri.h`. It also regenerates the
research baseline CSV and byte-compares it against the committed copy, so
numerical drift fails the build rather than being noticed later. The
language-compatibility claim is now verified by that command rather than by
hand-run instructions.

**Completion criteria:**

- One command builds every header, test, and example as strict C11.
- The same command compiles `hijri.h` as C++17. Extending it to the other two
  headers is desirable but out of scope, per Scope above.
- The advertised language compatibility is verified by that command rather
  than by hand-run instructions in `README.md`.

## v1.0 — completes the release

Additive items. Safe to land during the 1.0 cycle.

### Uncertainty and near-boundary results

Add a way to identify results too close to a threshold for the selected
ephemeris accuracy.

This should not silently change a criterion from pass to fail. It should expose
the uncertainty so applications can decide how to handle it.

**Depends on:** the measured error bar from cross-engine comparison. Without a
number, "near a boundary" has no definition.

**Completion criteria:**

- The backend documents an accuracy estimate or uncertainty source.
- Criterion evaluation can report that a result is near a boundary.
- Exact synthetic threshold tests remain deterministic.
- Documentation distinguishes numerical uncertainty from policy uncertainty.

### Time-scale and reference-frame documentation

Document UT, TT, Delta T, apparent/geometric altitude, refraction, parallax,
semidiameter, and geocentric/topocentric conventions next to the affected
public fields and calculations.
Where this documentation belongs depends on the shared-astronomy-core question
raised under Scope.

**Completion criteria:**

- Every public astronomical value has an explicit unit and convention.
- Tests independently reproduce each derived public parameter.
- No criterion relies on an ambiguously named altitude or elongation.

### Sun and Moon reference-frame consistency

**Header corrected 2026-08. Code change measured and NOT recommended.**
`hijri_sun_position()` returns an apparent
longitude, applying both the aberration and the nutation term at
`hijri.h:504-506`, while `hijri_moon_position()` returns the mean equinox of
date with neither, and `hijri.h:1115-1118` computes elongation as the angular
separation between the two. Nutation in longitude would cancel exactly in that
difference if both bodies shared a frame, so the mismatch injects it instead.
The measured consequence is 0.0070530 deg of longitude-difference error, and
the shipped geocentric elongation path itself, the RA/Dec angular separation
the criteria actually execute, measures 0.0065798 deg against DE440, which is
6.4 / 0.0065798 = 972x below the MABIMS 2021 elongation threshold. The
topocentric elongation adds a parallax correction that remains without an
oracle measurement. The inconsistency is real and its effect is immaterial at
that threshold, so the proportionate remedy was a correction to the header
claim at `hijri.h:71`, which stated that no nutation and no aberration are
applied, accurate for the Moon only. That header correction has been made.

Unifying the frames in code is measured and NOT recommended, and the reason is
counterintuitive enough to record so that a future reader does not attempt it
expecting a gain. Making both bodies mean-of-date measures 0.0083813 deg of
elongation error against 0.0070530 deg today, about 19 percent WORSE. The
mismatch partially cancels the solar truncation error, and removing it exposes
the full solar residual, which is 0.0084042 deg. Frame unification is therefore
a correctness-of-description change with a small accuracy cost, not an accuracy
improvement. The quantity that actually limits elongation accuracy is the
Meeus ch. 25 low-precision solar theory. Measurement and reasoning in
[`docs/research/2026-08-02-cross-engine-error-bar.md`](docs/research/2026-08-02-cross-engine-error-bar.md).

**Completion criteria:**

- The header states accurately which body has nutation and aberration applied
  and which does not.
- Any change to the frames entering the elongation computation is deliberate
  and reviewed, with the criterion-outcome delta across the 2020-2025 baseline
  counted and recorded.
- Any future attempt at frame unification first re-measures the 0.0083813 deg
  figure above, since unifying the frames costs accuracy rather than gaining it
  for as long as the ch. 25 solar theory is the limiting term.

### Solar hour angle reference frame

**Done (2026-08).** Issue #29 is resolved. Every solar altitude call in
`hijri.h` paired an apparent solar right ascension, referred to the true
equinox, with mean sidereal time, referred to the mean equinox, so the solar
hour angle carried the equation of the equinoxes as error, up to about 16
arcsec. A second sidereal time, `hijri__gast_deg()`, apparent sidereal time,
now feeds the four solar altitude call sites through `hijri__altitude_gast_deg()`,
while every lunar path keeps `hijri__gmst_deg()` unchanged, because
`hijri_moon_position()` is mean-of-date and was already correctly paired. The
equation of the equinoxes is derived from the same nutation helper
`hijri_sun_position()` itself uses, `hijri__nutation_longitude_deg()`, so the
pairing is exact by construction rather than approximate. Measured against
Skyfield 1.54 on JPL DE421 over the same 24 epochs used throughout this
roadmap, the library's one-term approximation deviates from the full IAU
2000B series by at most 0.0004829 deg, a 9x reduction in the hour angle error
rather than an elimination of it. The regenerated 2020-2025 research baseline
moves `sunset_jd` by at most 1.05338 s and `moonset_jd` by exactly 0.00000 s,
with no `local_decision`, `yallop_model_zone`, or `odeh_model_zone` change
anywhere in it. Solar parallax remains deliberately omitted from sunset, to
match the Pedoman Hisab Muhammadiyah's own `h = -(s.d. + R' + Dip)` sunset
convention, which likewise omits it. This change does not improve agreement
with any official calendar, its own magnitude of 0.004 deg is far smaller
than the 0.85 deg gap on the two unexplained Kemenag Rajab starts documented
in `docs/research/2026-08-01-kemenag-reference.md`, and it should not be read
as bearing on that gap. Full measurement, decomposition, and the deferred
horizon-dip question for the MABIMS 2021 threshold are in
[`docs/research/2026-08-05-solar-hour-angle-frame.md`](docs/research/2026-08-05-solar-hour-angle-frame.md).

**Completion criteria:**

- The solar right ascension and the sidereal time it is combined with are
  referred to the same equinox at every solar altitude call site.
- Lunar paths are unaffected, verified by an exact zero movement in
  `moonset_jd` across the committed research baseline.
- The equation of the equinoxes used is cross-checked against an independent
  ephemeris oracle and the check is proven falsifiable by a recorded
  mutation.
- The header documents both sidereal times and why they coexist.

### Supported-date ranges

Document and test the reliable date range of every numerical backend and
official calendar table.

### Thread safety and deterministic builds

Audit implementation state, platform-specific math behavior, and optional
backends for deterministic and thread-safe use.

## Post-v1.0

Gated on external research, or on a second implementation existing.

### Pluggable ephemeris backend

Allow applications to select between the compact built-in ephemeris and an
external high-precision one.

**Not built until a second backend actually exists.** The
`HijriMoonPosition` struct is already a compile-time seam; the accuracy caveat
at the top of `hijri.h` states that nothing else in the file needs to
change to swap the implementation. A runtime selection layer for a single
backend is speculative abstraction, and this roadmap already applies that
rule to calendar policies.

The public evening-parameter and criterion APIs remain independent of the
selected backend.

**Completion criteria:**

- The compact backend remains the default and introduces no runtime
  dependency.
- At least one independently validated high-precision backend is available.
- Both backends implement the same documented coordinate and time-scale
  conventions.
- Tests quantify differences in conjunction time, altitude, elongation, and
  moonset for a representative global dataset.

### Modern reference dataset

Build a reproducible validation set for modern dates, initially covering
2020–2025 and multiple geographic regions.

Each accepted fixture must record:

- civil date and observer coordinates;
- elevation;
- time scale and Delta T convention;
- ephemeris source and version;
- atmospheric/refraction convention;
- Moon limb convention;
- geocentric or topocentric reference frame;
- expected value and justified tolerance;
- primary or independently reproducible source.

**Completion criteria:**

- No fixture is admitted from a published date or rounded number alone.
- Every tolerance follows from the source precision or a measured backend
  error.
- Validation includes locations in both hemispheres, high latitudes, and
  different elevations.
- Failures are classified by astronomy, convention, visibility model, or
  policy layer.

### General policy boundary

Introduce a general calendar-policy abstraction only when there are at least
two complete policies with genuinely different decision flows.

A policy may need to represent:

- one or multiple observation locations;
- regional or global geographic aggregation;
- time-bounded global searches;
- published calendar tables;
- administrative overrides;
- actual sighting declarations.

**Completion criteria:**

- Local predicates cannot be mistaken for complete authority policies.
- Graded Yallop and Odeh zones cannot become dates without an explicit
  application policy.
- Every named authority policy documents its geographic and decision scope.
- Custom application policies remain possible without modifying `hijri.h`.

**First step taken (2026-10).** `hijri.h` v0.2.0 adds an authority registry: `hijri_authority_get()` and `hijri_authority_from_gregorian()`, with six entries. It is not the general abstraction this item describes. It exists because two decision flows are now both in the file, a local predicate at a reference point and a published table, and a caller should not have to know which one an authority uses. Each entry reports the period its rule is sourced as governing and what it was validated against, and the conversion's status says when a date falls outside that period. An entry is admitted only with a fixture behind it, under the criteria in "Additional named policies" below.

**Region aggregation was measured and deferred (2026-10).** Evaluating MABIMS 2021 at every whole degree of a box covering Indonesia gave the same verdict as Sabang alone on all 74 evenings checked, 33 of 37 Kemenag starts supported and none early, at about 850 times the cost. The four unsupported starts miss by 0.19 to 0.80 degrees at the best point in the box, so they are not a geography problem. One reference point per authority is used instead. Measurement and its limits: [`docs/research/2026-10-10-region-aggregation-measured.md`](docs/research/2026-10-10-region-aggregation-measured.md). The multi-location and regional aggregation bullets above stay open, to be revisited if a longer official record shows a month one reference point cannot reproduce. Time-bounded global search, which KHGT needs, is a separate question this measurement does not touch.

### Official Umm al-Qura data mode

Keep the existing astronomical Mecca conjunction-and-moonset policy distinct
from exact reproduction of published Umm al-Qura civil dates.

Add an official-data mode only when validated KACST conventions, tables, or
another authoritative reproducible dataset are available.

**Completion criteria:**

- The astronomical policy and official-table mode have unambiguous names.
- Historical coverage and table version are documented.
- Differences between calculated and published dates are testable and
  explained.
- The library does not claim historical identity outside the available data.

### Additional named policies

ECFR, FCNA/ISNA, or other authority policies remain research candidates, not planned APIs, until primary technical specifications are available. Turkey's was admitted on Diyanet's own bulletin and published calendar, and Egypt's on Dar al-Ifta's own fatwas and announcements, as recorded below.

**Admission criteria:**

- Primary documentation defines the actual decision rule.
- Geographic aggregation and time limits are known.
- Required astronomical conventions are known.
- Modern reference decisions or numerical examples are reproducible.
- The implementation represents the complete documented policy, not a
  similarly shaped local threshold.

KHGT (Kalender Hijriah Global Tunggal), the Istanbul 2016 global
imkan-rukyat criterion, is the case now most likely to be requested:
Muhammadiyah adopted it from 1447 H and Turkey's unified calendar rests on
it. It differs in kind from every predicate here, since it asks whether the
crescent is visible anywhere on Earth within a bounded window rather than at
one observer point, so it needs the geographic aggregation and time-bounded
global search listed under "General policy boundary" above.

Whether a primary technical specification for it is obtainable was
researched in
`docs/research/2026-09-07-khgt-sources.md`. No primary document was found
that specifies the criterion precisely enough to implement without
inference, so that note left KHGT a research candidate under the criteria
above. Muhammadiyah's published calendar later settled it, as below.

**Diyanet admitted (2026-10).** `hijri.h` v0.5.0 computes Turkey's calendar as `HIJRI_AUTHORITY_DIYANET`, a global rule rather than a single point: the 5 and 8 degree thresholds searched for anywhere on Earth before 00:00 UT, with the Americas exception Diyanet's bulletin states. Checked against Diyanet's published calendar it reproduces 184 of 186 month starts from 2021 to 2035. The bulletin is not a technical specification, so the search window and the reading of the Americas clause are the library's, chosen by that score and recorded in `docs/research/2026-10-25-diyanet-global-rule.md`.

**KHGT admitted (2026-11).** `hijri.h` v0.6.0 has Muhammadiyah's calendar as `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT`. It reads the published table for 1447 to 1492 H and computes the stated rule outside it. The rule alone reproduces 496 of the 552 published months, which is why the table is what the entry returns where it exists. Why the calendar departs from its stated rule is unexplained. See `docs/research/2026-11-03-khgt-calendar.md`.

**Egypt admitted (2026-11).** `hijri.h` v0.8.0 has `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA`, the condition of Dar al-Ifta's fatwa 12825 (2016) at Cairo: moonset after sunset and at least 15 h 40 min from the conjunction to moonset. Against 94 month starts Dar al-Ifta announced from 1436 to 1448 H it supports 60, never early. Dar al-Ifta decides by sighting and has accepted sightings this condition rules out, so the entry is the stated condition, not a model of the decisions. See `docs/research/2026-11-18-egypt-dar-al-ifta.md`.

**Egypt entry rule changed (2026-11).** `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` computes `HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET` at Cairo, fatwa 12825 without its 15 h 40 min age condition, with rule_from 2015-06-18. Against the same 94 announced starts it gives the announced day on 80, starts 13 a day early and 1 a day late, where the fatwa condition gave 60 and was late on 34. On the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it gives day 1 on 30, the same as the Umm al-Qura table. A lag threshold tuned on the starts did not hold on months it was not tuned on, so the entry has none. The fatwa condition stays callable as `HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA`. See `docs/research/2026-11-18-egypt-dar-al-ifta.md`.

**Pakistan and Bangladesh admitted (2026-12).** `hijri.h` v0.9.0 has `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL`, Yallop's zone A or B at Islamabad, and `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`, Yallop's zone A at Dhaka, through the new local predicates `HIJRI_PREDICATE_YALLOP_A_OR_B` and `HIJRI_PREDICATE_YALLOP_A`. Both countries decide by sighting and publish no numeric condition, so the policy that turns a zone into a date is the library's: the month starts the day after an evening in the zone. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts each announced from 1436 to 1447 H, Pakistan's supports 33 with 0 early and Bangladesh's 36 with 1 early. The zones are Yallop's published bounds, not fitted. Chosen on one half of the starts and scored on the other, Bangladesh's zone held at 35 of 36 and Pakistan's choices at 30 of 36. See `docs/research/2026-12-10-pakistan-bangladesh-yallop.md`.

**Morocco admitted (2026-12).** `hijri.h` v0.10.0 has `HIJRI_AUTHORITY_MOROCCO_HABOUS`, Yallop's zone A or B at Agadir, using the existing `HIJRI_PREDICATE_YALLOP_A_OR_B`. Morocco's Ministry of Habous and Islamic Affairs decides by sighting and publishes no numeric condition, so the zone is the library's choice, as for Pakistan. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts announced from 1436 to 1447 H, the entry supports 35 with 1 early. Chosen on one half of the starts and scored on the other, it held at 16 of 18 and 18 of 18. See `docs/research/2026-12-10-round3-countries.md`.

**Ghana admitted (2026-12).** `hijri.h` v0.11.0 has `HIJRI_AUTHORITY_GHANA_CHIEF_IMAM`, MABIMS 2021 at Accra, using the existing `HIJRI_PREDICATE_MABIMS_2021`. Ghana's National Chief Imam decides by sighting and publishes no numeric condition, so the criterion is the library's choice. Against the 18 starts announced from 1436 to 1447 H, the entry gives the announced day on 17 and starts 1 a day early, on 2015-07-18. The record is 18 of the 36 starts, with 2 Dhu al-Hijjah starts, so it is thinner than the 36 starts behind the Pakistan, Bangladesh and Morocco entries. Chosen on one half of the starts and scored on the other, it held at 17 of 18. See `docs/research/2026-12-11-round7-countries.md`.

### Observation integration

Provide optional data structures for applications that combine calculated
visibility with actual crescent observations.

Potential information includes:

- observation time and coordinates;
- observer or organization;
- optical aid;
- weather and horizon conditions;
- positive or negative sighting;
- verification or administrative status.

**Completion criteria:**

- Deterministic astronomy remains separate from observation records.
- The core library does not decide religious validity or witness acceptance.
- Applications can trace a calendar decision to its astronomical and
  observational inputs.

**First step taken (2026-10).** `hijri.h` v0.3.0 adds `hijri_authority_from_gregorian_announced()`, which applies a caller's list of announced month starts over an authority registry entry. It keeps the three criteria above: the header ships no announcements and records no observations, it applies a consistent list without judging it, and the returned status says when an announcement decided the date. The observation records listed above, sighting reports, observers, optical aid and conditions, are not part of it and remain open.

### Backend and policy metadata

Allow applications to record which ephemeris, policy, conventions, and data
version produced a result.

## Testing priorities

Maintain the following test layers:

1. Exact civil-date, Julian Day, and tabular arithmetic. — present
2. Synthetic formula and threshold boundaries. — present
3. Event ordering and unavailable-event behavior. — present
4. Independently reproduced astronomical parameters. — empty
5. Visibility-model zones and prescribed observation times. — present
6. Real-evening numerical validation with fully specified conventions. — empty
7. Calendar-policy decisions with authoritative references. — empty;
   `test_umm_al_qura_policy` checks the dedicated function against the
   equivalent predicate call at Mecca, which is self-consistency only
8. Strict C11 and C++17 compilation. — partial; C11 is hand-run from
   `README.md`, C++17 is never compiled
9. Prayer-time and timezone regression isolation. — tests exist, no runner

Every bug should be assigned to the lowest layer that can reproduce it. A
calendar-date mismatch should not be patched at the policy layer when its
cause is an altitude, conjunction, time-scale, or ephemeris error.

## Research prerequisites

The following sources or datasets would unlock future roadmap items:

- A stable original-publisher copy of Yallop Technical Note 69.
- Reproducible modern Yallop and Odeh reference maps or numerical examples.
- Primary MABIMS equality and rounding conventions.
- KACST event definitions and historical Umm al-Qura reference data.
- Primary technical specifications for Egyptian, Turkish, ECFR, and
  FCNA/ISNA calendar policies.
- High-precision ephemeris data with redistribution terms compatible with the
  project license.

Until those prerequisites are met, unknown conventions should remain
documented gaps rather than guessed defaults.

## Definition of production readiness

`hijri.h` may be described as production-ready for a specific use case only
when:

- the application selects and documents its astronomy backend;
- all required local predicates or policies match the intended use;
- near-boundary uncertainty is handled explicitly;
- the supported date and geographic range are known;
- validation data uses matching conventions;
- official or religious authority is not implied beyond what the implemented
  policy actually represents.

