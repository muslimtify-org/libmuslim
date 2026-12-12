/*
 * MIT License
 *
 * Copyright (c) 2025-2026 muslimtify-org
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

/* hijri.h -- v0.11.0 -- stb-style single-file astronomical Hijri calendar library
 *
 * The version above is this file's own. It is not the libmuslim release
 * tag, which is a calendar date such as 2026.08.18 and covers a snapshot
 * of several independently versioned headers. A difference between the
 * two is expected. Use this number for compatibility, the release tag to
 * pin a download.
 *
 * Do this:
 *      #define HIJRI_IMPLEMENTATION
 * before you include this file in *one* C or C++ file to create the
 * implementation.
 *
 *   // i.e. it should look like this in exactly one source file:
 *   #define HIJRI_IMPLEMENTATION
 *   #include "hijri.h"
 *
 * In every other file that needs the API, just:
 *   #include "hijri.h"
 *
 * Optionally #define HIJRI_STATIC before including to make all functions
 * `static` instead of externally linked (useful if you're dropping this
 * into a single-TU project and want to avoid any symbol export at all).
 *
 * -----------------------------------------------------------------------
 * WHAT THIS IS
 *
 * A from-scratch astronomical Hijri (Islamic lunar) calendar library:
 * Julian Day handling, low/medium-precision Sun & Moon ephemerides,
 * sunset/moonset/conjunction solvers, explicit local evening parameters,
 * documented MABIMS and Wujudul Hilal local predicates, neutral research
 * predicates, dedicated Yallop (1997) and Odeh (2004) visibility models,
 * and an opt-in Mecca-based Umm al-Qura policy. Local predicate results are
 * not, by themselves, complete national or global authority decisions. A
 * non-astronomical fixed-cycle tabular ("Kuwaiti algorithm") calendar is
 * included too, as a fast dependency-free fallback.
 *
 * -----------------------------------------------------------------------
 * SUPPORTED RANGE
 *
 * Issue #27 asked for this as a contract rather than a description of
 * whatever the oracle happened to cover. Four things bound it, and they
 * bind at different places.
 *
 * VALIDATED, 1900-2100. The ephemeris oracle compares this header against
 * 24 JPL Horizons epochs across that span, worst case 0.0051 deg of lunar
 * longitude. Outside it nothing here has been checked against an
 * independent ephemeris, so the error bar below is measured only inside
 * these two dates.
 *
 * TABLE-BOUND, 1882-11-12 to 2174-11-25. hijri_umm_al_qura_from_gregorian
 * answers from the published table only inside that window and falls back
 * to reconstruction outside it. hijri_umm_al_qura_covers is how a caller
 * tells the two apart. This is a hard edge, not a gradual one.
 *
 * DELTA T, adequate 1600-2200 and not the binding constraint. The model is
 * a 1986-2050 polynomial with a long-term parabola outside it. Measured
 * against the standard historical determinations:
 *
 *     year   error      lunar displacement
 *     1600   +14.1 s    7.75 arcsec
 *     1800   -32.5 s    17.84 arcsec     (worst)
 *     2000    -0.7 s     0.39 arcsec
 *     2100   +29.9 s    16.39 arcsec
 *     2200    +1.4 s     0.77 arcsec
 *
 * Worst case 0.005 deg of lunar longitude, below the 0.0051 deg the series
 * itself carries, so improving Delta T alone would change nothing.
 *
 * THE REAL LIMIT IS NOT THE DATE, IT IS THE MARGIN. Every criterion here
 * thresholds a continuous quantity, so an evening whose value sits within
 * the error bar of the threshold has an answer this library cannot stand
 * behind. Counting evenings where |altitude - 3| or |elongation - 6.4| is
 * under 0.0070 deg, the worst topocentric elongation error measured
 * against DE440, at Mecca under MABIMS 2021:
 *
 *     century   evenings   inside the error bar
 *     1600s        33600       4
 *     1700s        33600       7
 *     1800s        33600       5
 *     1900s        33600      10
 *     2000s        33600       6
 *     2100s        33600       5
 *     2300s        33600       4
 *
 * Between 4 and 10 per century, and flat: 1600 and 2300 both show 4. There
 * is no sign of the calculation degrading with distance from J2000 across
 * this span, which is the useful part of the answer. What degrades is
 * confidence in the error bar itself, because it stops being measured
 * outside 1900-2100.
 *
 * So: use this header freely from 1600 to 2200. Expect a handful of
 * evenings per century where the verdict is a coin toss the arithmetic
 * cannot settle, at any epoch including the present. Treat 1882-2174 as
 * the range where Umm al-Qura is a published table rather than a
 * reconstruction. Outside 1600-2200 nothing here fails loudly, and nothing
 * here has been checked either.
 *
 * -----------------------------------------------------------------------
 * SUPPORTED GEOGRAPHIC RANGE
 *
 * The other half of what issue #27 asked for. Everything measured above is
 * at Mecca, so it says nothing about latitude, and the answer here turns
 * out to have a different shape.
 *
 * LATITUDE: NOTHING BREAKS, THINGS STOP EXISTING. Ten years of evenings,
 * 2020-2029, longitude 0, MABIMS 2021, counting what a caller actually
 * gets back:
 *
 *     lat   verdict   no sunset   no moonset
 *       0    96.58%       0.00%        3.42%
 *      20    96.63%       0.00%        3.37%
 *      40    96.69%       0.00%        3.31%
 *      60    96.82%       0.00%        3.18%
 *      63    88.20%       0.00%       11.80%
 *      66    67.12%       4.76%       28.11%
 *      70    34.08%      33.97%       31.95%
 *      75    16.18%      54.91%       28.91%
 *      80     6.71%      71.20%       22.09%
 *      85     1.51%      85.93%       12.57%
 *      89     0.05%      97.24%        2.71%
 *
 * Flat to 60, then the verdict rate collapses. Nothing is wrong in that
 * collapse: above the Arctic and Antarctic circles the Sun genuinely does
 * not set for part of the year, and a criterion thresholding the Moon's
 * altitude at sunset has nothing to threshold. The statuses say so, and
 * since issue #82 they say so correctly rather than picking whichever of
 * NEVER_RISES or NEVER_SETS a single sample suggested.
 *
 * THE 3.4% AT THE EQUATOR IS NOT A LATITUDE EFFECT. It is the Moon's own
 * period. hijri_find_moonset scans 24 hours from sunset and the Moon sets
 * once per 24h 50m, so roughly one evening in thirty holds no moonset
 * anywhere on Earth, Jakarta and Mecca included. That is reported as
 * HIJRI_EVENT_NOT_FOUND.
 *
 * MARGIN DOES NOT VARY WITH LATITUDE. Counting evenings where a MABIMS
 * 2021 term sits within 0.0070 deg of its threshold, the error bar the
 * date section above uses: between 0 and 2 per 3653 evenings at every
 * latitude from 0 to 89, with no trend. So the coin-toss band that bounds
 * the date range is a property of the criterion, not of where you stand.
 * Unlike the date answer, the geographic limit is availability.
 *
 * LONGITUDE: SAFE, AND WHY IT IS ONLY ALMOST SAFE. This header carries no
 * zone database and derives local midnight from longitude as mean solar
 * time, so "the evening of date D" is the solar-day evening, not the
 * civil-day one. At the zones furthest from their solar meridian, every
 * evening of 2025:
 *
 *     zone        solar-civil gap   evenings   landing on another civil day
 *     Kashgar          -2.93 h          365          0
 *     Adak             -2.78 h          365          0
 *     Vigo             -2.58 h          365          0
 *     Urumqi           -2.16 h          365          0
 *     Anchorage        -1.99 h          365          0
 *
 * Sunset sits far enough from midnight that a three hour offset never
 * crosses a date boundary. A caller needing civil-day semantics should
 * resolve the offset itself and use the JD-based entry points.
 *
 * ELEVATION: CARRIED, DELIBERATELY NEARLY INERT. loc->elevation_m does not
 * lower the sunset target and does not correct parallax. Both omissions are
 * deliberate, both have been measured, and both times the correction made
 * agreement with published calendars worse. See HORIZON DIP IS OMITTED FROM
 * THE SET SOLVERS below before changing either.
 *
 * SO: use this header freely to latitude 60, where better than 96 percent
 * of evenings yield a verdict and the rest are the Moon's period rather
 * than anything geographic. Between 60 and the polar circles expect a
 * growing share of evenings with no answer. Above the polar circles expect
 * most evenings to have none, check the status before the value, and decide
 * at the application level what a calendar does when its criterion cannot
 * be evaluated -- issue #51 is the same question for prayer times and is
 * still open.
 *
 * -----------------------------------------------------------------------
 * ACCURACY CAVEAT -- PLEASE READ
 *
 * hijri_moon_position() implements the full Meeus ch. 47 lunar series --
 * Table 47.A (60 terms, longitude and distance) and Table 47.B (60 terms,
 * latitude), with the E eccentricity factor and the A1/A2/A3 additive
 * corrections.
 *
 * Measured against 24 JPL Horizons epochs spanning 1900-2100, worst case:
 *
 *     longitude  0.0051 deg      latitude  0.0006 deg      distance  41.9 km
 *
 * It also reproduces Meeus's own printed worked Example 47.a to every digit
 * the book gives. See tests/test_ephemeris_oracle.c, which carries both checks.
 *
 * WHAT THIS STILL DOES NOT DO, AND WHERE THE TWO BODIES DIFFER.
 *
 * The LUNAR position applies neither nutation nor aberration, so
 * hijri_moon_position() returns geometric coordinates referred to the mean
 * equinox of date. The 0.0051 deg residual above is mostly that omitted
 * nutation rather than series error, and this is now measured rather than
 * inferred: against a mean-of-date DE440 reference the Meeus ch. 47
 * truncation error is 0.0012755 deg, about 4x smaller.
 *
 * The SOLAR position is NOT the same, and an earlier version of this comment
 * wrongly claimed it was. Meeus ch. 25 applies both nutation and aberration
 * (see hijri_sun_position below), so apparent_longitude_deg is referred to the
 * TRUE equinox of date. Measured against DE440 its error is 0.0084042 deg,
 * within the ~0.01 deg the theory documents, but larger than the lunar
 * truncation error -- the Sun is the dominant term in this library's error
 * bar, not the Moon.
 *
 * A consequence worth knowing before "fixing" it: elongation is computed
 * between an apparent Sun and a mean-of-date Moon, which are different
 * frames. The shipped geocentric elongation path (the RA/Dec angular
 * separation the criteria run) measures 0.0065798 deg against DE440, 972x
 * below the 6.4 deg MABIMS 2021 threshold. The topocentric value is now
 * oracle-measured too, against a topocentric Moon and a geocentric Sun paired
 * exactly as this file pairs them: 0.0069925 deg at worst (Jakarta), 21.91 to
 * 25.17 arcsec across the four measured sites. That sits alongside the
 * geocentric 0.0065798 deg, so the parallax correction adds very little error
 * of its own, and both stay about three orders of magnitude below the 6.4 deg
 * threshold. The geocentric-Sun convention the Pedoman deliberately keeps
 * costs 7.33 to 8.66 arcsec of omitted solar parallax on its own, an
 * oracle-internal quantity that involves no library code. Making the frames
 * consistent measures WORSE, 0.0083813 deg in longitude difference, because
 * the mismatch partially cancels the solar truncation error. The real limit
 * is the ch. 25 solar theory, not the frame.
 * See docs/research/2026-08-02-cross-engine-error-bar.md and
 * docs/research/2026-08-07-topocentric-error-bar.md.
 *
 * Judgement is still required near a criterion boundary. This ephemeris is
 * far tighter than the thresholds the visibility criteria in this file use,
 * but a calculated result is not an observation, and no calculation here
 * decides religious validity.
 *
 * See the explicitly documented local predicates below.
 *
 * TWO SIDEREAL TIMES, DELIBERATELY. Solar hour angles use apparent sidereal
 * time (hijri__gast_deg) and lunar ones use mean sidereal time
 * (hijri__gmst_deg). That is not an inconsistency to be tidied up: the Sun's
 * right ascension here is apparent, referred to the true equinox, and the
 * Moon's is mean-of-date, so each is paired with the sidereal time referred to
 * the same equinox it is. Collapsing them to one clock reintroduces an error
 * equal to the equation of the equinoxes, up to about 16 arcsec of hour angle
 * or 1.05 s of sunset. Measured before the fix: see issue #29 and
 * docs/research/2026-08-05-solar-hour-angle-frame.md.
 *
 * Do not read that 1.05 s as the library's sunset accuracy. Sidereal time is a
 * function of UT1, and these entry points take a Julian date callers will in
 * practice populate from UTC. UT1 minus UTC ranges over plus or minus 0.9 s by
 * construction, the same order as the entire correction above, and no table
 * this library carries can remove it. Correcting the frame removes a
 * deterministic bias, it does not buy sub-second sunset precision.
 *
 * THE SUNSET HORIZON IS A PER-CRITERION VALUE, NOT A PAIR OF MACROS. Two
 * constants define it, the refraction at the horizon and the Sun's
 * semidiameter, and both official methods this library reproduces disagree
 * with the textbook astronomical figures on both. They now travel together in
 * a HijriSunsetConvention, which hijri_find_sunset(), hijri_find_moonset() and
 * hijri_compute_evening_parameters() all take by pointer and which
 * hijri_evaluate_evening() selects once from the predicate. Both pedoman use
 * 34' 30" of refraction, the research predicates and the Umm al-Qura fallback
 * use 34' 00.12" because they claim no authority. The semidiameter is no
 * longer fixed: it is stored at unit distance and divided by the Sun's
 * distance at the sampled instant, so the crossing target varies over the year
 * the way the books' tables do. The 959.63 arcsec figure is not stated by
 * either book, and it is confirmed here as consistent with every semidiameter
 * both books publish, to within 0.05 arcsec. See
 * docs/research/2026-08-14-sunset-constants.md for that derivation, the
 * unchanged calendar fixtures, and why a 0.5 arcmin refraction change delivers
 * under 0.25 arcmin to the Moon's limb.
 *
 * SOLAR PARALLAX IS OMITTED FROM SUNSET, ON PURPOSE. hijri_find_sunset() uses
 * a geocentric Sun. The roughly 8.8 arcsec of solar horizontal parallax would
 * move sunset by up to about 1 s. It is left out because the official
 * conventions this library exists to reproduce leave it out: the Pedoman Hisab
 * Muhammadiyah computes sunset as h = -(s.d. + R' + Dip), with no parallax
 * term (docs/research/2026-08-01-wujudul-hilal-convention.md). Adding it would
 * move the library AWAY from the published calendars it is validated against.
 *
 * HORIZON DIP IS OMITTED FROM THE SET SOLVERS, ALSO ON PURPOSE. loc->elevation_m
 * does not lower the sunset target. Do not "fix" this. It has been measured
 * twice and both times the correction was the error. For Wujudul Hilal the dip
 * cancels, because the Pedoman applies it to sunset AND to the altitude, so
 * adding it on one side only lands 17 arcmin out (see
 * docs/research/2026-08-01-wujudul-hilal-convention.md). For MABIMS 2021 it
 * does not cancel, but applying it makes agreement with the official Kemenag
 * calendar WORSE, 33 of 37 official month starts supported dropping to 32,
 * which fails the committed fixture floor at tests/test_hijri.c. Dip delays
 * sunset, so the Moon is lower, so a threshold read from below can only lose
 * months. Measured 2026-08-05, see
 * docs/research/2026-08-05-solar-hour-angle-frame.md.
 *
 * -----------------------------------------------------------------------
 * NUMERICAL UNCERTAINTY AND POLICY
 *
 * hijri_predicate_margins() reports how far each term of a predicate sits
 * from its own threshold, in that term's own units, and nothing else. It
 * combines nothing, converts nothing between units, and labels nothing as
 * near. Whether a given margin is small enough to be unsafe is the
 * application's decision, not the library's.
 *
 * The relevant error bars are the ones already documented above under
 * ACCURACY CAVEAT -- PLEASE READ. They are not restated here, because a
 * figure duplicated in two places in this file has already drifted once
 * before, with one place true and the other false, and that is the mistake
 * this section exists to avoid repeating.
 *
 * Read a margin against the right side of that error, not against a
 * symmetric band around it. Running `make test` and reading the oracle
 * binary's own printed line, `sun_apparent signed lon: mean 0.0020391 deg
 * min -0.0024953 deg max 0.0084042 deg`, the solar longitude residual is
 * biased rather than symmetric: it runs from a negative minimum to a
 * positive maximum roughly three times larger. A margin on the side of a
 * threshold that this residual can push a decision across should be
 * compared against whichever of those two figures applies to that
 * direction, not against a single symmetric tolerance.
 *
 * Whether a term sitting at exactly its threshold passes is a convention
 * the criterion states, not a measurement anything here makes. That is why
 * HijriDecisionTermMargin reports `strict` per term rather than assuming
 * the same answer for every criterion.
 *
 * -----------------------------------------------------------------------
 * THREAD SAFETY
 *
 * Every public function in this file is a pure function of its arguments.
 * None retains state between calls, and none touches a mutable object at
 * file scope, so calls from any number of threads at once are safe, with no
 * locking required by the caller. This rests on a sweep run for this claim,
 * not on an impression from reading: `grep -nE '^[[:space:]]*static'
 * hijri.h prayertimes.h timezone.h | grep -v 'static const'` was run over
 * all three headers this repository ships, and every line it reported names
 * a function definition or declaration, none names a mutable object. See
 * issue #26, where this contract started as an impression rather than a
 * checked claim.
 *
 * -----------------------------------------------------------------------
 * DETERMINISM
 *
 * These are three separate claims, not one.
 *
 * Same platform, same compiler, same flags gives bit-identical results for
 * hijri.h. This is enforced on every run by the byte-exact comparison the
 * `make baseline` target runs against the committed
 * docs/research/hijri-2020-2025-baseline.csv.
 *
 * Across libm implementations on the same architecture, measured between
 * glibc 2.44 and musl 1.2.6 on x86-64, both at -O2, built from the same
 * source with gcc and musl-gcc: the full 132-row
 * docs/research/hijri-2020-2025-baseline.csv is byte-identical between the
 * two, and a wider sweep of raw double bit patterns (336 rows, 4 sites, 12
 * months a year, 2020 to 2026) found no Julian Day instant differed. Angular
 * quantities (moon altitude, elongation) differed on some rows, by 1 to 2
 * units in the last place, worst case 1.203e-13 deg at Jakarta in November
 * 2020, which is 4.0e-14 of the 3 degree MABIMS 2021 altitude threshold. Age
 * and lag are arithmetic on Julian Days, so with no Julian Day differing,
 * neither did they.
 *
 * This does not show the library is reproducible across platforms in
 * general. It shows two implementations agreeing on one architecture. macOS,
 * BSD, Windows, non-x86-64 architectures, and other optimisation levels are
 * not measured and no claim is made about them. The residual risk that
 * matters even within what was measured: a one-unit-in-the-last-place
 * angular difference could in principle land next to a rounding boundary
 * and move a printed digit at a date not among the 336 sampled here.
 *
 * This determinism contract covers hijri.h only. prayertimes.h and
 * timezone.h are explicitly not audited for it.
 *
 * -----------------------------------------------------------------------
 * EXTERNAL VALIDATION
 *
 * Yallop's criterion was checked once against 271 evening first-sighting
 * observations drawn from Technical Note 69 Table 4, which TN69 credits
 * to Schaefer. TN69 Table 4 holds 295 observations in total, and the 24
 * morning observations were excluded because this library exposes only
 * hijri_yallop_evaluate_evening, so this validation covers evening
 * first-sighting only.
 *
 * The maximum absolute q residual against Yallop's own published q was
 * 0.053577, on the 1984-08-28 row at latitude 15.6, longitude +35.6. Zone
 * classification disagreed with Yallop's own zone on 36 of those 271
 * rows, and every one of those 36 rows has Yallop's own q within that
 * row's residual of a zone boundary, so the disagreements are boundary
 * cases, not evidence the coefficients were mistranscribed. One
 * consequence is worth naming directly, since a reader who sees only the
 * count above is likely to trip over it: our zone E carries a naked-eye
 * sighting while Yallop's zone E carries none, because TN69 observation
 * 278, 1990-02-25 at latitude 35.6, longitude -83.5, sits at Yallop's own
 * q of -0.222, which is 0.0100 from the D and E boundary, inside the
 * measured residual, and Yallop's own classification already disagreed
 * with the observer on that row.
 *
 * TN69's own date column is inconsistent between rows, holding the UT
 * date of best time on some evening rows and the local evening date on
 * the rest, with the same site two months apart using opposite
 * conventions. This is a defect in the source table, not in this
 * library. The committed fixture carries a local evening date derived
 * from TN69's own columns 6 and 12 rather than the printed date, and that
 * derivation shifted 5 of the 271 rows. See hijri.h:1493-1513 for this
 * library's own solar-day evening convention.
 *
 * The committed fixture is a frozen regression baseline, not a live
 * comparison. The validation above ran once, its full working is
 * recorded in docs/research/2026-08-16-yallop-tn69-validation.md, and CI
 * only checks the committed fixture for byte-exact regression. It does
 * not re-run the comparison against Yallop's published values on every
 * build.
 *
 * Odeh's coefficients and zone thresholds were checked against the primary
 * source, obtained 2026-08-16 from
 * https://astronomycenter.net/pdf/2006_cri.pdf, the site of the Islamic
 * Crescent Observation Project, the author's own organisation. All four
 * equation (2) coefficients and all three zone thresholds above match the
 * paper verbatim. Springer paywalls its own copy of the paper, which is
 * why earlier attempts failed, but the author's own organisation publishes
 * the same paper openly. The topocentric frame this library uses for ARCV
 * and W is confirmed by a published anchor rather than by inspection
 * alone. See docs/research/2026-08-16-odeh-primary-source.md.
 *
 * Odeh is now validated against the observations in its own Table VI.
 * The table is image-only, with no text layer, and was transcribed from
 * the paper's scanned pages with pdfimages and tesseract OCR. The
 * committed fixture, tests/fixtures/odeh/, holds 578 rows, 522 of them
 * evening. Over the 469 evening rows that pass every transcription
 * gate, library minus Odeh's own printed values: ARCV differs by a
 * mean absolute 0.048 degrees, worst 0.510, none beyond one degree,
 * and crescent width by a mean absolute 0.005 arc minutes, worst
 * 0.018, none beyond one arc minute. Both sit within the precision
 * Table VI itself prints to, 0.1 degrees for ARCV and the nearest arc
 * second for width. See docs/research/2026-09-05-odeh-table-vi-residual.md
 * for the full measurement.
 *
 * The paper's own prose claims 737 observation records, and its
 * source-list breakdown sums to exactly that, but the printed table
 * itself holds only 578 rows. tests/fixtures/odeh/README.md records
 * why those two figures differ, so a reader who encounters the 737
 * figure elsewhere is not surprised by the 578 committed here.
 *
 * The committed Odeh fixture is, like the Yallop fixture above, a
 * frozen regression baseline, not a live comparison. The validation
 * above ran once, its full working is recorded in
 * docs/research/2026-09-05-odeh-table-vi-residual.md, and CI only
 * checks the committed fixture for byte-exact regression. It does not
 * re-run the comparison against Odeh's printed values on every build.
 *
 * The asymmetry described above has flipped, not resolved. Yallop is
 * validated above against 271 observations, but his coefficients
 * were never checked against HMNAO's own statement of them. Odeh now
 * has both: its coefficients are verified verbatim against the
 * paper, and it is validated above against its own Table VI's
 * observations. Yallop is now the model left with the remaining gap.
 *
 * -----------------------------------------------------------------------
 * LICENSE
 *
 * MIT -- see the full license text at the top of this file. Provided as-is,
 * no warranty, use at your own risk -- especially for anything where getting
 * the date wrong matters religiously; see the accuracy caveat above.
 */

#ifndef HIJRI_H
#define HIJRI_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef HIJRIDEF
#ifdef HIJRI_STATIC
#define HIJRIDEF static
#else
#define HIJRIDEF extern
#endif
#endif

/* ---- Common types ------------------------------------------------------ */

/* Observer location. Longitude positive EAST, latitude positive NORTH,
 * elevation in meters above sea level. */
typedef struct {
  double latitude_deg;
  double longitude_deg;
  double elevation_m;
  const char *name; /* optional, for logging/debugging */
} HijriLocation;

/* A calculated Hijri calendar date. */
typedef struct {
  int year;
  int month; /* 1 = Muharram ... 12 = Dhu al-Hijjah */
  int day;   /* 1..30 */
} HijriDate;

/* Convenience constant: Mecca, used by the Umm al-Qura criterion. */
static const HijriLocation HIJRI_LOCATION_MECCA = {21.4225, 39.8262, 240.0,
                                                   "Mecca"};

/* The two quantities that define the sunset horizon. They are separate
 * constants per criterion because they are separate published methods, not
 * because they all differ today.
 *
 * The semidiameter is stored at unit distance, in arcseconds, because both
 * pedoman supply it as per-date input data rather than as a constant. It is
 * divided by the Sun's distance in au at the sampled instant, so the crossing
 * target varies over the year the way the books' tables do. 959.63 arcsec is
 * the IAU value of the solar semidiameter at 1 au.
 *
 * conv is documented non-NULL everywhere it is taken, with no runtime check,
 * matching how loc is already treated throughout this file. */
typedef struct {
  double refraction_at_horizon_deg;
  double solar_semidiameter_arcsec_at_1au;
} HijriSunsetConvention;

/* Pedoman Hisab Muhammadiyah (Majelis Tarjih dan Tajdid, 2009), p. 57:
 * h = -(s.d. + R' + Dip), with R' = 34' 30" = 0.575 deg and s.d. supplied as
 * per-date input data. */
static const HijriSunsetConvention HIJRI_SUNSET_CONVENTION_MUHAMMADIYAH =
    {0.575, 959.63};

/* Ephemeris Hisab Rukyat 2023 (Kementerian Agama RI), step 14 of the worked
 * hilal calculation: h = -(SD + 00 34' 30" + Dip), with SD read from Kemenag's
 * own hourly solar table, which runs 15' 43.90" at aphelion to 16' 15.89" at
 * perihelion. */
static const HijriSunsetConvention HIJRI_SUNSET_CONVENTION_KEMENAG =
    {0.575, 959.63};

/* Standard astronomical horizon, 34' 00.12" of refraction. Claims no
 * authority, and is what the research predicates and the Umm al-Qura fallback
 * take, because they disclaim one. The semidiameter is the same physical
 * quantity either way, so it does not vary with the criterion. */
static const HijriSunsetConvention HIJRI_SUNSET_CONVENTION_ASTRONOMICAL =
    {0.5667, 959.63};

/* ---- Julian Day ---------------------------------------------------------
 * Algorithms: Meeus, "Astronomical Algorithms" 2nd ed., ch. 7. */

HIJRIDEF double hijri_jd_from_gregorian(int year, int month, double day);
HIJRIDEF void hijri_gregorian_from_jd(double jd, int *year, int *month,
                                      double *day_frac);
HIJRIDEF int hijri_jd_weekday(double jd); /* 0 = Sunday ... 6 = Saturday */
HIJRIDEF double
hijri_julian_centuries(double jd); /* Julian centuries since J2000.0 */

/* ---- Delta T (TT - UT) approximation ------------------------------------
 * Coarse but adequate: at most a few arcseconds of ephemeris error, far
 * smaller than the multi-degree thresholds every criterion here uses. */

HIJRIDEF double hijri_delta_t_seconds(double jd);
HIJRIDEF double hijri_jd_tt_from_ut(double jd_ut);

/* ---- Solar position ------------------------------------------------------
 * Meeus low-precision solar theory (ch. 25), accurate to ~0.01 degree. */

typedef struct {
  double apparent_longitude_deg; /* geocentric ecliptic longitude, apparent:
                                   * nutation and the -20.4"/R aberration term
                                   * are both applied, see the ACCURACY CAVEAT
                                   * above for what that costs and buys. */
  /* APPARENT, referred to the TRUE equinox of date, degrees. This is the
   * "SOLAR position is NOT the same" fact from the file header: this Sun is
   * apparent while HijriMoonPosition's RA/Dec below are mean of date. */
  double right_ascension_deg;
  double declination_deg; /* Same apparent, true-equinox-of-date frame as
                            * right_ascension_deg above. */
  double distance_au; /* Geocentric distance, astronomical units. */
  double obliquity_deg; /* true obliquity of the ecliptic, i.e. mean obliquity
                          * plus nutation in obliquity, degrees. */
} HijriSunPosition;

HIJRIDEF HijriSunPosition hijri_sun_position(double jd_tt);

/* ---- Lunar position -------------------------------------------------- */

typedef struct {
  double geocentric_longitude_deg; /* Ecliptic longitude, mean equinox of
                                     * date, no nutation or aberration. */
  double geocentric_latitude_deg; /* Ecliptic latitude, same mean-of-date
                                    * frame as geocentric_longitude_deg. */
  double distance_km; /* Geocentric distance, kilometres. */
  /* MEAN OF DATE, not apparent: derived from a mean-of-date eps0 with no
   * nutation term added, unlike HijriSunPosition's right_ascension_deg
   * above, which is apparent. See the ACCURACY CAVEAT and "WHAT THIS STILL
   * DOES NOT DO" sections in the file header for why. */
  double right_ascension_deg;
  double declination_deg; /* Same mean-of-date frame as right_ascension_deg
                            * above. */
  double horizontal_parallax_deg; /* Geocentric horizontal parallax, degrees,
                                    * from an Earth-radius/distance ratio,
                                    * hijri_moon_topocentric() consumes it. */
} HijriMoonPosition;

/* See the ACCURACY CAVEAT at the top of this file. */
HIJRIDEF HijriMoonPosition hijri_moon_position(double jd_tt);

/* Topocentric RA/Dec, correcting for parallax at a specific location. */
HIJRIDEF void hijri_moon_topocentric(const HijriMoonPosition *geo, double jd_ut,
                                     double latitude_deg, double longitude_deg,
                                     double elevation_m, double *ra_topo_deg,
                                     double *dec_topo_deg);

/* ---- Rise/set/altitude solver -------------------------------------------
 * Generic bisection root-finder on topocentric altitude, used for both
 * sunset and moonset. */

typedef enum {
  HIJRI_EVENT_OK = 0,
  /* The body stayed below the horizon for the whole search window, or above
   * it for the whole window. These are claims about what happened, so the
   * rise/set solvers only return them when the samples support the claim. */
  HIJRI_EVENT_NEVER_RISES,
  HIJRI_EVENT_NEVER_SETS,
  /* No event in the search window, and the two above would both be false.
   * Returned by the conjunction finders on non-finite input or an empty
   * window, and by the rise/set solvers whenever the body was seen on both
   * sides of the horizon without a setting the scan could bracket.
   *
   * That is not only a polar case. hijri_find_moonset scans 24 hours and
   * the Moon sets once per 24h 50m, so roughly one evening in thirty holds
   * no moonset at any latitude. Until issue #82 the solvers had to answer
   * such a window with NEVER_RISES or NEVER_SETS, one of which was always
   * untrue. */
  HIJRI_EVENT_NOT_FOUND
} HijriEventStatus;

HIJRIDEF double hijri_sun_altitude(double jd_ut, const HijriLocation *loc);
HIJRIDEF double hijri_moon_altitude(double jd_ut, const HijriLocation *loc);

HIJRIDEF HijriEventStatus hijri_find_sunset(double jd_local_midnight_ut,
                                            const HijriLocation *loc,
                                            const HijriSunsetConvention *conv,
                                            double *result_jd);
HIJRIDEF HijriEventStatus hijri_find_moonset(double jd_after,
                                             const HijriLocation *loc,
                                             const HijriSunsetConvention *conv,
                                             double *result_jd);

/* ---- Conjunction (new moon) finder --------------------------------------- */

/* All three finders return HIJRI_EVENT_OK with the conjunction's Julian
 * Day in *result_jd, or HIJRI_EVENT_NOT_FOUND (leaving *result_jd
 * untouched) on non-finite input or an empty search window. With finite
 * civil dates the windows always contain a conjunction -- a lunation is
 * 29.5 days -- so NOT_FOUND from calendar code indicates a caller bug,
 * which is exactly why it is reported instead of echoed back as a
 * plausible-looking Julian Day (the pre-1.0 behaviour). */

/* Most recent geocentric conjunction at or before jd_before. This is what
 * you want when asking "what new moon does this evening's month count
 * belong to". */
HIJRIDEF HijriEventStatus
hijri_find_previous_conjunction(double jd_before, double *result_jd);
HIJRIDEF HijriEventStatus
hijri_find_next_conjunction(double jd_after, double *result_jd);
/* Selects the conjunction associated with the candidate crescent: the
 * nearer of previous/next to jd_evening. Meaningful for evenings near the
 * new-moon window. */
HIJRIDEF HijriEventStatus
hijri_find_relevant_conjunction(double jd_evening, double *result_jd);

/* Criterion thresholds, public because they are part of each criterion's
 * published definition. hijri_local_predicate_evaluate and
 * hijri_predicate_margins both read these, so the decision and the reported
 * margin cannot disagree about a number.
 *
 * Mutation record: HIJRI_MABIMS_2021_ALTITUDE_DEG was changed from 3.0 to
 * 4.0 and `make test` was run. The observed failures, verbatim:
 *   FAIL exact/mabims_2021_topocentric_equal actual=0 expected=1
 *   FAIL exact/mabims_2021_altitude_above actual=0 expected=1
 *   FAIL exact/mabims_2021_elongation_above actual=0 expected=1
 *   Hijri tests: 570 checks, 3 failures
 * This records that the existing calendar fixtures are the net that catches
 * a threshold edit. A later invariant test recombines per-term margins with
 * each predicate's boolean structure, but by construction both sides of
 * that invariant read the same constant, so a threshold change moves them
 * together and the invariant cannot catch it. These fixtures are the ones
 * that do. */
#define HIJRI_MABIMS_1992_ALTITUDE_DEG     2.0
#define HIJRI_MABIMS_1992_ELONGATION_DEG   3.0
#define HIJRI_MABIMS_1992_AGE_HOURS        8.0
#define HIJRI_MABIMS_2021_ALTITUDE_DEG     3.0
#define HIJRI_MABIMS_2021_ELONGATION_DEG   6.4
#define HIJRI_WUJUDUL_HILAL_LIMB_DEG       0.0
#define HIJRI_LAG_THRESHOLD_MINUTES        5.0
#define HIJRI_RESEARCH_ALTITUDE_DEG        5.0
#define HIJRI_RESEARCH_ELONGATION_DEG      8.0
/* Dar al-Ifta al-Misriyya, fatwa 12825 (16 June 2016): the Moon sets after
 * the Sun, and that moonset falls 15 hours 40 minutes or more after the
 * conjunction. See docs/research/2026-11-18-egypt-dar-al-ifta.md. */
#define HIJRI_EGYPT_LAG_MINUTES            0.0
#define HIJRI_EGYPT_AGE_AT_MOONSET_HOURS   (15.0 + 40.0 / 60.0)
/* Yallop (1997), Technical Note 69: the q bounds of zone A (easily visible)
 * and zone B (visible in perfect conditions). */
#define HIJRI_YALLOP_ZONE_A_Q              0.216
#define HIJRI_YALLOP_ZONE_B_Q              (-0.014)

typedef enum {
  HIJRI_PREDICATE_MABIMS_1992,
  HIJRI_PREDICATE_MABIMS_2021,
  HIJRI_PREDICATE_WUJUDUL_HILAL,
  HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
  HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8,
  HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
  /* The research thresholds with a geocentric altitude, as KHGT states them.
   * HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8 is the topocentric form. */
  HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8,
  /* Dar al-Ifta's condition for accepting a sighting in Egypt: moonset after
   * sunset, and 15 h 40 min or more from the conjunction to that moonset.
   * The fatwa also requires the crescent to be seen, which no calculation
   * can supply, so this is the astronomical half of the rule only. */
  HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA,
  /* Yallop's zone A, easily visible: yallop_q above HIJRI_YALLOP_ZONE_A_Q. */
  HIJRI_PREDICATE_YALLOP_A,
  /* Yallop's zone A or B, visible in perfect conditions or better: yallop_q
   * above HIJRI_YALLOP_ZONE_B_Q. */
  HIJRI_PREDICATE_YALLOP_A_OR_B
} HijriLocalPredicate;

typedef struct {
  /* UT, not TT. The name is a contract: hijri_jd_tt_from_ut() is applied
   * internally before any ephemeris evaluation. Callers populate this from
   * UTC in practice, and UT1 minus UTC ranges over +/- 0.9 s by
   * construction, which no table in this file can remove. */
  double jd_sunset_ut;
  /* UT. hijri_find_relevant_conjunction() picks whichever of the previous
   * or next conjunction is nearer to jd_sunset_ut. NAN if sunset_status is
   * not HIJRI_EVENT_OK, since the search below never ran. */
  double jd_relevant_conjunction_ut;
  /* UT. From hijri_find_moonset() searching forward from jd_sunset_ut. NAN
   * if moonset_status is not HIJRI_EVENT_OK. */
  double jd_moonset_ut;
  /* Result of the jd_sunset_ut search. Everything below this field is only
   * meaningful when this is HIJRI_EVENT_OK, otherwise the struct is
   * returned early with the remaining fields left at NAN/0. */
  HijriEventStatus sunset_status;
  /* Initialized to sunset_status, then overwritten with the actual
   * hijri_find_moonset() result only when sunset_status is HIJRI_EVENT_OK,
   * since moonset is never searched otherwise. */
  HijriEventStatus moonset_status;
  /* GEOCENTRIC Sun, deliberately: solar parallax is omitted because the
   * conventions this library reproduces omit it, see the file header.
   * Unrefracted. Evaluated at sunset, so it sits at the selected
   * convention's own target by construction. */
  double sun_center_geometric_altitude_deg;
  /* TOPOCENTRIC and UNREFRACTED. "geometric" here means unrefracted, NOT
   * geocentric: hijri_moon_altitude() applies hijri_moon_topocentric().
   * The quantity MABIMS 2021 thresholds at 3 deg. */
  double moon_center_geometric_altitude_deg;
  /* Topocentric centre altitude plus semidiameter plus horizon refraction,
   * both taken from the HijriSunsetConvention the call selected. The
   * quantity HIJRI_PREDICATE_WUJUDUL_HILAL tests against zero. */
  double moon_upper_limb_apparent_altitude_deg;
  /* Apparent Sun against a MEAN-OF-DATE Moon, which are different frames.
   * Measured at 0.0065798 deg against DE440. Making the frames consistent
   * measures WORSE, see the file header. */
  double geocentric_elongation_deg;
  /* Apparent Sun against a TOPOCENTRIC Moon, paired the way
   * HIJRI_PREDICATE_MABIMS_2021 (Odeh-derived) needs. Measured at 0.0069925
   * deg worst case against DE440, see the file header. */
  double topocentric_elongation_deg;
  /* (jd_sunset_ut - jd_relevant_conjunction_ut) * 24, hours, signed: negative
   * when the relevant conjunction is still ahead of sunset. NAN whenever
   * jd_relevant_conjunction_ut is NAN. */
  double moon_age_hours;
  /* (jd_moonset_ut - jd_sunset_ut) * 24 * 60, minutes, signed: negative when
   * moonset precedes sunset. NAN whenever jd_moonset_ut is NAN. */
  double lag_time_minutes;
  /* jd_relevant_conjunction_ut < jd_sunset_ut, as 0 or 1. 0 whenever
   * jd_relevant_conjunction_ut is NAN, since the comparison never ran. */
  int conjunction_before_sunset;
  /* jd_moonset_ut > jd_sunset_ut, as 0 or 1. 0 whenever jd_moonset_ut is
   * NAN, since the comparison never ran. */
  int moonset_after_sunset;
  /* GEOCENTRIC and UNREFRACTED: the Moon's centre without the parallax
   * moon_center_geometric_altitude_deg applies. The quantity
   * HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8 thresholds at 5 deg.
   * NAN if sunset_status is not HIJRI_EVENT_OK. */
  double moon_center_geocentric_altitude_deg;
  /* Yallop's q at his best time, sunset plus 4/9 of the lag, from this
   * call's sunset and moonset. Equals hijri_yallop_evaluate_evening's q when
   * the sunset convention is HIJRI_SUNSET_CONVENTION_ASTRONOMICAL. NAN unless
   * sunset_status and moonset_status are both HIJRI_EVENT_OK. */
  double yallop_q;
} HijriEveningParameters;

HIJRIDEF HijriEveningParameters
hijri_compute_evening_parameters(int gy, int gm, int gd,
                                 const HijriLocation *loc,
                                 const HijriSunsetConvention *conv);

HIJRIDEF int
hijri_local_predicate_evaluate(HijriLocalPredicate predicate,
                               const HijriEveningParameters *p);

typedef enum {
  HIJRI_UNIT_DEGREES,
  HIJRI_UNIT_HOURS,
  HIJRI_UNIT_MINUTES,
  HIJRI_UNIT_NONE
} HijriUnit;

typedef enum {
  HIJRI_TERM_MOON_CENTER_ALTITUDE,
  HIJRI_TERM_MOON_UPPER_LIMB_ALTITUDE,
  HIJRI_TERM_GEOCENTRIC_ELONGATION,
  HIJRI_TERM_TOPOCENTRIC_ELONGATION,
  HIJRI_TERM_MOON_AGE,
  HIJRI_TERM_LAG_TIME,
  HIJRI_TERM_MOON_GEOCENTRIC_ALTITUDE,
  /* Hours from the relevant conjunction to moonset: moon_age_hours plus
   * lag_time_minutes / 60. NAN whenever either is NAN. */
  HIJRI_TERM_MOON_AGE_AT_MOONSET,
  HIJRI_TERM_YALLOP_Q
} HijriDecisionTerm;

typedef struct {
  /* Which quantity this row reports. */
  HijriDecisionTerm term;
  /* Unit of value, threshold and margin. Terms of different units must not
   * be compared against each other, which is why no aggregate is offered. */
  HijriUnit unit;
  /* The computed quantity, copied from HijriEveningParameters. NAN when the
   * solver that produces it did not succeed. */
  double value;
  /* What the criterion compares it against, from the constants above. */
  double threshold;
  /* value minus threshold. NAN when value is NAN. */
  double margin;
  /* 1 if the criterion uses >, 0 if it uses >=. At a margin of exactly zero
   * this is what decides the term, and whether exactly zero passes is a
   * policy question no measurement settles. */
  int strict;
  /* Whether this term alone passes, under its own operator. 0 when margin
   * is NAN. */
  int passes;
} HijriDecisionTermMargin;

#define HIJRI_MAX_DECISION_TERMS 3

typedef struct {
  /* Number of populated entries in terms. Never exceeds
   * HIJRI_MAX_DECISION_TERMS. */
  int count;
  /* The criterion's terms, in the order the criterion states them. */
  HijriDecisionTermMargin terms[HIJRI_MAX_DECISION_TERMS];
} HijriDecisionMargins;

/* Reports how far each term of `predicate` sits from its own threshold, in
 * that term's own units. Reports only. It combines nothing, converts nothing
 * between units, and labels nothing near, so it cannot change a decision.
 * Compare a margin against the error bars documented in this file's header. */
HIJRIDEF HijriDecisionMargins
hijri_predicate_margins(HijriLocalPredicate predicate,
                        const HijriEveningParameters *p);

typedef struct {
  int month_starts_next_day;
  HijriEveningParameters parameters;
} HijriMonthDecision;

HIJRIDEF HijriMonthDecision
hijri_evaluate_evening(int gy, int gm, int gd, const HijriLocation *loc,
                       HijriLocalPredicate predicate);

/* Builds a calendar from one local predicate at one observer location.
 * This is not, by itself, a national or global authority policy. */
HIJRIDEF int hijri_from_gregorian_with_local_predicate(
    int gy, int gm, int gd, const HijriLocation *loc,
    HijriLocalPredicate predicate, HijriDate *out);

/* Table range: 1882-11-12 to 2174-11-25 Gregorian (Hijri 1300-1600). Inside
 * that range the answer comes from the published table. Outside it, the
 * answer comes from the astronomical reconstruction instead, the same
 * calculation hijri_from_gregorian_with_local_predicate does at Mecca with
 * the conjunction-and-moonset predicate. Inside the table range the return
 * value is 1. Outside it, the reconstruction can fail, in which case the
 * return value is 0 and out is not filled in, so a return of 1 does not by
 * itself say which algorithm answered, hijri_umm_al_qura_covers below is how
 * a caller tells the two apart. */
HIJRIDEF int hijri_umm_al_qura_from_gregorian(int gy, int gm, int gd,
                                               HijriDate *out);

/* True if the given Gregorian date falls inside the Umm al-Qura table's
 * coverage. Inside coverage, hijri_umm_al_qura_from_gregorian answers from
 * the table and returns 1. Outside it, the answer comes from the
 * astronomical reconstruction instead, which can fail and return 0, so this
 * function is what tells a caller which algorithm is in play, a return
 * value of 1 alone does not say. */
HIJRIDEF int hijri_umm_al_qura_covers(int gy, int gm, int gd);

/* ---- Authority registry --------------------------------------------------
 * Which rule a named authority's calendar is computed from, at which
 * reference point, for which dates, and what that was checked against.
 *
 * READ THIS BEFORE USING A RESULT. An entry is a calculation profile, not
 * the authority. hijri_authority_from_gregorian computes the entry's rule
 * at ONE reference point and chains it month to month. It is not the
 * authority's decision: Kemenag rules after an itsbat session, Malaysia and
 * Brunei by royal proclamation, Singapore by its Mufti, and each can depart
 * from the calculation. For Kemenag the computed date differs from the
 * official calendar by a day in the months the fixture documents, 4 of the
 * 37 checked.
 *
 * A published-table entry computes nothing at a reference point. It reads
 * the authority's own table. A global-rule entry computes nothing at a
 * reference point either. It searches the whole Earth for a point where the
 * entry's predicate passes, by the rule its converter states.
 *
 * Only authorities with a fixture in tests/test_hijri.c have an entry. An
 * authority missing here is missing because no rule and reference record
 * for it has been admitted, not because it was overlooked. See ROADMAP.md,
 * "Additional named policies".
 *
 * Which entry to use, by country. Measured scores are in
 * docs/HIJRI_AUTHORITIES.md and docs/research, and are not repeated here so
 * they cannot go stale.
 *
 *   Indonesia      HIJRI_AUTHORITY_KEMENAG (government), or
 *                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT (Muhammadiyah)
 *   Malaysia       HIJRI_AUTHORITY_JAKIM
 *   Singapore      HIJRI_AUTHORITY_MUIS
 *   Brunei         HIJRI_AUTHORITY_BRUNEI_KHEU
 *   Saudi Arabia   HIJRI_AUTHORITY_UMM_AL_QURA
 *   Turkey         HIJRI_AUTHORITY_DIYANET
 *   Egypt          HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA
 *   UAE, Qatar,    HIJRI_AUTHORITY_UMM_AL_QURA. They follow the Saudi
 *   Kuwait,        Supreme Court, which now and then starts a month a
 *   Bahrain        day after the table.
 *   Oman, Jordan   no good fit. Measured, and no calendar here fits.
 *   Nigeria, Iraq  HIJRI_AUTHORITY_UMM_AL_QURA. Both follow the Saudi
 *                  Supreme Court. For Iraq, the Sunni Endowment.
 *   Pakistan       HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL
 *   Bangladesh     HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING
 *   Afghanistan    no entry. Measured against every calendar in this
 *                  file, and none fits well enough to recommend.
 *   Morocco,       HIJRI_AUTHORITY_MOROCCO_HABOUS
 *   Thailand
 *   Algeria        HIJRI_AUTHORITY_DIYANET
 *   Uzbekistan     HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES at Nukus
 *   Ghana          HIJRI_AUTHORITY_GHANA_CHIEF_IMAM
 *   Sudan, Senegal no good fit
 *   Yemen          HIJRI_AUTHORITY_UMM_AL_QURA
 *   Somalia        no good fit
 *   Tunisia, Libya, Mauritania, Niger, Tajikistan, Burkina Faso,
 *   Gambia, Comoros, Kenya, Cameroon, Philippines, Sri Lanka
 *                  no good fit
 *   Syria, Mali,   insufficient record
 *   Sierra Leone,
 *   Djibouti, Ethiopia, Tanzania, UK
 *   Chad,          HIJRI_AUTHORITY_UMM_AL_QURA
 *   Lebanon,
 *   Palestine,
 *   Guinea,
 *   Maldives,
 *   Turkmenistan, Uganda, Cote d'Ivoire, Benin, France, USA
 *   Kazakhstan,    HIJRI_AUTHORITY_DIYANET
 *   Kyrgyzstan,
 *   Albania,
 *   Kosovo,
 *   Bosnia and
 *   Herzegovina,
 *   Russia,
 *   Germany
 *   India          HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING
 *
 * For any country, its own announced month starts passed to
 * hijri_authority_from_gregorian_announced take precedence over the
 * entry, and are the only exact answer where a country decides by
 * sighting.
 *
 * One reference point stands in for a territory-wide rule. That was
 * measured, not assumed: across a grid covering Indonesia the verdict
 * matched Sabang alone on every evening checked. See
 * docs/research/2026-10-10-region-aggregation-measured.md. */

typedef enum {
  /* Kementerian Agama RI. MABIMS 2021 at Sabang, Indonesia's west tip. */
  HIJRI_AUTHORITY_KEMENAG = 0,
  /* Malaysia, KIR2021, computed by JAKIM and declared by the Keeper of the
   * Rulers' Seal. MABIMS 2021 at Kuala Lumpur. */
  HIJRI_AUTHORITY_JAKIM,
  /* Majlis Ugama Islam Singapura. MABIMS 2021 at Singapore. */
  HIJRI_AUTHORITY_MUIS,
  /* Brunei, Kementerian Hal Ehwal Ugama. MABIMS 2021 at Kuala Lumpur, which
   * reproduces Brunei's regional calendar where Bandar Seri Begawan does
   * not. See the entry's comment in the implementation. */
  HIJRI_AUTHORITY_BRUNEI_KHEU,
  /* Saudi civil calendar, read from the published table. */
  HIJRI_AUTHORITY_UMM_AL_QURA,
  /* Muhammadiyah while it used hisab hakiki wujudul hilal, through 1446 H.
   * From 1447 H it follows KHGT, HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT. */
  HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL,
  /* Turkey, Diyanet Isleri Baskanligi. The 2016 Istanbul global rule its
   * calendar is computed by, checked against its published calendar. */
  HIJRI_AUTHORITY_DIYANET,
  /* Muhammadiyah's Kalender Hijriah Global Tunggal from 1447 H. Its published
   * table for 1447 to 1492 H, and its stated global rule outside the table. */
  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
  /* Egypt, Dar al-Ifta al-Misriyya, at Cairo. The Moon sets after the Sun
   * with the conjunction before sunset, the part of Dar al-Ifta's 2016 fatwa
   * its announced month starts bear out. Egypt decides by sighting, so read
   * validated_supported before trusting it. */
  HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA,
  /* Pakistan, the Central Ruet-e-Hilal Committee. Yallop's zone A or B at
   * Islamabad. Pakistan decides by sighting, so read validated_supported
   * before trusting it. */
  HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL,
  /* Bangladesh, the National Moon Sighting Committee. Yallop's zone A at
   * Dhaka. Bangladesh decides by sighting, so read validated_supported
   * before trusting it. */
  HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING,
  /* Morocco, the Ministry of Habous and Islamic Affairs. Yallop's zone A or B
   * at Agadir. Morocco decides by sighting, so read validated_supported
   * before trusting it. */
  HIJRI_AUTHORITY_MOROCCO_HABOUS,
  /* Ghana, the Office of the National Chief Imam. MABIMS 2021 at Accra. Ghana
   * decides by sighting, so read validated_supported before trusting it. */
  HIJRI_AUTHORITY_GHANA_CHIEF_IMAM,
  HIJRI_AUTHORITY_COUNT
} HijriAuthority;

typedef enum {
  /* A HijriLocalPredicate evaluated at the entry's reference point. */
  HIJRI_BASIS_LOCAL_PREDICATE,
  /* A published table, which takes no location: Umm al-Qura's, or KHGT's. */
  HIJRI_BASIS_PUBLISHED_TABLE,
  /* A HijriLocalPredicate searched for anywhere on Earth under a global
   * rule, Diyanet's, which takes no location. */
  HIJRI_BASIS_GLOBAL_RULE
} HijriAuthorityBasis;

typedef enum {
  /* Every month of an official published calendar over a span. */
  HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS,
  /* Individually announced month starts, a few month names per year. */
  HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS,
  /* The entry IS a published table. Umm al-Qura's is checked against an
   * independent copy. KHGT's is checked against its fixture, parsed from the
   * same publisher's calendars, which guards against parse errors only. */
  HIJRI_VALIDATION_PUBLISHED_TABLE
} HijriAuthorityValidation;

/* A Gregorian civil date. year == 0 means "no bound on this side". */
typedef struct {
  int year;
  int month;
  int day;
} HijriGregorianDate;

typedef struct {
  /* Display name of the authority. Never NULL. */
  const char *name;
  /* How the calendar is produced. */
  HijriAuthorityBasis basis;
  /* The predicate evaluated, for HIJRI_BASIS_LOCAL_PREDICATE and
   * HIJRI_BASIS_GLOBAL_RULE. For Umm al-Qura it names the predicate the
   * reconstruction outside the table uses, and the conversion does not read
   * it. For KHGT it is what the global rule evaluates outside the table. */
  HijriLocalPredicate predicate;
  /* The single point the predicate is evaluated at. For Umm al-Qura it is
   * Mecca, for Diyanet Ankara and for KHGT Yogyakarta, and the conversion
   * reads none of them. */
  HijriLocation reference;
  /* First and last Gregorian dates this library has a SOURCE for the rule
   * governing, inclusive. They err narrow: a date outside them may still
   * have been governed by the rule, and a bound is never guessed. year == 0
   * leaves that side open. Sources and the gaps are in
   * docs/research/2026-10-10-authority-rule-periods.md. */
  HijriGregorianDate rule_from;
  HijriGregorianDate rule_until;
  /* What kind of record the entry was checked against. */
  HijriAuthorityValidation validation;
  /* validated_supported of validated_total month starts in that record are
   * reproduced. tests/test_hijri.c recomputes both from the fixtures and
   * asserts they equal these fields, so they cannot drift from the tests.
   * A high ratio over a short record is still a short record: read
   * validated_total before trusting the ratio. */
  int validated_supported;
  int validated_total;
} HijriAuthorityEntry;

/* Nonzero means *out was filled, matching the int the other calendar
 * functions return. Compare against HIJRI_AUTHORITY_IN_RULE_PERIOD for the
 * strict reading. */
typedef enum {
  /* No entry for that authority, or the underlying calculation failed.
   * *out is untouched. */
  HIJRI_AUTHORITY_UNRESOLVED = 0,
  /* *out is filled and the date lies inside the entry's rule period. */
  HIJRI_AUTHORITY_IN_RULE_PERIOD = 1,
  /* *out is filled, but this library has no source for the entry's rule
   * governing that date. The rule was computed anyway. For Muhammadiyah
   * after 1446 H this is the criterion it used previously, not the one it
   * uses now. For Umm al-Qura it is the reconstruction, not the table. For
   * KHGT before 1447 H it is the rule before Muhammadiyah adopted it. */
  HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD = 2
} HijriAuthorityStatus;

/* The entry for `authority`, or a null pointer if it is out of range. The
 * pointer is to constant storage and stays valid for the program's life. */
HIJRIDEF const HijriAuthorityEntry *hijri_authority_get(HijriAuthority authority);

/* Converts a Gregorian date under the entry's rule. See READ THIS BEFORE
 * USING A RESULT above. out is documented non-NULL with no runtime check,
 * as loc is throughout this file. */
HIJRIDEF HijriAuthorityStatus
hijri_authority_from_gregorian(HijriAuthority authority, int gy, int gm,
                               int gd, HijriDate *out);

/* ---- Announced month starts ----------------------------------------------
 * An authority's ruling, applied over the registry's calculation.
 *
 * The caller supplies every announced start. This header ships none and
 * never decides whether an announcement is valid: a consistent list is
 * applied as given. Where to get announcements, and whether to trust them,
 * is the application's decision. */

/* One announced month start: the Gregorian date of day 1, and the Hijri
 * year and month that day begins. */
typedef struct {
  HijriGregorianDate start;
  int hijri_year;
  int hijri_month; /* 1 = Muharram ... 12 = Dhu al-Hijjah */
} HijriAnnouncedStart;

/* A positive value means *out was filled. 1 and 2 mean exactly what
 * HIJRI_AUTHORITY_IN_RULE_PERIOD and HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD
 * mean, and are returned only when no announcement affects the date. */
typedef enum {
  /* The list is inconsistent: out of date order, a month outside 1 to 12,
   * an invalid Gregorian date, two entries whose gap does not fit 29 to 30
   * days per Hijri month between them, or an entry in effect whose month
   * the calculation does not place within two days of its date. Only the
   * last entry on or before the requested date is checked against the
   * calculation, so a list can be accepted for an earlier date and rejected
   * for a later one. *out is untouched. */
  HIJRI_ANNOUNCED_INVALID_LIST = -1,
  /* No entry for the authority, or the calculation failed. *out is
   * untouched. */
  HIJRI_ANNOUNCED_UNRESOLVED = 0,
  HIJRI_ANNOUNCED_COMPUTED_IN_RULE_PERIOD = 1,
  HIJRI_ANNOUNCED_COMPUTED_OUTSIDE_RULE_PERIOD = 2,
  /* An announcement decided the date, either directly or by shifting a
   * month before or after it. */
  HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT = 3
} HijriAnnouncedStatus;

/* hijri_authority_from_gregorian, corrected by the caller's announced
 * starts.
 *
 * It finds the last announced start on or before the date and walks
 * forward a month at a time. Each month starts on the caller's announced
 * start for it if there is one. Otherwise it starts on the computed start,
 * held to 29 or 30 days after the month before, so a month moved by an
 * announcement never makes the next one 28 or 31 days long. Once a month
 * start agrees with the computed calendar on both the day and the Hijri
 * month, the walk stops and the registry's own answer is used.
 *
 * The first announced start after the date holds the months before it the
 * same way. Each starts on a day that leaves every month up to that entry
 * 29 or 30 days long, so the day before an announced start is always the
 * last day of the month before it. This applies to dates before every
 * entry too, and can move such a date into the neighbouring month. That
 * entry must name the right Hijri month, as the entry in effect must.
 *
 * With count == 0 the result is exactly hijri_authority_from_gregorian's,
 * and so is any date whose month the next entry's window does not move.
 *
 * starts must be in ascending date order. It may be a null pointer when
 * count is 0, and is otherwise documented non-NULL with no runtime check,
 * as is out. The cost grows with the months between the last announced
 * start and the date, until the walk rejoins the computed calendar. A date
 * before an announced start costs up to three registry conversions more,
 * two for that entry's label check and one for its window. */
HIJRIDEF HijriAnnouncedStatus hijri_authority_from_gregorian_announced(
    HijriAuthority authority, const HijriAnnouncedStart *starts, int count,
    int gy, int gm, int gd, HijriDate *out);

typedef enum {
  HIJRI_YALLOP_A_EASILY_VISIBLE,
  HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS,
  HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID,
  HIJRI_YALLOP_D_NEEDS_OPTICAL_AID,
  HIJRI_YALLOP_E_NOT_VISIBLE_TELESCOPE,
  HIJRI_YALLOP_F_NOT_VISIBLE_BELOW_LIMIT
} HijriYallopZone;

typedef struct {
  double jd_best_time_ut;
  double arcv_deg;
  double crescent_width_arcmin;
  double q;
  HijriYallopZone zone;
} HijriYallopResult;

HIJRIDEF double hijri_yallop_q(double arcv_deg, double crescent_width_arcmin);
HIJRIDEF HijriYallopZone hijri_yallop_classify(double arcv_deg,
                                               double crescent_width_arcmin);
HIJRIDEF HijriYallopResult
hijri_yallop_evaluate_evening(int gy, int gm, int gd,
                              const HijriLocation *loc);

typedef enum {
  HIJRI_ODEH_NOT_VISIBLE = 0,
  HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_ONLY,
  HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE,
  HIJRI_ODEH_VISIBLE_NAKED_EYE
} HijriOdehZone;

typedef struct {
  double jd_best_time_ut;
  double arcv_deg;
  double crescent_width_arcmin;
  double v;
  HijriOdehZone zone;
} HijriOdehResult;

HIJRIDEF double hijri_odeh_v(double arcv_deg, double crescent_width_arcmin);
HIJRIDEF HijriOdehZone hijri_odeh_classify(double arcv_deg,
                                           double crescent_width_arcmin);
HIJRIDEF HijriOdehResult
hijri_odeh_evaluate_evening(int gy, int gm, int gd,
                            const HijriLocation *loc);

/* ---- Tabular / arithmetic calendar (Kuwaiti algorithm) -------------------
 * No astronomy: fixed 30-year cycle, 11 leap years of 355 days. Matches
 * Umm al-Qura to within about +/-1-2 days. Epoch: 1 Muharram 1 AH = JD
 * 1948439.5 (civil/"Friday" epoch convention). */

/* hijri_tabular_to_jd is unchecked arithmetic by design, an out-of-range
 * month or day is not rejected, it produces a plausible wrong Julian Day
 * instead of an error. Call hijri_tabular_date_valid first if the input is
 * not already known good.
 *
 * hijri_tabular_from_jd rejects non-finite and out-of-range input and
 * returns the sentinel HijriDate {0, 0, 0} rather than a garbage date.
 *
 * SUPPORTED AND TESTED RANGE: Hijri years 1 through 9999, round tripped in
 * the test suite along with years -999 through 0. The representable and
 * safe range that hijri_tabular_date_valid checks is wider, bounded by int
 * overflow rather than by what the tests cover. The two are separate
 * claims, one is not a stand-in for the other. */
HIJRIDEF double hijri_tabular_to_jd(HijriDate date);
HIJRIDEF HijriDate hijri_tabular_from_jd(double jd);

/* True if date is representable by hijri_tabular_to_jd/hijri_tabular_from_jd,
 * i.e. year in [-999999, 999999], month in [1, 12], and day a valid day of
 * that month. This is the representable range, not the tested one. */
HIJRIDEF int hijri_tabular_date_valid(HijriDate date);

#ifdef __cplusplus
}
#endif

#endif /* HIJRI_H */

/* =========================================================================
 *  IMPLEMENTATION
 * ========================================================================= */
#ifdef HIJRI_IMPLEMENTATION

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define HIJRI__DEG2RAD(x) ((x) * M_PI / 180.0)
#define HIJRI__RAD2DEG(x) ((x) * 180.0 / M_PI)

#ifndef NAN
#define NAN (0.0 / 0.0)
#endif

/* ---- shared internal helpers -------------------------------------------- */

static double hijri__norm_deg(double d) {
  d = fmod(d, 360.0);
  if (d < 0)
    d += 360.0;
  return d;
}

static double hijri__gmst_deg(double jd_ut) {
  /* Greenwich Mean Sidereal Time, Meeus ch. 12. */
  double T = (jd_ut - 2451545.0) / 36525.0;
  double gmst = 280.46061837 + 360.98564736629 * (jd_ut - 2451545.0) +
                0.000387933 * T * T - T * T * T / 38710000.0;
  return hijri__norm_deg(gmst);
}

static double hijri__nutation_longitude_deg(double T);

/* Equation of the equinoxes: GAST - GMST = delta-psi * cos(epsilon).
 *
 * GMST above is the hour angle of the MEAN equinox. hijri_sun_position()
 * returns an APPARENT right ascension, referred to the TRUE equinox (Meeus
 * ch. 25 applies nutation and aberration to the longitude and corrects the
 * obliquity). An hour angle is only meaningful when the sidereal time and the
 * right ascension are referred to the SAME equinox, so solar hour angles use
 * GAST and lunar ones keep GMST -- hijri_moon_position() is mean-of-date and
 * uses mean obliquity, so GMST is already correct for it.
 *
 * delta-psi comes from the same helper hijri_sun_position() uses, so the
 * equinox the right ascension is referred to and the equinox the sidereal time
 * is corrected to are the same one, whatever that helper's own accuracy. The
 * two calls evaluate it at T from UT here and T from TT there, differing by
 * Delta T, which leaves a residual of about 1e-5 arcsec on a 16 arcsec term.
 * Consistent to that level, not literally exact. See issue #29. */
static double hijri__eqeq_deg(double jd_ut) {
  double T = (jd_ut - 2451545.0) / 36525.0;
  return hijri__nutation_longitude_deg(T) * cos(HIJRI__DEG2RAD(23.4393));
}

static double hijri__gast_deg(double jd_ut) {
  return hijri__norm_deg(hijri__gmst_deg(jd_ut) + hijri__eqeq_deg(jd_ut));
}

static double hijri__hour_angle_deg(double jd_ut, double longitude_deg,
                                    double ra_deg) {
  double lst = hijri__norm_deg(hijri__gmst_deg(jd_ut) + longitude_deg);
  return hijri__norm_deg(lst - ra_deg);
}

/* Altitude from a sidereal time the caller chooses. The two wrappers below
 * differ ONLY in which sidereal time they pass, so the trigonometry lives here
 * once: a correction to the altitude formula cannot be applied to one body and
 * missed on the other. */
static double hijri__altitude_from_sidereal_deg(double sidereal_deg,
                                                double ra_deg, double dec_deg,
                                                const HijriLocation *loc) {
  double H = HIJRI__DEG2RAD(hijri__norm_deg(
      hijri__norm_deg(sidereal_deg + loc->longitude_deg) - ra_deg));
  double phi = HIJRI__DEG2RAD(loc->latitude_deg);
  double dec = HIJRI__DEG2RAD(dec_deg);
  double sin_alt = sin(phi) * sin(dec) + cos(phi) * cos(dec) * cos(H);
  return HIJRI__RAD2DEG(asin(sin_alt));
}

/* For the MOON, whose right ascension is mean-of-date. */
static double hijri__altitude_deg(double ra_deg, double dec_deg, double jd_ut,
                                  const HijriLocation *loc) {
  return hijri__altitude_from_sidereal_deg(hijri__gmst_deg(jd_ut), ra_deg,
                                           dec_deg, loc);
}

/* For the SUN, whose right ascension is apparent. See hijri__eqeq_deg(). */
static double hijri__altitude_gast_deg(double ra_deg, double dec_deg,
                                       double jd_ut,
                                       const HijriLocation *loc) {
  return hijri__altitude_from_sidereal_deg(hijri__gast_deg(jd_ut), ra_deg,
                                           dec_deg, loc);
}

static double hijri__angular_separation_deg(double ra1, double dec1, double ra2,
                                            double dec2) {
  double r1 = HIJRI__DEG2RAD(ra1), d1 = HIJRI__DEG2RAD(dec1);
  double r2 = HIJRI__DEG2RAD(ra2), d2 = HIJRI__DEG2RAD(dec2);
  double cos_sep = sin(d1) * sin(d2) + cos(d1) * cos(d2) * cos(r1 - r2);
  if (cos_sep > 1.0)
    cos_sep = 1.0;
  if (cos_sep < -1.0)
    cos_sep = -1.0;
  return HIJRI__RAD2DEG(acos(cos_sep));
}

/* ---- Julian Day ---------------------------------------------------------- */

HIJRIDEF double hijri_jd_from_gregorian(int year, int month, double day) {
  if (month <= 2) {
    year -= 1;
    month += 12;
  }
  int A = year / 100;
  int B = 2 - A + A / 4;
  return floor(365.25 * (year + 4716)) + floor(30.6001 * (month + 1)) + day +
         B - 1524.5;
}

HIJRIDEF void hijri_gregorian_from_jd(double jd, int *year, int *month,
                                      double *day_frac) {
  double jd_shift = jd + 0.5;
  double Z = floor(jd_shift);
  double F = jd_shift - Z;
  double A;
  if (Z < 2299161.0) {
    A = Z;
  } else {
    double alpha = floor((Z - 1867216.25) / 36524.25);
    A = Z + 1 + alpha - floor(alpha / 4);
  }
  double B = A + 1524;
  double C = floor((B - 122.1) / 365.25);
  double D = floor(365.25 * C);
  double E = floor((B - D) / 30.6001);

  *day_frac = B - D - floor(30.6001 * E) + F;
  *month = (int)((E < 14) ? (E - 1) : (E - 13));
  *year = (int)((*month > 2) ? (C - 4716) : (C - 4715));
}

HIJRIDEF int hijri_jd_weekday(double jd) {
  long day_num = (long)floor(jd + 1.5);
  int wd = (int)(day_num % 7);
  if (wd < 0)
    wd += 7;
  return wd;
}

HIJRIDEF double hijri_julian_centuries(double jd) {
  return (jd - 2451545.0) / 36525.0;
}

/* ---- Delta T ---------------------------------------------------------------
 */

HIJRIDEF double hijri_delta_t_seconds(double jd) {
  int year, month;
  double day;
  hijri_gregorian_from_jd(jd, &year, &month, &day);
  double y = year + (month - 0.5) / 12.0;

  if (y >= 1986.0 && y <= 2050.0) {
    double u = y - 2000.0;
    return 62.92 + 0.32217 * u + 0.005589 * u * u;
  }

  double u = (y - 1820.0) / 100.0;
  return -20.0 + 32.0 * u * u;
}

HIJRIDEF double hijri_jd_tt_from_ut(double jd_ut) {
  return jd_ut + hijri_delta_t_seconds(jd_ut) / 86400.0;
}

/* Nutation in longitude, leading term only (Meeus 22.1 truncated to the
 * 17.20" Omega term). This is deliberately NOT a better nutation model: the
 * same value defines the true equinox that hijri_sun_position()'s apparent
 * right ascension is referred to AND the equation-of-the-equinoxes correction
 * applied to sidereal time in hijri__eqeq_deg(). Sharing one expression ties
 * the two together, so the model's own truncation error
 * stays inside the Meeus ch. 25 budget already documented rather than leaking
 * into the hour angle as a fresh residual. Improving this term without
 * improving hijri_sun_position() in the same way would REINTRODUCE the bug
 * this helper exists to fix. */
static double hijri__nutation_longitude_deg(double T) {
  return -0.00478 * sin(HIJRI__DEG2RAD(125.04 - 1934.136 * T));
}

/* ---- Solar position (Meeus low-precision solar theory) ---------------------
 */

HIJRIDEF HijriSunPosition hijri_sun_position(double jd_tt) {
  double T = hijri_julian_centuries(jd_tt);

  double L0 = hijri__norm_deg(280.46646 + 36000.76983 * T + 0.0003032 * T * T);
  double M = hijri__norm_deg(357.52911 + 35999.05029 * T - 0.0001537 * T * T);
  double Mr = HIJRI__DEG2RAD(M);

  double C = (1.914602 - 0.004817 * T - 0.000014 * T * T) * sin(Mr) +
             (0.019993 - 0.000101 * T) * sin(2 * Mr) + 0.000289 * sin(3 * Mr);

  double true_longitude = L0 + C;

  double omega = 125.04 - 1934.136 * T;
  double apparent_longitude =
      true_longitude - 0.00569 + hijri__nutation_longitude_deg(T);

  double eps0 =
      23.439291 - 0.0130042 * T - 0.00000016 * T * T + 0.000000504 * T * T * T;
  double eps = eps0 + 0.00256 * cos(HIJRI__DEG2RAD(omega));

  double lambda_r = HIJRI__DEG2RAD(apparent_longitude);
  double eps_r = HIJRI__DEG2RAD(eps);

  double ra = atan2(cos(eps_r) * sin(lambda_r), cos(lambda_r));
  double dec = asin(sin(eps_r) * sin(lambda_r));

  double e = 0.016708634 - 0.000042037 * T - 0.0000001267 * T * T;
  double R = (1.000001018 * (1 - e * e)) / (1 + e * cos(Mr));

  HijriSunPosition pos;
  pos.apparent_longitude_deg = hijri__norm_deg(apparent_longitude);
  pos.right_ascension_deg = hijri__norm_deg(HIJRI__RAD2DEG(ra));
  pos.declination_deg = HIJRI__RAD2DEG(dec);
  pos.distance_au = R;
  pos.obliquity_deg = eps;
  return pos;
}

/* ---- Lunar position (full Meeus ch. 47 series -- Tables 47.A and 47.B) ----
 */

/* PROVENANCE OF THE TWO TABLES BELOW
 *
 * These 120 coefficients were not written from memory. They were taken from two
 * independent published transcriptions of Meeus ch. 47 and compared row by row
 * before use:
 *
 *   PyMeeus      -- architest/pymeeus, pymeeus/Moon.py
 *   astronomia   -- commenthol/astronomia, src/moonposition.js
 *
 * Be precise about what was machine-checked, because this comment is the
 * repository's tracked provenance record and overstating it would defeat its
 * purpose. Table 47.A was compared row by row under `diff`: all 60 rows matched
 * exactly between the two sources. Table 47.B was read from both sources and
 * they agreed, but only one copy was retained, so the automated checks applied
 * to it were row count, dominant term, and parity -- not a two-source diff.
 *
 * Both tables satisfy the parity invariant of the lunar theory -- every 47.A row
 * has an even F multiple, every 47.B row an odd one -- which a corrupted table
 * would be unlikely to satisfy by accident.
 *
 * The decisive check is not either of those, though: tests/test_ephemeris_oracle.c
 * asserts Meeus's own printed worked Example 47.a, and this implementation
 * reproduces lambda, beta and Delta to every digit the book prints. That is
 * reproducible from this repository alone and does not rely on trusting either
 * transcription, or this comment.
 */

/* E^|M|, applied to terms involving the Sun's mean anomaly to account for the
 * eccentricity of Earth's orbit. Meeus specifies E for |M| = 1 and E^2 for
 * |M| = 2; no row of either table has |M| > 2. */
static double hijri__moon_e_factor(double E, long m) {
  if (m == 0)
    return 1.0;
  return (m == 1 || m == -1) ? E : E * E;
}

/* Meeus, "Astronomical Algorithms" 2nd ed., Table 47.A -- periodic terms for
 * the Moon's longitude (sigma_l, unit 1e-6 deg) and distance (sigma_r, unit
 * 1e-3 km). Columns: multiples of D, M, M', F, then sigma_l, sigma_r.
 * One row per line, matching the published table 1:1 so it stays auditable.
 * Every row has an even F multiple -- longitude and distance are even in F. */
static const long hijri__moon_lr[60][6] = {
  {0, 0, 1, 0, 6288774, -20905355},
  {2, 0, -1, 0, 1274027, -3699111},
  {2, 0, 0, 0, 658314, -2955968},
  {0, 0, 2, 0, 213618, -569925},
  {0, 1, 0, 0, -185116, 48888},
  {0, 0, 0, 2, -114332, -3149},
  {2, 0, -2, 0, 58793, 246158},
  {2, -1, -1, 0, 57066, -152138},
  {2, 0, 1, 0, 53322, -170733},
  {2, -1, 0, 0, 45758, -204586},
  {0, 1, -1, 0, -40923, -129620},
  {1, 0, 0, 0, -34720, 108743},
  {0, 1, 1, 0, -30383, 104755},
  {2, 0, 0, -2, 15327, 10321},
  {0, 0, 1, 2, -12528, 0},
  {0, 0, 1, -2, 10980, 79661},
  {4, 0, -1, 0, 10675, -34782},
  {0, 0, 3, 0, 10034, -23210},
  {4, 0, -2, 0, 8548, -21636},
  {2, 1, -1, 0, -7888, 24208},
  {2, 1, 0, 0, -6766, 30824},
  {1, 0, -1, 0, -5163, -8379},
  {1, 1, 0, 0, 4987, -16675},
  {2, -1, 1, 0, 4036, -12831},
  {2, 0, 2, 0, 3994, -10445},
  {4, 0, 0, 0, 3861, -11650},
  {2, 0, -3, 0, 3665, 14403},
  {0, 1, -2, 0, -2689, -7003},
  {2, 0, -1, 2, -2602, 0},
  {2, -1, -2, 0, 2390, 10056},
  {1, 0, 1, 0, -2348, 6322},
  {2, -2, 0, 0, 2236, -9884},
  {0, 1, 2, 0, -2120, 5751},
  {0, 2, 0, 0, -2069, 0},
  {2, -2, -1, 0, 2048, -4950},
  {2, 0, 1, -2, -1773, 4130},
  {2, 0, 0, 2, -1595, 0},
  {4, -1, -1, 0, 1215, -3958},
  {0, 0, 2, 2, -1110, 0},
  {3, 0, -1, 0, -892, 3258},
  {2, 1, 1, 0, -810, 2616},
  {4, -1, -2, 0, 759, -1897},
  {0, 2, -1, 0, -713, -2117},
  {2, 2, -1, 0, -700, 2354},
  {2, 1, -2, 0, 691, 0},
  {2, -1, 0, -2, 596, 0},
  {4, 0, 1, 0, 549, -1423},
  {0, 0, 4, 0, 537, -1117},
  {4, -1, 0, 0, 520, -1571},
  {1, 0, -2, 0, -487, -1739},
  {2, 1, 0, -2, -399, 0},
  {0, 0, 2, -2, -381, -4421},
  {1, 1, 1, 0, 351, 0},
  {3, 0, -2, 0, -340, 0},
  {4, 0, -3, 0, 330, 0},
  {2, -1, 2, 0, 327, 0},
  {0, 2, 1, 0, -323, 1165},
  {1, 1, -1, 0, 299, 0},
  {2, 0, 3, 0, 294, 0},
  {2, 0, -1, -2, 0, 8752},
};

/* Table 47.B -- periodic terms for the Moon's latitude (sigma_b, unit 1e-6
 * deg). Columns: multiples of D, M, M', F, then sigma_b. Every row has an odd
 * F multiple -- latitude is odd in F. */
static const long hijri__moon_b[60][5] = {
  {0, 0, 0, 1, 5128122},
  {0, 0, 1, 1, 280602},
  {0, 0, 1, -1, 277693},
  {2, 0, 0, -1, 173237},
  {2, 0, -1, 1, 55413},
  {2, 0, -1, -1, 46271},
  {2, 0, 0, 1, 32573},
  {0, 0, 2, 1, 17198},
  {2, 0, 1, -1, 9266},
  {0, 0, 2, -1, 8822},
  {2, -1, 0, -1, 8216},
  {2, 0, -2, -1, 4324},
  {2, 0, 1, 1, 4200},
  {2, 1, 0, -1, -3359},
  {2, -1, -1, 1, 2463},
  {2, -1, 0, 1, 2211},
  {2, -1, -1, -1, 2065},
  {0, 1, -1, -1, -1870},
  {4, 0, -1, -1, 1828},
  {0, 1, 0, 1, -1794},
  {0, 0, 0, 3, -1749},
  {0, 1, -1, 1, -1565},
  {1, 0, 0, 1, -1491},
  {0, 1, 1, 1, -1475},
  {0, 1, 1, -1, -1410},
  {0, 1, 0, -1, -1344},
  {1, 0, 0, -1, -1335},
  {0, 0, 3, 1, 1107},
  {4, 0, 0, -1, 1021},
  {4, 0, -1, 1, 833},
  {0, 0, 1, -3, 777},
  {4, 0, -2, 1, 671},
  {2, 0, 0, -3, 607},
  {2, 0, 2, -1, 596},
  {2, -1, 1, -1, 491},
  {2, 0, -2, 1, -451},
  {0, 0, 3, -1, 439},
  {2, 0, 2, 1, 422},
  {2, 0, -3, -1, 421},
  {2, 1, -1, 1, -366},
  {2, 1, 0, 1, -351},
  {4, 0, 0, 1, 331},
  {2, -1, 1, 1, 315},
  {2, -2, 0, -1, 302},
  {0, 0, 1, 3, -283},
  {2, 1, 1, -1, -229},
  {1, 1, 0, -1, 223},
  {1, 1, 0, 1, 223},
  {0, 1, -2, -1, -220},
  {2, 1, -1, -1, -220},
  {1, 0, 1, 1, -185},
  {2, -1, -2, -1, 181},
  {0, 1, 2, 1, -177},
  {4, 0, -2, -1, 176},
  {4, -1, -1, -1, 166},
  {1, 0, 1, -1, -164},
  {4, 0, 1, -1, 132},
  {1, 0, -1, -1, -119},
  {4, -1, 0, -1, 115},
  {2, -2, 0, 1, 107},
};

HIJRIDEF HijriMoonPosition hijri_moon_position(double jd_tt) {
  double T = hijri_julian_centuries(jd_tt);
  double T2 = T * T, T3 = T2 * T, T4 = T3 * T;

  double Lp = hijri__norm_deg(218.3164477 + 481267.88123421 * T -
                              0.0015786 * T2 + T3 / 538841.0 - T4 / 65194000.0);
  double D = hijri__norm_deg(297.8501921 + 445267.1114034 * T - 0.0018819 * T2 +
                             T3 / 545868.0 - T4 / 113065000.0);
  double M = hijri__norm_deg(357.5291092 + 35999.0502909 * T - 0.0001536 * T2 +
                             T3 / 24490000.0);
  double Mp = hijri__norm_deg(134.9633964 + 477198.8675055 * T +
                              0.0087414 * T2 + T3 / 69699.0 - T4 / 14712000.0);
  double F = hijri__norm_deg(93.2720950 + 483202.0175233 * T - 0.0036539 * T2 -
                             T3 / 3526000.0 + T4 / 863310000.0);

  double E = 1.0 - 0.002516 * T - 0.0000074 * T2;
  double A1 = hijri__norm_deg(119.75 + 131.849 * T);
  double A2 = hijri__norm_deg(53.09 + 479264.290 * T);
  double A3 = hijri__norm_deg(313.45 + 481266.484 * T);

  double sum_l = 0.0, sum_r = 0.0, sum_b = 0.0;
  int i;

  for (i = 0; i < 60; i++) {
    double arg = HIJRI__DEG2RAD(hijri__moon_lr[i][0] * D +
                                hijri__moon_lr[i][1] * M +
                                hijri__moon_lr[i][2] * Mp +
                                hijri__moon_lr[i][3] * F);
    double e = hijri__moon_e_factor(E, hijri__moon_lr[i][1]);
    sum_l += (double)hijri__moon_lr[i][4] * e * sin(arg);
    sum_r += (double)hijri__moon_lr[i][5] * e * cos(arg);
  }

  for (i = 0; i < 60; i++) {
    double arg = HIJRI__DEG2RAD(hijri__moon_b[i][0] * D +
                                hijri__moon_b[i][1] * M +
                                hijri__moon_b[i][2] * Mp +
                                hijri__moon_b[i][3] * F);
    sum_b += (double)hijri__moon_b[i][4] *
             hijri__moon_e_factor(E, hijri__moon_b[i][1]) * sin(arg);
  }

  sum_l += 3958.0 * sin(HIJRI__DEG2RAD(A1)) +
           1962.0 * sin(HIJRI__DEG2RAD(Lp - F)) +
           318.0 * sin(HIJRI__DEG2RAD(A2));

  sum_b += -2235.0 * sin(HIJRI__DEG2RAD(Lp)) +
           382.0 * sin(HIJRI__DEG2RAD(A3)) +
           175.0 * sin(HIJRI__DEG2RAD(A1 - F)) +
           175.0 * sin(HIJRI__DEG2RAD(A1 + F)) +
           127.0 * sin(HIJRI__DEG2RAD(Lp - Mp)) -
           115.0 * sin(HIJRI__DEG2RAD(Lp + Mp));

  double longitude = hijri__norm_deg(Lp + sum_l / 1000000.0);
  double latitude = sum_b / 1000000.0;
  double distance_km = 385000.56 + sum_r / 1000.0;

  double eps0 = 23.439291 - 0.0130042 * T;
  double eps_r = HIJRI__DEG2RAD(eps0);
  double lon_r = HIJRI__DEG2RAD(longitude);
  double lat_r = HIJRI__DEG2RAD(latitude);

  double sin_dec =
      sin(lat_r) * cos(eps_r) + cos(lat_r) * sin(eps_r) * sin(lon_r);
  double dec = asin(sin_dec);
  double y = sin(lon_r) * cos(eps_r) - tan(lat_r) * sin(eps_r);
  double x = cos(lon_r);
  double ra = atan2(y, x);

  double hp = asin(6378.14 / distance_km);

  HijriMoonPosition pos;
  pos.geocentric_longitude_deg = longitude;
  pos.geocentric_latitude_deg = latitude;
  pos.distance_km = distance_km;
  pos.right_ascension_deg = hijri__norm_deg(HIJRI__RAD2DEG(ra));
  pos.declination_deg = HIJRI__RAD2DEG(dec);
  pos.horizontal_parallax_deg = HIJRI__RAD2DEG(hp);
  return pos;
}

HIJRIDEF void hijri_moon_topocentric(const HijriMoonPosition *geo, double jd_ut,
                                     double latitude_deg, double longitude_deg,
                                     double elevation_m, double *ra_topo_deg,
                                     double *dec_topo_deg) {
  double H = HIJRI__DEG2RAD(
      hijri__hour_angle_deg(jd_ut, longitude_deg, geo->right_ascension_deg));
  double phi = HIJRI__DEG2RAD(latitude_deg);
  double dec = HIJRI__DEG2RAD(geo->declination_deg);
  double pi_r = HIJRI__DEG2RAD(geo->horizontal_parallax_deg);
  (void)elevation_m; /* elevation correction to parallax omitted: sub-arcsecond
                        effect here */

  double delta_ra = atan2(-cos(phi) * sin(pi_r) * sin(H),
                          cos(dec) - cos(phi) * sin(pi_r) * cos(H));
  double ra_topo = HIJRI__DEG2RAD(geo->right_ascension_deg) + delta_ra;

  double dec_topo = atan2((sin(dec) - sin(phi) * sin(pi_r)) * cos(delta_ra),
                          cos(dec) - cos(phi) * sin(pi_r) * cos(H));

  *ra_topo_deg = hijri__norm_deg(HIJRI__RAD2DEG(ra_topo));
  *dec_topo_deg = HIJRI__RAD2DEG(dec_topo);
}

/* ---- Rise/set solver --------------------------------------------------------
 */

HIJRIDEF double hijri_sun_altitude(double jd_ut, const HijriLocation *loc) {
  double jd_tt = hijri_jd_tt_from_ut(jd_ut);
  HijriSunPosition sun = hijri_sun_position(jd_tt);
  return hijri__altitude_gast_deg(sun.right_ascension_deg,
                                  sun.declination_deg, jd_ut, loc);
}

HIJRIDEF double hijri_moon_altitude(double jd_ut, const HijriLocation *loc) {
  double jd_tt = hijri_jd_tt_from_ut(jd_ut);
  HijriMoonPosition geo = hijri_moon_position(jd_tt);
  double ra_topo, dec_topo;
  hijri_moon_topocentric(&geo, jd_ut, loc->latitude_deg, loc->longitude_deg,
                         loc->elevation_m, &ra_topo, &dec_topo);
  return hijri__altitude_deg(ra_topo, dec_topo, jd_ut, loc);
}

/* Apparent altitude of the Sun's UPPER LIMB: geocentric centre altitude plus
 * semidiameter plus horizon refraction. The semidiameter varies with distance,
 * so it cannot be a constant crossing target the way it was before issue #33.
 * Folding it in here and solving for zero is the same shape
 * hijri__moon_upper_limb_altitude() below already uses for the Moon, and it
 * spends the distance_au that hijri_sun_position() computes and this file
 * previously discarded. */
static double hijri__sun_upper_limb_altitude(double jd_ut,
                                             const HijriLocation *loc,
                                             const HijriSunsetConvention *conv) {
  double jd_tt = hijri_jd_tt_from_ut(jd_ut);
  HijriSunPosition sun = hijri_sun_position(jd_tt);
  double sd = (conv->solar_semidiameter_arcsec_at_1au / 3600.0) /
              sun.distance_au;
  return hijri__altitude_gast_deg(sun.right_ascension_deg,
                                  sun.declination_deg, jd_ut, loc) +
         sd + conv->refraction_at_horizon_deg;
}

static int hijri__bisect_crossing(double (*altitude_fn)(
                                       double, const HijriLocation *,
                                       const HijriSunsetConvention *),
                                   const HijriLocation *loc,
                                   const HijriSunsetConvention *conv,
                                   double jd_lo, double jd_hi,
                                   double target_alt_deg, double *result_jd) {
  double a_lo = altitude_fn(jd_lo, loc, conv) - target_alt_deg;
  double a_hi = altitude_fn(jd_hi, loc, conv) - target_alt_deg;
  if (a_lo * a_hi > 0.0)
    return 0;

  for (int i = 0; i < 40; i++) {
    double jd_mid = 0.5 * (jd_lo + jd_hi);
    double a_mid = altitude_fn(jd_mid, loc, conv) - target_alt_deg;
    if ((a_lo < 0 && a_mid < 0) || (a_lo > 0 && a_mid > 0)) {
      jd_lo = jd_mid;
      a_lo = a_mid;
    } else {
      jd_hi = jd_mid;
    }
  }
  *result_jd = 0.5 * (jd_lo + jd_hi);
  return 1;
}

/* One forward sweep of the 24 hour window at a given resolution, reporting
 * the first descending crossing of the horizon and the extremes it saw. */
static HijriEventStatus
hijri__scan_setting(double (*altitude_fn)(double, const HijriLocation *,
                                          const HijriSunsetConvention *),
                    double jd_start, const HijriLocation *loc,
                    const HijriSunsetConvention *conv, int steps,
                    double *result_jd, double *lowest, double *highest) {
  double step = 1.0 / (double)steps;
  double prev_jd = jd_start;
  double prev_alt = altitude_fn(prev_jd, loc, conv);
  int i;

  *lowest = prev_alt;
  *highest = prev_alt;
  for (i = 1; i <= steps; i++) {
    double jd = jd_start + (double)i * step;
    double alt = altitude_fn(jd, loc, conv);
    if (alt < *lowest)
      *lowest = alt;
    if (alt > *highest)
      *highest = alt;
    if (prev_alt > 0 && alt <= 0) {
      if (hijri__bisect_crossing(altitude_fn, loc, conv, prev_jd, jd, 0.0,
                                 result_jd)) {
        return HIJRI_EVENT_OK;
      }
    }
    prev_jd = jd;
    prev_alt = alt;
  }
  return HIJRI_EVENT_NOT_FOUND;
}

/* Find the first setting in the 24 hours from jd_start, and classify
 * honestly when there is none. Issue #82.
 *
 * Two things were wrong before, and they compounded.
 *
 * The classification took one extra sample at jd_start + 0.5 and treated it
 * as the extremum of the window. That holds for the Sun, whose finder is
 * handed local midnight so the sample lands on local noon, and not for the
 * Moon, whose finder is handed sunset and whose own day is 24h 50m, so the
 * sample lands at an arbitrary phase. Measured over latitude -89 to 89 in
 * steps of 2, every day of 2026, it inverted 820 of the 3162 moonset
 * failures: NEVER_RISES for a Moon reaching +4 degrees, NEVER_SETS for one
 * going 15 degrees under.
 *
 * The hourly step also stepped over short excursions. A body above the
 * horizon for only tens of minutes, or below it for only tens of minutes,
 * can sit entirely between two samples. At latitude -81 on 2026-04-13 the
 * Moon is above the horizon for 1424 of 1440 minutes, and the hourly scan
 * saw none of the 16 minute gap, so it reported a setting that does not
 * happen as no setting at all.
 *
 * So: sweep hourly first, which answers almost every call, and only when
 * that finds nothing sweep again at four minutes. The second sweep costs 360
 * evaluations and runs on windows that genuinely hold no setting, polar day
 * and polar night for the Sun, and for the Moon the roughly one evening in
 * thirty where a 24 hour window misses a 24h 50m period. Four minutes
 * resolves every excursion measured on that grid, the shortest being the
 * 10.6 minutes the Sun spends up at latitude 71 on 2026-01-21.
 *
 * What survives is a band where the body grazes the horizon, peaking under
 * 0.1 degrees. Refraction at the horizon varies by more than that with
 * temperature and pressure, so no sampling rate settles those, and the
 * classification says NOT_FOUND rather than guessing. */
static HijriEventStatus
hijri__find_setting(double (*altitude_fn)(double, const HijriLocation *,
                                          const HijriSunsetConvention *),
                    double jd_start, const HijriLocation *loc,
                    const HijriSunsetConvention *conv, double *result_jd) {
  double lowest, highest;

  if (hijri__scan_setting(altitude_fn, jd_start, loc, conv, 24, result_jd,
                          &lowest, &highest) == HIJRI_EVENT_OK) {
    return HIJRI_EVENT_OK;
  }
  if (hijri__scan_setting(altitude_fn, jd_start, loc, conv, 360, result_jd,
                          &lowest, &highest) == HIJRI_EVENT_OK) {
    return HIJRI_EVENT_OK;
  }
  /* Non-finite input leaves both extremes NaN, every comparison false, and
   * the answer NOT_FOUND, which is the honest one. */
  if (lowest > 0.0)
    return HIJRI_EVENT_NEVER_SETS;
  if (highest <= 0.0)
    return HIJRI_EVENT_NEVER_RISES;
  return HIJRI_EVENT_NOT_FOUND;
}

HIJRIDEF HijriEventStatus hijri_find_sunset(double jd_local_midnight_ut,
                                            const HijriLocation *loc,
                                            const HijriSunsetConvention *conv,
                                            double *result_jd) {
  return hijri__find_setting(hijri__sun_upper_limb_altitude,
                             jd_local_midnight_ut, loc, conv, result_jd);
}

/* Apparent altitude of the Moon's UPPER LIMB: topocentric centre altitude
 * plus semidiameter plus horizon refraction. Zero here is the same instant
 * at which moon_upper_limb_apparent_altitude_deg reads zero, and the same
 * convention hijri_find_sunset uses for the Sun -- one horizon definition
 * across the header, so "the Moon has set" and "the Moon's upper limb is
 * below the horizon" cannot disagree. */
static double
hijri__moon_upper_limb_altitude(double jd_ut, const HijriLocation *loc,
                                const HijriSunsetConvention *conv) {
  double jd_tt = hijri_jd_tt_from_ut(jd_ut);
  HijriMoonPosition geo = hijri_moon_position(jd_tt);
  double sd = 0.2725076 * geo.horizontal_parallax_deg;
  double ra_topo, dec_topo;
  /* Same computation hijri_moon_altitude() performs, reusing the position
   * already evaluated for the semidiameter -- one lunar-series evaluation
   * per sample instead of two. */
  hijri_moon_topocentric(&geo, jd_ut, loc->latitude_deg, loc->longitude_deg,
                         loc->elevation_m, &ra_topo, &dec_topo);
  return hijri__altitude_deg(ra_topo, dec_topo, jd_ut, loc) + sd +
         conv->refraction_at_horizon_deg;
}

HIJRIDEF HijriEventStatus hijri_find_moonset(double jd_after,
                                             const HijriLocation *loc,
                                             const HijriSunsetConvention *conv,
                                             double *result_jd) {
  return hijri__find_setting(hijri__moon_upper_limb_altitude, jd_after, loc,
                             conv, result_jd);
}

/* ---- Conjunction finder
 * ------------------------------------------------------ */

static double hijri__moon_sun_wrapped_diff(double jd_ut) {
  double jd_tt = hijri_jd_tt_from_ut(jd_ut);
  double moon_lon = hijri_moon_position(jd_tt).geocentric_longitude_deg;
  double sun_lon = hijri_sun_position(jd_tt).apparent_longitude_deg;
  double diff = moon_lon - sun_lon;
  diff = fmod(diff + 180.0, 360.0);
  if (diff < 0)
    diff += 360.0;
  return diff - 180.0;
}

/* Ascending zero-crossing search shared by the public finders. The old
 * public hijri_find_conjunction() -- whose 40-day window made "nearest"
 * ambiguous and which echoed its input back on failure -- lives on only
 * here, with an honest status instead of the echo. */
static HijriEventStatus hijri__search_conjunction(double jd_guess,
                                                  double *result_jd) {
  double step = 0.5;
  double jd_start, prev_jd, prev_diff;

  if (!isfinite(jd_guess)) {
    return HIJRI_EVENT_NOT_FOUND;
  }
  jd_start = jd_guess - 20.0;
  prev_jd = jd_start;
  prev_diff = hijri__moon_sun_wrapped_diff(prev_jd);

  for (double jd = jd_start + step; jd <= jd_guess + 20.0; jd += step) {
    double diff = hijri__moon_sun_wrapped_diff(jd);
    if (prev_diff < 0 && diff >= 0) {
      double lo = prev_jd, hi = jd;
      double dlo = prev_diff;
      for (int i = 0; i < 40; i++) {
        double mid = 0.5 * (lo + hi);
        double dmid = hijri__moon_sun_wrapped_diff(mid);
        if ((dlo < 0 && dmid < 0) || (dlo >= 0 && dmid >= 0)) {
          lo = mid;
          dlo = dmid;
        } else {
          hi = mid;
        }
      }
      *result_jd = 0.5 * (lo + hi);
      return HIJRI_EVENT_OK;
    }
    prev_jd = jd;
    prev_diff = diff;
  }
  return HIJRI_EVENT_NOT_FOUND;
}

HIJRIDEF HijriEventStatus
hijri_find_previous_conjunction(double jd_before, double *result_jd) {
  double step = 0.5;
  double jd_start, prev_jd, prev_diff, found_jd;
  int found = 0;

  if (!isfinite(jd_before)) {
    return HIJRI_EVENT_NOT_FOUND;
  }
  jd_start = jd_before - 33.0;
  prev_jd = jd_start;
  prev_diff = hijri__moon_sun_wrapped_diff(prev_jd);

  for (double jd = jd_start + step; jd <= jd_before; jd += step) {
    double diff = hijri__moon_sun_wrapped_diff(jd);
    if (prev_diff < 0 && diff >= 0) {
      double lo = prev_jd, hi = jd;
      double dlo = prev_diff;
      for (int i = 0; i < 40; i++) {
        double mid = 0.5 * (lo + hi);
        double dmid = hijri__moon_sun_wrapped_diff(mid);
        if ((dlo < 0 && dmid < 0) || (dlo >= 0 && dmid >= 0)) {
          lo = mid;
          dlo = dmid;
        } else {
          hi = mid;
        }
      }
      found_jd = 0.5 * (lo + hi);
      found = 1;
    }
    prev_jd = jd;
    prev_diff = diff;
  }
  if (!found) {
    return HIJRI_EVENT_NOT_FOUND;
  }
  *result_jd = found_jd;
  return HIJRI_EVENT_OK;
}

HIJRIDEF HijriEventStatus
hijri_find_next_conjunction(double jd_after, double *result_jd) {
  double candidate;
  if (hijri__search_conjunction(jd_after + 15.0, &candidate) !=
      HIJRI_EVENT_OK) {
    return HIJRI_EVENT_NOT_FOUND;
  }
  if (candidate <= jd_after) {
    if (hijri__search_conjunction(jd_after + 30.0, &candidate) !=
        HIJRI_EVENT_OK) {
      return HIJRI_EVENT_NOT_FOUND;
    }
  }
  *result_jd = candidate;
  return HIJRI_EVENT_OK;
}

HIJRIDEF HijriEventStatus
hijri_find_relevant_conjunction(double jd_evening, double *result_jd) {
  double previous, next;
  if (hijri_find_previous_conjunction(jd_evening, &previous) !=
          HIJRI_EVENT_OK ||
      hijri_find_next_conjunction(jd_evening, &next) != HIJRI_EVENT_OK) {
    return HIJRI_EVENT_NOT_FOUND;
  }
  *result_jd = fabs(jd_evening - previous) <= fabs(next - jd_evening)
                   ? previous
                   : next;
  return HIJRI_EVENT_OK;
}

/* ---- Hilal parameters and criteria
 * -------------------------------------------- */

/* The sun and moon quantities at p->jd_sunset_ut, which must be a found
 * sunset at loc. Shared by hijri_compute_evening_parameters and the global
 * rule's point test, so the two cannot measure an evening differently. */
static void hijri__evening_positions(HijriEveningParameters *p,
                                     const HijriLocation *loc,
                                     const HijriSunsetConvention *conv) {
  double jd_tt = hijri_jd_tt_from_ut(p->jd_sunset_ut);
  HijriSunPosition sun = hijri_sun_position(jd_tt);
  HijriMoonPosition moon = hijri_moon_position(jd_tt);
  double moon_ra_topo;
  double moon_dec_topo;
  double semidiameter_deg = 0.2725076 * moon.horizontal_parallax_deg;

  hijri_moon_topocentric(&moon, p->jd_sunset_ut, loc->latitude_deg,
                         loc->longitude_deg, loc->elevation_m, &moon_ra_topo,
                         &moon_dec_topo);

  p->sun_center_geometric_altitude_deg =
      hijri__altitude_gast_deg(sun.right_ascension_deg, sun.declination_deg,
                               p->jd_sunset_ut, loc);
  p->moon_center_geometric_altitude_deg =
      hijri__altitude_deg(moon_ra_topo, moon_dec_topo, p->jd_sunset_ut, loc);
  p->moon_center_geocentric_altitude_deg = hijri__altitude_deg(
      moon.right_ascension_deg, moon.declination_deg, p->jd_sunset_ut, loc);
  p->moon_upper_limb_apparent_altitude_deg =
      p->moon_center_geometric_altitude_deg + semidiameter_deg +
      conv->refraction_at_horizon_deg;
  p->geocentric_elongation_deg = hijri__angular_separation_deg(
      moon.right_ascension_deg, moon.declination_deg, sun.right_ascension_deg,
      sun.declination_deg);
  p->topocentric_elongation_deg = hijri__angular_separation_deg(
      moon_ra_topo, moon_dec_topo, sun.right_ascension_deg,
      sun.declination_deg);
}

static void hijri__yallop_from_parameters(const HijriEveningParameters *p,
                                          const HijriLocation *loc,
                                          HijriYallopResult *out);

HIJRIDEF HijriEveningParameters
hijri_compute_evening_parameters(int gy, int gm, int gd,
                                 const HijriLocation *loc,
                                 const HijriSunsetConvention *conv) {
  HijriEveningParameters p;
  /* hijri_find_sunset() scans forward 24 hours from the instant it is given
   * and its parameter is named jd_local_midnight_ut, so it must be handed
   * LOCAL midnight expressed in UT -- not UT midnight.
   *
   * This previously passed hijri_jd_from_gregorian() directly, which is 0h UT.
   * East of Greenwich that is harmless, because local sunset still falls inside
   * the same UT day. West of roughly 90 deg W it is not: local sunset happens
   * after 00:00 UT the following day, outside the scan window, so the search
   * returned the PREVIOUS local evening. Every predicate, both visibility
   * models, and the calendar conversion inherited that off-by-one-day error
   * across the Americas and the Pacific.
   *
   * Local midnight is approximated as mean solar time from longitude alone.
   * That is deliberate: hijri.h does not depend on timezone.h and carries no
   * zone database. Against civil time it can differ by a couple of hours at a
   * zone's edge, which never approaches the one-day error it replaces, but it
   * does mean the "evening of date D" is the solar-day evening rather than the
   * civil-day one. Callers needing civil-day semantics should resolve the
   * offset themselves and call the JD-based entry points. */
  double jd_midnight = hijri_jd_from_gregorian(gy, gm, (double)gd) -
                       loc->longitude_deg / 360.0;

  p.jd_sunset_ut = NAN;
  p.jd_relevant_conjunction_ut = NAN;
  p.jd_moonset_ut = NAN;
  p.sunset_status = hijri_find_sunset(jd_midnight, loc, conv, &p.jd_sunset_ut);
  p.moonset_status = p.sunset_status;
  p.sun_center_geometric_altitude_deg = NAN;
  p.moon_center_geometric_altitude_deg = NAN;
  p.moon_center_geocentric_altitude_deg = NAN;
  p.moon_upper_limb_apparent_altitude_deg = NAN;
  p.geocentric_elongation_deg = NAN;
  p.topocentric_elongation_deg = NAN;
  p.moon_age_hours = NAN;
  p.lag_time_minutes = NAN;
  p.conjunction_before_sunset = 0;
  p.moonset_after_sunset = 0;
  p.yallop_q = NAN;

  if (p.sunset_status != HIJRI_EVENT_OK) {
    p.jd_sunset_ut = NAN;
    return p;
  }

  hijri__evening_positions(&p, loc, conv);

  if (hijri_find_relevant_conjunction(p.jd_sunset_ut,
                                      &p.jd_relevant_conjunction_ut) ==
      HIJRI_EVENT_OK) {
    p.moon_age_hours =
        (p.jd_sunset_ut - p.jd_relevant_conjunction_ut) * 24.0;
    p.conjunction_before_sunset =
        (p.jd_relevant_conjunction_ut < p.jd_sunset_ut);
  } else {
    /* Unreachable from valid civil dates; reported rather than echoed. */
    p.jd_relevant_conjunction_ut = NAN;
    p.moon_age_hours = NAN;
    p.conjunction_before_sunset = 0;
  }

  p.moonset_status =
      hijri_find_moonset(p.jd_sunset_ut, loc, conv, &p.jd_moonset_ut);
  if (p.moonset_status == HIJRI_EVENT_OK) {
    p.lag_time_minutes =
        (p.jd_moonset_ut - p.jd_sunset_ut) * 24.0 * 60.0;
    p.moonset_after_sunset = (p.jd_moonset_ut > p.jd_sunset_ut);
  } else {
    p.jd_moonset_ut = NAN;
  }

  if (p.sunset_status == HIJRI_EVENT_OK && p.moonset_status == HIJRI_EVENT_OK) {
    HijriYallopResult y;
    hijri__yallop_from_parameters(&p, loc, &y);
    p.yallop_q = y.q;
  }

  return p;
}

HIJRIDEF int
hijri_local_predicate_evaluate(HijriLocalPredicate predicate,
                               const HijriEveningParameters *p) {
  switch (predicate) {
  /* RESOLVED: combination rule. UNRESOLVED: elongation frame. Do not "clean
   * up" the remaining gap without a primary source.
   *
   * Combination rule, resolved as conjunctive (all three ANDed). Three
   * independent secondary sources agree: Kemenag's Bimas Islam directorate
   * words it with "serta" (conjunctive), T. Djamaluddin's 2010 article words
   * it with "dan" (conjunctive), and Sado (2014), as cited by Fitriyani,
   * Isfihani and Octasari (2024), lists the three parameters as a three-item
   * a/b/c list. One dissenting phrasing exists: Djamaluddin's own 2016
   * article words the last two terms with "atau" (disjunctive) -- the same
   * author writing "dan" six years earlier. The form this file shipped
   * before this change, (altitude AND elongation) OR age, matched none of
   * the four sources above. See docs/research/2026-08-15-mabims-1992-combination.md
   * for the verbatim quotations and the measured impact of the change.
   *
   * Three convergent secondary sources are not a technical standard. No
   * primary MABIMS document has been located. Anyone who later locates one
   * should treat this resolution as provisional, not as a closed question.
   *
   * Elongation frame, still UNRESOLVED. Whether the 3 deg elongation is
   * geocentric or topocentric is not stated by any source located for the
   * 1992 criterion. T. Djamaluddin's 2023 article settles the frame for the
   * NEW MABIMS criteria (3 deg altitude, 6.4 deg elongation, both
   * topocentric) only, and says nothing about the 1992 criterion. His
   * geometric argument -- that a geocentric elongation cannot be paired with
   * a topocentric altitude -- would carry over to 1992 only if the 1992
   * altitude is itself topocentric, and that premise is unspecified. The
   * field below stays geocentric and stays flagged, and this file does not
   * resolve it by inference.
   *
   * SUPERSEDED: the 2-3-8 criterion. Kemenag's Dirjen Bimas Islam circular
   * B-79/DJ.III/HM.00/02/2022, issued 25 February 2022, replaced 2-3-8 with
   * altitude 3 deg and elongation 6.4 deg for the four MABIMS states,
   * first applied for Ramadan 1443 H. NU's Lembaga Falakiyah also adopted
   * 3 and 6.4 deg. Muhammadiyah retained wujudul hilal, which this library
   * ships separately as HIJRI_PREDICATE_WUJUDUL_HILAL. This predicate is
   * retained here for historical evaluation, not as the currently governing
   * rule. */
  case HIJRI_PREDICATE_MABIMS_1992:
    return p->moon_center_geometric_altitude_deg >= HIJRI_MABIMS_1992_ALTITUDE_DEG &&
           p->geocentric_elongation_deg >= HIJRI_MABIMS_1992_ELONGATION_DEG &&
           p->moon_age_hours >= HIJRI_MABIMS_1992_AGE_HOURS;
  /* Both parameters are topocentric. The criterion derives from Odeh (2004),
   * whose elongation is topocentric, and pairing a geocentric elongation with
   * a topocentric altitude is geometrically incoherent -- the two would be
   * measured from different origins. T. Djamaluddin, formerly head of LAPAN
   * and a principal author of Indonesia's criteria, states it directly:
   * "Kriteria Baru MABIMS adalah tinggi bulan toposentrik 3 derajat dan
   * elongasi toposentrik 6,4 derajat."
   *
   * moon_center_geometric_altitude_deg is already topocentric -- it comes from
   * hijri_moon_altitude(), which applies hijri_moon_topocentric(). "Geometric"
   * here means unrefracted, not geocentric.
   *
   * Still undocumented by any primary source: whether the altitude is to the
   * Moon's centre or upper limb, and whether refraction applies. Centre and
   * no-refraction are assumed.
   *
   * A third question used to sit in that list, whether exactly 3.0 deg
   * passes, because MUIS words its rule as "exceed" where the comparison
   * below is >=. The sources still do not answer it and the case is
   * unreachable, so it costs nothing. Every evening from 2000 to 2049 at the
   * four MABIMS capitals with a moonset after sunset, 70572 in total, gives
   * zero values landing exactly on either threshold. Between 0 and 4 evenings
   * per capital fall within the 0.0070 deg DE440 error bar of one, and those
   * are undecidable whichever operator is written. What is NOT settled is
   * whether MUIS rounds its published quantities before comparing, which
   * would make exact values reachable in their arithmetic though not in ours.
   *
   * VALIDATION COVERAGE, and it is uneven across the four MABIMS states.
   * Indonesia is checked against 37 months of an official published
   * calendar. Malaysia, Singapore and Brunei are checked against their own
   * published calendars, every month: JAKIM 37 month starts from 2024 to
   * 2026, MUIS 27 and Brunei's Taqwim 27. The predicate supports every one
   * and is never one day early, at Kuala Lumpur for Malaysia and Brunei and
   * at Singapore for Singapore. The three calendars agree on every month
   * they share. Brunei is evaluated at Kuala Lumpur because Bandar Seri
   * Begawan misses two months of that shared calendar, one of them in
   * Brunei's own record. Sources and measurement are in
   * docs/research/2026-10-16-mabims-full-calendars.md.
   *
   * Separate fixtures per state are not a formality, and the tempting
   * argument that one criterion through one code path makes an Indonesian
   * fixture cover the rest is
   * false. This predicate is not location-invariant. Comparing the verdict
   * it returns at Jakarta against each of the other three capitals, every
   * evening from 2022 to 2026 that has a moonset after sunset, a window
   * lying wholly after the February 2022 circular that made 3 and 6.4
   * govern:
   *
   *     Singapore              3 evenings differ of 1758
   *     Kuala Lumpur           5 evenings differ of 1757
   *     Bandar Seri Begawan    7 evenings differ of 1757
   *
   * A differing verdict is a differing month start, so that is three to
   * seven disagreeing month starts in five years, and they are precisely
   * the starts an Indonesian fixture says nothing about. A caller outside
   * Indonesia is getting a result checked against their own authority's
   * published calendar for 2024 to 2026, and for no other years.
   *
   * One thing tempers that without removing it. The divergences sit in the
   * marginal population this file's header already documents as the band
   * where the verdict is a coin toss the arithmetic cannot settle, so
   * a fuller fixture for these states would validate the library exactly
   * where the criterion is least decisive.
   *
   * tests/test_hijri.c pins these counts, so a change to the criterion or to
   * the sunset and moonset solvers moves a committed number rather than
   * passing unnoticed. They are a relationship between four coordinates and
   * not a defect rate: they show an Indonesian fixture cannot transfer, and
   * they do not show the library is wrong at the other three. The
   * official-calendar fixtures in the same file are what bear on that, for
   * the months each one covers. */
  case HIJRI_PREDICATE_MABIMS_2021:
    return p->moon_center_geometric_altitude_deg >= HIJRI_MABIMS_2021_ALTITUDE_DEG &&
           p->topocentric_elongation_deg >= HIJRI_MABIMS_2021_ELONGATION_DEG;
  /* Pedoman Hisab Muhammadiyah (Majelis Tarjih dan Tajdid, 2009), pp.
   * 88-95: h'b = (hb - Pb) + R'b + SDb + Dip, upper limb, apparent,
   * topocentric; the month begins when ijtimak precedes sunset and
   * h'b > 0. No dip term appears below deliberately: the book credits the
   * altitude with +Dip but also computes SUNSET with dip (later for an
   * elevated observer), and the two effects cancel to ~1 arcminute --
   * verified against the book's own worked example, which this library
   * reproduces to 0.4' (see tests/test_hijri.c and
   * docs/research/2026-08-01-wujudul-hilal-convention.md). Adding dip on
   * the altitude side alone would deviate from the source by ~17'.
   *
   * SUPERSEDED for Muhammadiyah: from 1447 H the Muhammadiyah calendar
   * follows KHGT (Kalender Hijriah Global Tunggal, Istanbul 2016), a global
   * criterion, HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT. The Maklumat
   * fixtures in tests/test_hijri.c therefore end at 1446 H and cannot be
   * extended under this predicate. The predicate below is still wujudul
   * hilal and still correct as such, reproducing the book's worked example
   * to 0.4'. What changed is the authority that used it, so it is retained
   * for historical evaluation and for callers applying the criterion
   * locally, not as Muhammadiyah's currently governing rule. */
  case HIJRI_PREDICATE_WUJUDUL_HILAL:
    return p->conjunction_before_sunset &&
           p->moon_upper_limb_apparent_altitude_deg > HIJRI_WUJUDUL_HILAL_LIMB_DEG;
  case HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES:
    return p->moonset_status == HIJRI_EVENT_OK &&
           p->lag_time_minutes >= HIJRI_LAG_THRESHOLD_MINUTES;
  /* Neutrally named research predicate -- claims no authority, so no external
   * convention governs it. Stated explicitly for the record: the elongation
   * here is geocentric. That is a choice, not a requirement; a caller wanting
   * the topocentric form should read topocentric_elongation_deg directly. */
  case HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8:
    return p->moon_center_geometric_altitude_deg >= HIJRI_RESEARCH_ALTITUDE_DEG &&
           p->geocentric_elongation_deg >= HIJRI_RESEARCH_ELONGATION_DEG;
  case HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET:
    return p->conjunction_before_sunset &&
           p->moonset_status == HIJRI_EVENT_OK &&
           p->moonset_after_sunset;
  case HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8:
    return p->moon_center_geocentric_altitude_deg >=
               HIJRI_RESEARCH_ALTITUDE_DEG &&
           p->geocentric_elongation_deg >= HIJRI_RESEARCH_ELONGATION_DEG;
  case HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA:
    return p->moonset_status == HIJRI_EVENT_OK &&
           p->lag_time_minutes > HIJRI_EGYPT_LAG_MINUTES &&
           p->moon_age_hours + p->lag_time_minutes / 60.0 >=
               HIJRI_EGYPT_AGE_AT_MOONSET_HOURS;
  case HIJRI_PREDICATE_YALLOP_A:
    return p->yallop_q > HIJRI_YALLOP_ZONE_A_Q;
  case HIJRI_PREDICATE_YALLOP_A_OR_B:
    return p->yallop_q > HIJRI_YALLOP_ZONE_B_Q;
  default:
    return 0;
  }
}

/* No isnan branch anywhere below, deliberately. When value is NAN the margin
 * is NAN and both > and >= against it are already false, so passes falls out
 * as 0 without a special case. A branch here would be a second place for the
 * NAN policy to drift from the predicate's. */
static HijriDecisionTermMargin
hijri__decision_term(HijriDecisionTerm term, HijriUnit unit, double value,
                     double threshold, int strict) {
  HijriDecisionTermMargin row;
  row.term = term;
  row.unit = unit;
  row.value = value;
  row.threshold = threshold;
  row.margin = value - threshold;
  row.strict = strict;
  row.passes = strict ? (row.margin > 0.0) : (row.margin >= 0.0);
  return row;
}

/* Mirrors the switch above, term for term, reading the same constants. The
 * `moonset_status == HIJRI_EVENT_OK` guard in two of those predicates is not
 * a term, it is availability, and the NAN margin already expresses it: when
 * moonset was not found lag_time_minutes is NAN, so the lag term reports a
 * NAN margin and does not pass. Likewise conjunction_before_sunset is exactly
 * jd_relevant_conjunction_ut < jd_sunset_ut, which is moon_age_hours > 0
 * strictly, and moonset_after_sunset is lag_time_minutes > 0 on the same
 * reasoning, so both appear here as strict terms against zero.
 *
 * tests/test_hijri.c writes each predicate's boolean structure a second time
 * and recombines these per-term results with it. That duplication is the
 * point: it is what detects this function drifting from the switch above. */
HIJRIDEF HijriDecisionMargins
hijri_predicate_margins(HijriLocalPredicate predicate,
                        const HijriEveningParameters *p) {
  HijriDecisionMargins out;
  int index;

  for (index = 0; index < HIJRI_MAX_DECISION_TERMS; index++)
    out.terms[index] = hijri__decision_term(HIJRI_TERM_MOON_CENTER_ALTITUDE,
                                            HIJRI_UNIT_DEGREES, NAN, NAN, 0);
  out.count = 0;

  switch (predicate) {
  case HIJRI_PREDICATE_MABIMS_1992:
    out.count = 3;
    out.terms[0] = hijri__decision_term(
        HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_UNIT_DEGREES,
        p->moon_center_geometric_altitude_deg,
        HIJRI_MABIMS_1992_ALTITUDE_DEG, 0);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_GEOCENTRIC_ELONGATION, HIJRI_UNIT_DEGREES,
        p->geocentric_elongation_deg, HIJRI_MABIMS_1992_ELONGATION_DEG, 0);
    out.terms[2] = hijri__decision_term(HIJRI_TERM_MOON_AGE, HIJRI_UNIT_HOURS,
                                        p->moon_age_hours,
                                        HIJRI_MABIMS_1992_AGE_HOURS, 0);
    break;
  case HIJRI_PREDICATE_MABIMS_2021:
    out.count = 2;
    out.terms[0] = hijri__decision_term(
        HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_UNIT_DEGREES,
        p->moon_center_geometric_altitude_deg,
        HIJRI_MABIMS_2021_ALTITUDE_DEG, 0);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_TOPOCENTRIC_ELONGATION, HIJRI_UNIT_DEGREES,
        p->topocentric_elongation_deg, HIJRI_MABIMS_2021_ELONGATION_DEG, 0);
    break;
  case HIJRI_PREDICATE_WUJUDUL_HILAL:
    out.count = 2;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_MOON_AGE, HIJRI_UNIT_HOURS,
                                        p->moon_age_hours, 0.0, 1);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_MOON_UPPER_LIMB_ALTITUDE, HIJRI_UNIT_DEGREES,
        p->moon_upper_limb_apparent_altitude_deg,
        HIJRI_WUJUDUL_HILAL_LIMB_DEG, 1);
    break;
  case HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES:
    out.count = 1;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_LAG_TIME,
                                        HIJRI_UNIT_MINUTES,
                                        p->lag_time_minutes,
                                        HIJRI_LAG_THRESHOLD_MINUTES, 0);
    break;
  case HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8:
    out.count = 2;
    out.terms[0] = hijri__decision_term(
        HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_UNIT_DEGREES,
        p->moon_center_geometric_altitude_deg, HIJRI_RESEARCH_ALTITUDE_DEG,
        0);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_GEOCENTRIC_ELONGATION, HIJRI_UNIT_DEGREES,
        p->geocentric_elongation_deg, HIJRI_RESEARCH_ELONGATION_DEG, 0);
    break;
  case HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET:
    out.count = 2;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_MOON_AGE, HIJRI_UNIT_HOURS,
                                        p->moon_age_hours, 0.0, 1);
    out.terms[1] = hijri__decision_term(HIJRI_TERM_LAG_TIME,
                                        HIJRI_UNIT_MINUTES,
                                        p->lag_time_minutes, 0.0, 1);
    break;
  case HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8:
    out.count = 2;
    out.terms[0] = hijri__decision_term(
        HIJRI_TERM_MOON_GEOCENTRIC_ALTITUDE, HIJRI_UNIT_DEGREES,
        p->moon_center_geocentric_altitude_deg, HIJRI_RESEARCH_ALTITUDE_DEG,
        0);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_GEOCENTRIC_ELONGATION, HIJRI_UNIT_DEGREES,
        p->geocentric_elongation_deg, HIJRI_RESEARCH_ELONGATION_DEG, 0);
    break;
  case HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA:
    out.count = 2;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_LAG_TIME,
                                        HIJRI_UNIT_MINUTES,
                                        p->lag_time_minutes,
                                        HIJRI_EGYPT_LAG_MINUTES, 1);
    out.terms[1] = hijri__decision_term(
        HIJRI_TERM_MOON_AGE_AT_MOONSET, HIJRI_UNIT_HOURS,
        p->moon_age_hours + p->lag_time_minutes / 60.0,
        HIJRI_EGYPT_AGE_AT_MOONSET_HOURS, 0);
    break;
  case HIJRI_PREDICATE_YALLOP_A:
    out.count = 1;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_YALLOP_Q, HIJRI_UNIT_NONE,
                                        p->yallop_q, HIJRI_YALLOP_ZONE_A_Q, 1);
    break;
  case HIJRI_PREDICATE_YALLOP_A_OR_B:
    out.count = 1;
    out.terms[0] = hijri__decision_term(HIJRI_TERM_YALLOP_Q, HIJRI_UNIT_NONE,
                                        p->yallop_q, HIJRI_YALLOP_ZONE_B_Q, 1);
    break;
  default:
    break;
  }

  return out;
}

HIJRIDEF double hijri_yallop_q(double arcv_deg, double w) {
  return (arcv_deg -
          (11.8371 - 6.3226 * w + 0.7319 * w * w - 0.1018 * w * w * w)) /
         10.0;
}

HIJRIDEF HijriYallopZone hijri_yallop_classify(double arcv_deg, double w) {
  double q = hijri_yallop_q(arcv_deg, w);
  if (q > HIJRI_YALLOP_ZONE_A_Q)
    return HIJRI_YALLOP_A_EASILY_VISIBLE;
  if (q > HIJRI_YALLOP_ZONE_B_Q)
    return HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS;
  if (q > -0.160)
    return HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID;
  if (q > -0.232)
    return HIJRI_YALLOP_D_NEEDS_OPTICAL_AID;
  if (q > -0.293)
    return HIJRI_YALLOP_E_NOT_VISIBLE_TELESCOPE;
  return HIJRI_YALLOP_F_NOT_VISIBLE_BELOW_LIMIT;
}

HIJRIDEF double hijri_odeh_v(double arcv_deg, double w) {
  return arcv_deg -
         (-0.1018 * w * w * w + 0.7319 * w * w - 6.3226 * w + 7.1651);
}

HIJRIDEF HijriOdehZone hijri_odeh_classify(double arcv_deg, double w) {
  double v = hijri_odeh_v(arcv_deg, w);
  if (v >= 5.65)
    return HIJRI_ODEH_VISIBLE_NAKED_EYE;
  if (v >= 2.0)
    return HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE;
  if (v >= -0.96)
    return HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_ONLY;
  return HIJRI_ODEH_NOT_VISIBLE;
}

static double
hijri__topocentric_crescent_width_arcmin(const HijriMoonPosition *moon,
                                         double moon_geocentric_altitude_deg,
                                         double elongation_deg,
                                         const HijriLocation *loc) {
  double earth_radii = moon->distance_km / 6378.14;
  double observer_radii = 1.0 + loc->elevation_m / (6378.14 * 1000.0);
  double topocentric_distance =
      sqrt(earth_radii * earth_radii +
           observer_radii * observer_radii -
           2.0 * earth_radii * observer_radii *
               sin(HIJRI__DEG2RAD(moon_geocentric_altitude_deg)));
  double geocentric_semidiameter_deg =
      0.2725076 * moon->horizontal_parallax_deg;
  double topocentric_semidiameter_deg =
      geocentric_semidiameter_deg * earth_radii / topocentric_distance;
  return 60.0 * topocentric_semidiameter_deg *
         (1.0 - cos(HIJRI__DEG2RAD(elongation_deg)));
}

static void hijri__yallop_from_parameters(const HijriEveningParameters *p,
                                          const HijriLocation *loc,
                                          HijriYallopResult *out) {
  HijriYallopResult result;
  double jd_tt;
  HijriSunPosition sun;
  HijriMoonPosition moon;
  double sun_altitude;
  double moon_geocentric_altitude;
  double moon_ra_topocentric;
  double moon_dec_topocentric;
  double elongation_topocentric;

  result.jd_best_time_ut =
      p->jd_sunset_ut + (p->lag_time_minutes * 4.0 / 9.0) / 1440.0;
  jd_tt = hijri_jd_tt_from_ut(result.jd_best_time_ut);
  sun = hijri_sun_position(jd_tt);
  moon = hijri_moon_position(jd_tt);
  sun_altitude =
      hijri__altitude_gast_deg(sun.right_ascension_deg,
                               sun.declination_deg, result.jd_best_time_ut,
                               loc);
  moon_geocentric_altitude =
      hijri__altitude_deg(moon.right_ascension_deg, moon.declination_deg,
                          result.jd_best_time_ut, loc);
  hijri_moon_topocentric(
      &moon, result.jd_best_time_ut, loc->latitude_deg, loc->longitude_deg,
      loc->elevation_m, &moon_ra_topocentric, &moon_dec_topocentric);
  elongation_topocentric = hijri__angular_separation_deg(
      moon_ra_topocentric, moon_dec_topocentric, sun.right_ascension_deg,
      sun.declination_deg);
  result.arcv_deg = moon_geocentric_altitude - sun_altitude;
  result.crescent_width_arcmin =
      hijri__topocentric_crescent_width_arcmin(
          &moon, moon_geocentric_altitude, elongation_topocentric, loc);
  result.q = hijri_yallop_q(result.arcv_deg,
                            result.crescent_width_arcmin);
  result.zone = hijri_yallop_classify(result.arcv_deg,
                                       result.crescent_width_arcmin);
  *out = result;
}

HIJRIDEF HijriYallopResult
hijri_yallop_evaluate_evening(int gy, int gm, int gd,
                              const HijriLocation *loc) {
  HijriEveningParameters p = hijri_compute_evening_parameters(
      gy, gm, gd, loc, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
  HijriYallopResult result;
  result.jd_best_time_ut = NAN;
  result.arcv_deg = NAN;
  result.crescent_width_arcmin = NAN;
  result.q = NAN;
  result.zone = HIJRI_YALLOP_F_NOT_VISIBLE_BELOW_LIMIT;

  if (p.sunset_status == HIJRI_EVENT_OK &&
      p.moonset_status == HIJRI_EVENT_OK) {
    hijri__yallop_from_parameters(&p, loc, &result);
  }
  return result;
}

HIJRIDEF HijriOdehResult
hijri_odeh_evaluate_evening(int gy, int gm, int gd,
                            const HijriLocation *loc) {
  HijriEveningParameters p = hijri_compute_evening_parameters(
      gy, gm, gd, loc, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
  HijriOdehResult result;
  result.jd_best_time_ut = NAN;
  result.arcv_deg = NAN;
  result.crescent_width_arcmin = NAN;
  result.v = NAN;
  result.zone = HIJRI_ODEH_NOT_VISIBLE;

  if (p.sunset_status == HIJRI_EVENT_OK &&
      p.moonset_status == HIJRI_EVENT_OK) {
    double jd_tt;
    HijriSunPosition sun;
    HijriMoonPosition moon;
    double sun_altitude;
    double moon_geocentric_altitude;
    double moon_ra_topocentric;
    double moon_dec_topocentric;
    double moon_topocentric_altitude;
    double elongation_topocentric;

    result.jd_best_time_ut =
        p.jd_sunset_ut + (p.lag_time_minutes * 4.0 / 9.0) / 1440.0;
    jd_tt = hijri_jd_tt_from_ut(result.jd_best_time_ut);
    sun = hijri_sun_position(jd_tt);
    moon = hijri_moon_position(jd_tt);
    sun_altitude =
        hijri__altitude_gast_deg(sun.right_ascension_deg,
                                 sun.declination_deg, result.jd_best_time_ut,
                                 loc);
    moon_geocentric_altitude =
        hijri__altitude_deg(moon.right_ascension_deg, moon.declination_deg,
                            result.jd_best_time_ut, loc);
    hijri_moon_topocentric(
        &moon, result.jd_best_time_ut, loc->latitude_deg, loc->longitude_deg,
        loc->elevation_m, &moon_ra_topocentric, &moon_dec_topocentric);
    moon_topocentric_altitude = hijri__altitude_deg(
        moon_ra_topocentric, moon_dec_topocentric, result.jd_best_time_ut, loc);
    elongation_topocentric = hijri__angular_separation_deg(
        moon_ra_topocentric, moon_dec_topocentric, sun.right_ascension_deg,
        sun.declination_deg);
    result.arcv_deg = moon_topocentric_altitude - sun_altitude;
    result.crescent_width_arcmin =
        hijri__topocentric_crescent_width_arcmin(
            &moon, moon_geocentric_altitude, elongation_topocentric, loc);
    result.v =
        hijri_odeh_v(result.arcv_deg, result.crescent_width_arcmin);
    result.zone =
        hijri_odeh_classify(result.arcv_deg, result.crescent_width_arcmin);
  }
  return result;
}

/* ---- Tabular calendar
 * --------------------------------------------------------- */

#define HIJRI__TABULAR_EPOCH_JD 1948439.5

static int hijri__is_leap_year(int year) {
  long y = year;
  long m = ((11 * y + 14) % 30 + 30) % 30;
  return m < 11;
}

static int hijri__year_length(int year) {
  return hijri__is_leap_year(year) ? 355 : 354;
}

static int hijri__month_length(int year, int month) {
  if (month == 12)
    return hijri__is_leap_year(year) ? 30 : 29;
  return (month % 2 == 1) ? 30 : 29;
}

/* Floor division. C's / truncates toward zero, so -6 / 30 is 0 rather than
 * the -1 the cycle index needs. Negative Hijri years are inside this
 * function's domain, so the distinction is load bearing. */
static long hijri__floor_div(long a, long b) {
  long q = a / b;
  if ((a % b != 0) && ((a < 0) != (b < 0)))
    q--;
  return q;
}

#define HIJRI__TABULAR_MIN_YEAR (-999999)
#define HIJRI__TABULAR_MAX_YEAR 999999

/* Representable and safe range: the Julian Days whose implied Hijri year fits
 * in an int with room to spare. Outside this, hijri_tabular_from_jd returns
 * the {0, 0, 0} sentinel rather than overflowing. This is wider than the
 * SUPPORTED and TESTED range, which is Hijri years 1 through 9999. The two are
 * different claims and are stated separately on purpose.
 *
 * HIJRI__TABULAR_MIN_JD is the Julian Day of the first day, month 1 day 1, of
 * HIJRI__TABULAR_MIN_YEAR, and HIJRI__TABULAR_MAX_JD is the Julian Day of the
 * last day of month 12 of HIJRI__TABULAR_MAX_YEAR. A test asserts this, so
 * the four constants must be changed together. */
#define HIJRI__TABULAR_MIN_JD (-352418227.5)
#define HIJRI__TABULAR_MAX_JD 356314750.5

HIJRIDEF int hijri_tabular_date_valid(HijriDate date) {
  if (date.year < HIJRI__TABULAR_MIN_YEAR || date.year > HIJRI__TABULAR_MAX_YEAR)
    return 0;
  if (date.month < 1 || date.month > 12)
    return 0;
  if (date.day < 1 || date.day > hijri__month_length(date.year, date.month))
    return 0;
  return 1;
}

HIJRIDEF double hijri_tabular_to_jd(HijriDate date) {
  long days = 0;

  /* The 30-year cycle is exactly 10631 days, so the walk only has to cover
   * the partial cycle. At most 29 iterations instead of one per year. */
  long cycles = hijri__floor_div((long)date.year - 1, 30);
  days = cycles * 10631;
  for (int y = (int)(cycles * 30) + 1; y < date.year; y++)
    days += hijri__year_length(y);

  for (int m = 1; m < date.month; m++)
    days += hijri__month_length(date.year, m);
  days += date.day - 1;

  return HIJRI__TABULAR_EPOCH_JD + (double)days;
}

HIJRIDEF HijriDate hijri_tabular_from_jd(double jd) {
  HijriDate invalid = {0, 0, 0};
  long days_elapsed, cycles, rem;
  int year, month;

  /* (long)floor(NAN) is undefined behaviour, and it is reachable: the
   * evening parameters set jd_sunset_ut and jd_moonset_ut to NAN whenever
   * their solver fails, so a caller who skips the status field lands here. */
  if (!(jd >= HIJRI__TABULAR_MIN_JD && jd <= HIJRI__TABULAR_MAX_JD))
    return invalid;

  days_elapsed = (long)floor(jd - HIJRI__TABULAR_EPOCH_JD + 0.5);
  cycles = hijri__floor_div(days_elapsed, 10631);
  year = (int)(cycles * 30) + 1;
  rem = days_elapsed - cycles * 10631; /* 0 <= rem < 10631 */

  while (rem >= hijri__year_length(year)) { /* at most 29 iterations */
    rem -= hijri__year_length(year);
    year++;
  }

  month = 1;
  while (rem >= hijri__month_length(year, month)) {
    rem -= hijri__month_length(year, month);
    month++;
  }

  {
    HijriDate result;
    result.year = year;
    result.month = month;
    result.day = (int)rem + 1;
    return result;
  }
}

/* ---- Top-level orchestration ----------------------------------------- */

HIJRIDEF HijriMonthDecision
hijri_evaluate_evening(int gy, int gm, int gd, const HijriLocation *loc,
                       HijriLocalPredicate predicate) {
  HijriMonthDecision result;
  const HijriSunsetConvention *conv;
  switch (predicate) {
  case HIJRI_PREDICATE_WUJUDUL_HILAL:
    conv = &HIJRI_SUNSET_CONVENTION_MUHAMMADIYAH;
    break;
  case HIJRI_PREDICATE_MABIMS_2021:
  case HIJRI_PREDICATE_MABIMS_1992:
    conv = &HIJRI_SUNSET_CONVENTION_KEMENAG;
    break;
  default:
    conv = &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL;
    break;
  }
  result.month_starts_next_day = 0;
  result.parameters = hijri_compute_evening_parameters(gy, gm, gd, loc, conv);

  if (result.parameters.sunset_status == HIJRI_EVENT_OK) {
    result.month_starts_next_day =
        hijri_local_predicate_evaluate(predicate, &result.parameters);
  }
  return result;
}

static double hijri__find_month_start_after_conjunction(
    double jd_conj, const HijriLocation *loc, HijriLocalPredicate predicate) {
  const int MAX_FORWARD_DAYS = 5;
  for (int k = 0; k < MAX_FORWARD_DAYS; k++) {
    double eve_jd = floor(jd_conj) + (double)k;
    int ey, em;
    double ed_frac;
    hijri_gregorian_from_jd(eve_jd, &ey, &em, &ed_frac);
    int ed = (int)floor(ed_frac + 0.5);

    HijriMonthDecision decision =
        hijri_evaluate_evening(ey, em, ed, loc, predicate);
    if (decision.parameters.sunset_status == HIJRI_EVENT_OK &&
        decision.month_starts_next_day) {
      return eve_jd + 1.0;
    }
  }
  return NAN;
}

HIJRIDEF int hijri_from_gregorian_with_local_predicate(
    int gy, int gm, int gd, const HijriLocation *loc,
    HijriLocalPredicate predicate, HijriDate *out) {
  double target_jd =
      floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  double jd_conjunction;
  double jd_month_start;
  int day_number;

  if (hijri_find_relevant_conjunction(target_jd + 1.0, &jd_conjunction) !=
      HIJRI_EVENT_OK) {
    return 0;
  }
  jd_month_start = hijri__find_month_start_after_conjunction(
      jd_conjunction, loc, predicate);

  if (isnan(jd_month_start) || target_jd < jd_month_start) {
    if (hijri_find_previous_conjunction(jd_conjunction - 1.0,
                                        &jd_conjunction) != HIJRI_EVENT_OK) {
      return 0;
    }
    jd_month_start = hijri__find_month_start_after_conjunction(
        jd_conjunction, loc, predicate);
    if (isnan(jd_month_start) || target_jd < jd_month_start) {
      return 0;
    }
  }

  day_number = (int)(target_jd - jd_month_start) + 1;
  if (day_number < 1 || day_number > 30) {
    return 0;
  }

  /* Sample the tabular calendar a few days *into* the month, not on the
   * boundary day itself -- the tabular calendar's own boundary can sit
   * a day off from the astronomically-resolved one, which would
   * otherwise misassign the month number (see README/commit notes). */
  HijriDate approx = hijri_tabular_from_jd(jd_month_start + 5.0);

  out->year = approx.year;
  out->month = approx.month;
  out->day = day_number;
  return 1;
}

/* ---- Umm al-Qura official table -----------------------------------------
 * The Umm al-Qura calendar is published by fiat by KACST; it is a table, not
 * a computation, and for several months it departs from its own stated
 * crescent criterion -- so no astronomical reconstruction can reproduce it
 * exactly (measured ceiling 96.5%; see
 * docs/research/2026-08-01-umm-al-qura-oracle.md).
 *
 * One 12-bit value per Hijri year 1300-1600 AH: bit (11 - (month-1)) set
 * means that month has 30 days, clear means 29. Derived from the ICU/CLDR
 * `islamic-umalqura` calendar -- the table shipped in browsers and operating
 * systems -- which was validated against five independently known Saudi
 * dates. Verified byte-identical to UMALQURA_MONTHLENGTH in ICU's
 * islamcal.cpp (Unicode license). Regeneration command recorded in the
 * research note above. */
#define HIJRI__UQ_YEAR_FIRST 1300
#define HIJRI__UQ_YEAR_COUNT 301
/* floor(JD) of 1882-11-12, which is 1 Muharram 1300. */
#define HIJRI__UQ_ANCHOR_JD 2408761.0
/* Sum of all month lengths below; the day after the table's last day. */
#define HIJRI__UQ_TOTAL_DAYS 106665

static const unsigned short hijri__uq_month_length[HIJRI__UQ_YEAR_COUNT] = {
    0x0AAA, 0x0D54, 0x0EC9, 0x06D4, 0x06EA, 0x036C, 0x0AAD, 0x0555,
    0x06A9, 0x0792, 0x0BA9, 0x05D4, 0x0ADA, 0x055C, 0x0D2D, 0x0695,
    0x074A, 0x0B54, 0x0B6A, 0x05AD, 0x04AE, 0x0A4F, 0x0517, 0x068B,
    0x06A5, 0x0AD5, 0x02D6, 0x095B, 0x049D, 0x0A4D, 0x0D26, 0x0D95,
    0x05AC, 0x09B6, 0x02BA, 0x0A5B, 0x052B, 0x0A95, 0x06CA, 0x0AE9,
    0x02F4, 0x0976, 0x02B6, 0x0956, 0x0ACA, 0x0BA4, 0x0BD2, 0x05D9,
    0x02DC, 0x096D, 0x054D, 0x0AA5, 0x0B52, 0x0BA5, 0x05B4, 0x09B6,
    0x0557, 0x0297, 0x054B, 0x06A3, 0x0752, 0x0B65, 0x056A, 0x0AAB,
    0x052B, 0x0C95, 0x0D4A, 0x0DA5, 0x05CA, 0x0AD6, 0x0957, 0x04AB,
    0x094B, 0x0AA5, 0x0B52, 0x0B6A, 0x0575, 0x0276, 0x08B7, 0x045B,
    0x0555, 0x05A9, 0x05B4, 0x09DA, 0x04DD, 0x026E, 0x0936, 0x0AAA,
    0x0D54, 0x0DB2, 0x05D5, 0x02DA, 0x095B, 0x04AB, 0x0A55, 0x0B49,
    0x0B64, 0x0B71, 0x05B4, 0x0AB5, 0x0A55, 0x0D25, 0x0E92, 0x0EC9,
    0x06D4, 0x0AE9, 0x096B, 0x04AB, 0x0A93, 0x0D49, 0x0DA4, 0x0DB2,
    0x0AB9, 0x04BA, 0x0A5B, 0x052B, 0x0A95, 0x0B2A, 0x0B55, 0x055C,
    0x04BD, 0x023D, 0x091D, 0x0A95, 0x0B4A, 0x0B5A, 0x056D, 0x02B6,
    0x093B, 0x049B, 0x0655, 0x06A9, 0x0754, 0x0B6A, 0x056C, 0x0AAD,
    0x0555, 0x0B29, 0x0B92, 0x0BA9, 0x05D4, 0x0ADA, 0x055A, 0x0AAB,
    0x0595, 0x0749, 0x0764, 0x0BAA, 0x05B5, 0x02B6, 0x0A56, 0x0E4D,
    0x0B25, 0x0B52, 0x0B6A, 0x05AD, 0x02AE, 0x092F, 0x0497, 0x064B,
    0x06A5, 0x06AC, 0x0AD6, 0x055D, 0x049D, 0x0A4D, 0x0D16, 0x0D95,
    0x05AA, 0x05B5, 0x02DA, 0x095B, 0x04AD, 0x0595, 0x06CA, 0x06E4,
    0x0AEA, 0x04F5, 0x02B6, 0x0956, 0x0AAA, 0x0B54, 0x0BD2, 0x05D9,
    0x02EA, 0x096D, 0x04AD, 0x0A95, 0x0B4A, 0x0BA5, 0x05B2, 0x09B5,
    0x04D6, 0x0A97, 0x0547, 0x0693, 0x0749, 0x0B55, 0x056A, 0x0A6B,
    0x052B, 0x0A8B, 0x0D46, 0x0DA3, 0x05CA, 0x0AD6, 0x04DB, 0x026B,
    0x094B, 0x0AA5, 0x0B52, 0x0B69, 0x0575, 0x0176, 0x08B7, 0x025B,
    0x052B, 0x0565, 0x05B4, 0x09DA, 0x04ED, 0x016D, 0x08B6, 0x0AA6,
    0x0D52, 0x0DA9, 0x05D4, 0x0ADA, 0x095B, 0x04AB, 0x0653, 0x0729,
    0x0762, 0x0BA9, 0x05B2, 0x0AB5, 0x0555, 0x0B25, 0x0D92, 0x0EC9,
    0x06D2, 0x0AE9, 0x056B, 0x04AB, 0x0A55, 0x0D29, 0x0D54, 0x0DAA,
    0x09B5, 0x04BA, 0x0A3B, 0x049B, 0x0A4D, 0x0AAA, 0x0AD5, 0x02DA,
    0x095D, 0x045E, 0x0A2E, 0x0C9A, 0x0D55, 0x06B2, 0x06B9, 0x04BA,
    0x0A5D, 0x052D, 0x0A95, 0x0B52, 0x0BA8, 0x0BB4, 0x05B9, 0x02DA,
    0x095A, 0x0B4A, 0x0DA4, 0x0ED1, 0x06E8, 0x0B6A, 0x056D, 0x0535,
    0x0695, 0x0D4A, 0x0DA8, 0x0DD4, 0x06DA, 0x055B, 0x029D, 0x062B,
    0x0B15, 0x0B4A, 0x0B95, 0x05AA, 0x0AAE, 0x092E, 0x0C8F, 0x0527,
    0x0695, 0x06AA, 0x0AD6, 0x055D, 0x029D,
};

/* Exact conversion for dates inside a table of months[] rows in the format
 * above, whose first row is first_year and begins on anchor_jd, and which
 * totals total_days days. Returns 0 outside it. */
static int hijri__table_lookup(const unsigned short *months, int first_year,
                               double anchor_jd, long total_days,
                               double target_jd, HijriDate *out) {
  long days = (long)(target_jd - anchor_jd);
  int index = 0;
  int m;

  if (days < 0 || days >= total_days) {
    return 0;
  }
  for (;;) {
    int year_len = 348; /* twelve 29-day months */
    for (m = 0; m < 12; m++) {
      if (months[index] & (1 << (11 - m))) {
        year_len++;
      }
    }
    if (days < year_len) {
      break;
    }
    days -= year_len;
    index++;
  }
  for (m = 0; m < 12; m++) {
    int month_len = (months[index] & (1 << (11 - m))) ? 30 : 29;
    if (days < month_len) {
      break;
    }
    days -= month_len;
  }
  out->year = first_year + index;
  out->month = m + 1;
  out->day = (int)days + 1;
  return 1;
}

HIJRIDEF int hijri_umm_al_qura_from_gregorian(int gy, int gm, int gd,
                                               HijriDate *out) {
  double target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  if (hijri__table_lookup(hijri__uq_month_length, HIJRI__UQ_YEAR_FIRST,
                          HIJRI__UQ_ANCHOR_JD, HIJRI__UQ_TOTAL_DAYS, target_jd,
                          out)) {
    return 1;
  }
  /* Before 1882-11-12 or after 2174-11-25: fall back to the astronomical
   * reconstruction, which is exactly what this function was before the
   * table existed. */
  return hijri_from_gregorian_with_local_predicate(
      gy, gm, gd, &HIJRI_LOCATION_MECCA,
      HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET, out);
}

HIJRIDEF int hijri_umm_al_qura_covers(int gy, int gm, int gd) {
  double target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  return target_jd >= HIJRI__UQ_ANCHOR_JD &&
         target_jd < HIJRI__UQ_ANCHOR_JD + (double)HIJRI__UQ_TOTAL_DAYS;
}

/* ---- Diyanet global rule ------------------------------------------------
 * The rule of the 2016 Istanbul congress, as Diyanet's America bulletin
 * states it. Day D begins a month when, on the evening of D-1, the crescent
 * reaches the entry's predicate somewhere on Earth before 00:00 UT of D, or
 * on the Americas mainland provided the conjunction falls before dawn in
 * Wellington on D. Derivation and the measured score are in
 * docs/research/2026-10-25-diyanet-global-rule.md. */

/* Westernmost longitude of the Americas mainland at each whole degree of
 * latitude from 53 S to 71 N, islands excluded. Derived from Natural Earth
 * 1:50m land, which is in the public domain, by the script in the research
 * note above. */
#define HIJRI__AMERICAS_FIRST_LATITUDE -53
#define HIJRI__AMERICAS_ROWS 125
static const double hijri__americas_west_coast[HIJRI__AMERICAS_ROWS] = {
    -73.41, -73.55, -74.87, -74.36, -74.38, -74.58, -74.17, -75.07,
    -73.37, -73.23, -72.76, -72.70, -73.98, -73.67, -73.32, -73.48,
    -73.17, -72.78, -72.20, -71.92, -71.62, -71.52, -71.65, -71.36,
    -71.51, -71.14, -70.83, -70.64, -70.49, -70.52, -70.42, -70.19,
    -70.14, -70.15, -70.31, -70.87, -72.11, -74.03, -75.46, -76.29,
    -76.49, -77.15, -77.67, -78.21, -78.65, -79.22, -79.82, -81.16,
    -81.12, -81.01, -79.89, -80.77, -80.86, -80.13, -79.57, -78.60,
    -77.70, -77.39, -77.36, -77.35, -77.71, -81.67, -83.63, -85.71,
    -85.75, -86.67, -87.63, -91.40, -92.68, -97.81, -100.28, -102.38,
    -104.25, -105.49, -105.33, -105.65, -110.08, -110.93, -112.12, -112.23,
    -114.01, -114.20, -114.57, -115.80, -116.30, -116.85, -117.28, -118.49,
    -120.65, -121.53, -122.17, -123.00, -123.71, -124.02, -124.13, -124.23,
    -124.46, -124.13, -124.02, -123.95, -124.16, -124.67, -123.09, -124.76,
    -127.46, -128.20, -128.49, -130.08, -163.29, -161.31, -158.68, -157.61,
    -161.79, -164.14, -165.10, -165.74, -164.71, -160.88, -166.64, -166.83,
    -161.67, -165.26, -164.01, -162.52, -157.44,
};

/* Wellington, where the Americas clause reads its dawn. */
static const HijriLocation hijri__wellington = {-41.2865, 174.7762, 0.0,
                                                "Wellington"};

static double hijri__sun_center_altitude(double jd_ut,
                                         const HijriLocation *loc,
                                         const HijriSunsetConvention *conv) {
  (void)conv;
  return hijri_sun_altitude(jd_ut, loc);
}

/* Dawn at Wellington on the day whose 00:00 UT is jd_day_ut: the Sun's
 * centre rising through -18 degrees between local mean midnight and noon. */
static int hijri__wellington_dawn(double jd_day_ut, double *result_jd) {
  double midnight = jd_day_ut - hijri__wellington.longitude_deg / 360.0;
  return hijri__bisect_crossing(hijri__sun_center_altitude,
                                &hijri__wellington,
                                &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL,
                                midnight, midnight + 0.5, -18.0, result_jd);
}

/* Whether the point at lat, lon passes on the evening whose date has 00:00
 * UT at jd_evening_ut. Sunset is written to *sunset_jd whenever it is found,
 * and the return is -1 when it is not. */
static int hijri__global_point_passes(HijriLocalPredicate predicate,
                                      double jd_conjunction,
                                      double jd_evening_ut, double lat,
                                      double lon, double *sunset_jd) {
  const HijriSunsetConvention *conv = &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL;
  HijriLocation loc;
  HijriEveningParameters p;

  loc.latitude_deg = lat;
  loc.longitude_deg = lon;
  loc.elevation_m = 0.0;
  loc.name = 0;
  if (hijri_find_sunset(jd_evening_ut - lon / 360.0, &loc, conv,
                        sunset_jd) != HIJRI_EVENT_OK) {
    return -1;
  }
  p.jd_sunset_ut = *sunset_jd;
  p.jd_relevant_conjunction_ut = jd_conjunction;
  p.jd_moonset_ut = NAN;
  p.sunset_status = HIJRI_EVENT_OK;
  p.moonset_status = HIJRI_EVENT_NOT_FOUND;
  hijri__evening_positions(&p, &loc, conv);
  p.moon_age_hours = (*sunset_jd - jd_conjunction) * 24.0;
  p.lag_time_minutes = NAN;
  p.conjunction_before_sunset = jd_conjunction < *sunset_jd;
  p.moonset_after_sunset = 0;
  return p.conjunction_before_sunset &&
         hijri_local_predicate_evaluate(predicate, &p);
}

/* Whether the day whose 00:00 UT is jd_day_ut begins a month. B is tried
 * before A, and A steps 4 degrees of latitude, because over the fixture
 * dates that measured faster than A first at 2 degrees with the same score.
 * The times are in the research note above. */
static int hijri__global_rule_starts(HijriLocalPredicate predicate,
                                     double jd_conjunction,
                                     double jd_day_ut) {
  double jd_evening_ut = jd_day_ut - 1.0;
  double dawn, sunset;
  int lat, row;

  /* A needs the conjunction before a sunset before 00:00 UT, and B needs it
   * before Wellington's dawn, which is earlier still. */
  if (jd_conjunction >= jd_day_ut) {
    return 0;
  }

  /* B: the Americas mainland, if the conjunction precedes Wellington's
   * dawn on D. */
  if (hijri__wellington_dawn(jd_day_ut, &dawn) && jd_conjunction < dawn) {
    for (row = 0; row < HIJRI__AMERICAS_ROWS; row++) {
      if (hijri__global_point_passes(
              predicate, jd_conjunction, jd_evening_ut,
              (double)(HIJRI__AMERICAS_FIRST_LATITUDE + row),
              hijri__americas_west_coast[row], &sunset) == 1) {
        return 1;
      }
    }
  }

  /* A: at every fourth degree of latitude, the westernmost point whose
   * sunset is still before 00:00 UT, found by bisecting longitude over
   * [-180, 0]. A latitude where a sunset is missing is skipped. */
  for (lat = -60; lat <= 60; lat += 4) {
    double east = 0.0, west = -180.0;
    int step, ok = 1;
    for (step = 0; step < 11 && ok; step++) {
      double mid = 0.5 * (east + west);
      HijriLocation loc;
      loc.latitude_deg = (double)lat;
      loc.longitude_deg = mid;
      loc.elevation_m = 0.0;
      loc.name = 0;
      if (hijri_find_sunset(jd_evening_ut - mid / 360.0, &loc,
                            &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL,
                            &sunset) != HIJRI_EVENT_OK) {
        ok = 0;
      } else if (sunset < jd_day_ut) {
        east = mid;
      } else {
        west = mid;
      }
    }
    if (ok && hijri__global_point_passes(predicate, jd_conjunction,
                                         jd_evening_ut, (double)lat, east,
                                         &sunset) == 1 &&
        sunset < jd_day_ut) {
      return 1;
    }
  }
  return 0;
}

/* The first of the five days from the conjunction's that begins a month,
 * as the floor of its Julian Day like target_jd below, or NAN. The floor of
 * a conjunction after 12:00 UT is the next day, which an evening in the
 * Americas can still begin, so the search starts there. */
static double hijri__global_month_start(HijriLocalPredicate predicate,
                                        double jd_conjunction) {
  int k;
  for (k = 0; k < 5; k++) {
    double start = floor(jd_conjunction) + (double)k;
    if (hijri__global_rule_starts(predicate, jd_conjunction, start + 0.5)) {
      return start;
    }
  }
  return NAN;
}

/* The entry's predicate under the global rule. Follows
 * hijri_from_gregorian_with_local_predicate step for step. */
static int hijri__kind_global_rule(const HijriAuthorityEntry *entry, int gy,
                                   int gm, int gd, HijriDate *out) {
  double target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  double jd_conjunction, jd_month_start;
  int day_number;
  HijriDate approx;

  if (hijri_find_relevant_conjunction(target_jd + 1.0, &jd_conjunction) !=
      HIJRI_EVENT_OK) {
    return 0;
  }
  jd_month_start = hijri__global_month_start(entry->predicate, jd_conjunction);
  if (isnan(jd_month_start) || target_jd < jd_month_start) {
    if (hijri_find_previous_conjunction(jd_conjunction - 1.0,
                                        &jd_conjunction) != HIJRI_EVENT_OK) {
      return 0;
    }
    jd_month_start =
        hijri__global_month_start(entry->predicate, jd_conjunction);
    if (isnan(jd_month_start) || target_jd < jd_month_start) {
      return 0;
    }
  }
  day_number = (int)(target_jd - jd_month_start) + 1;
  if (day_number < 1 || day_number > 30) {
    return 0;
  }
  approx = hijri_tabular_from_jd(jd_month_start + 5.0);
  out->year = approx.year;
  out->month = approx.month;
  out->day = day_number;
  return 1;
}

/* ---- Authority kinds -----------------------------------------------------
 * One converter per kind of authority. Each returns 1 with *out filled, or 0
 * with *out untouched, and reads from the entry only what its kind needs.
 * hijri_authority_from_gregorian calls the one hijri__authority_kind names
 * for the authority, so a new kind is a new function here and its rows in
 * that table, with no edit to any other kind. */
typedef int (*hijri__authority_convert_fn)(const HijriAuthorityEntry *entry,
                                           int gy, int gm, int gd,
                                           HijriDate *out);

/* The entry's predicate evaluated at the entry's reference point. */
static int hijri__kind_local_predicate(const HijriAuthorityEntry *entry,
                                       int gy, int gm, int gd,
                                       HijriDate *out) {
  return hijri_from_gregorian_with_local_predicate(
      gy, gm, gd, &entry->reference, entry->predicate, out);
}

/* The Umm al-Qura table, and its reconstruction outside it. */
static int hijri__kind_umm_al_qura(const HijriAuthorityEntry *entry, int gy,
                                   int gm, int gd, HijriDate *out) {
  (void)entry;
  return hijri_umm_al_qura_from_gregorian(gy, gm, gd, out);
}

/* KHGT's published table, in the format of hijri__uq_month_length. Parsed
 * from Muhammadiyah's yearly calendars, as docs/research/2026-11-03-khgt-calendar.md
 * records. */
#define HIJRI__KHGT_YEAR_FIRST 1447
#define HIJRI__KHGT_YEAR_COUNT 46
/* floor(JD) of 2025-06-26, which is 1 Muharam 1447. */
#define HIJRI__KHGT_ANCHOR_JD 2460852.0
/* Sum of all month lengths below, so the table ends the day before this. */
#define HIJRI__KHGT_TOTAL_DAYS 16302

static const unsigned short hijri__khgt_month_length[HIJRI__KHGT_YEAR_COUNT] = {
    0x0B6A, 0x0575, 0x02B6, 0x0937, 0x049B, 0x0553, 0x06AA, 0x06D5,
    0x02DA, 0x095D, 0x049D, 0x0A4D, 0x0B25, 0x0D52, 0x0DA9, 0x05AD,
    0x02B6, 0x0A56, 0x0D17, 0x0693, 0x0749, 0x0754, 0x0B6A, 0x0575,
    0x02B6, 0x0A56, 0x0D4A, 0x0DA2, 0x0DD2, 0x05D5, 0x02DA, 0x095D,
    0x02AD, 0x0555, 0x0ACA, 0x0B55, 0x036C, 0x0976, 0x02B6, 0x0A57,
    0x052B, 0x0695, 0x06CA, 0x0AD5, 0x04EA, 0x0A5D,
};

/* KHGT's table, and its stated global rule outside it. */
static int hijri__kind_khgt(const HijriAuthorityEntry *entry, int gy, int gm,
                            int gd, HijriDate *out) {
  double target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  if (hijri__table_lookup(hijri__khgt_month_length, HIJRI__KHGT_YEAR_FIRST,
                          HIJRI__KHGT_ANCHOR_JD, HIJRI__KHGT_TOTAL_DAYS,
                          target_jd, out)) {
    return 1;
  }
  return hijri__kind_global_rule(entry, gy, gm, gd, out);
}

/* ---- Authority registry ------------------------------------------------
 * Rows are positional and in HijriAuthority order, because the C++17 build
 * of this file cannot use array designators. tests/test_hijri.c asserts
 * every field of every row, so a row out of order fails there. */
static const HijriAuthorityEntry hijri__authority_table[HIJRI_AUTHORITY_COUNT] = {
    {"Kemenag RI, Indonesia", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_MABIMS_2021, {5.8926, 95.3238, 10.0, "Sabang"},
     {2022, 4, 3}, {0, 0, 0},
     HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 33, 37},
    {"JAKIM, Malaysia", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_MABIMS_2021, {3.1390, 101.6869, 56.0, "Kuala Lumpur"},
     {2021, 11, 25}, {0, 0, 0},
     HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 37, 37},
    {"MUIS, Singapore", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_MABIMS_2021, {1.3521, 103.8198, 15.0, "Singapore"},
     {2022, 5, 2}, {0, 0, 0},
     HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 27, 27},
    /* rule_from is this entry's first validated month start. The criterion
     * governed Brunei earlier than that, and no primary source for when was
     * found.
     *
     * The reference point is Kuala Lumpur, not Bandar Seri Begawan, and it
     * was chosen to match the published calendar. Brunei's Taqwim states it
     * follows the regional MABIMS calendar and does not say where that is
     * computed. Against its 27 month starts the predicate at Bandar Seri
     * Begawan misses 2025-09-23 on elongation, and against the 37 starts the
     * three states publish in common it misses 2024-10-04 as well. Kuala
     * Lumpur and Singapore miss none, and Kuala Lumpur is the further west.
     * See docs/research/2026-10-16-mabims-full-calendars.md. */
    {"KHEU, Brunei Darussalam", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_MABIMS_2021,
     {3.1390, 101.6869, 56.0, "Kuala Lumpur"},
     {2024, 3, 12}, {0, 0, 0},
     HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 27, 27},
    {"Umm al-Qura, Saudi Arabia", HIJRI_BASIS_PUBLISHED_TABLE,
     HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
     {21.4225, 39.8262, 240.0, "Mecca"},
     {1882, 11, 12}, {2174, 11, 25},
     HIJRI_VALIDATION_PUBLISHED_TABLE, 198, 198},
    /* rule_from is open because no source in this repository states when
     * wujudul hilal began to govern. Validation covers 1443 to 1446 H only. */
    {"Muhammadiyah, wujudul hilal", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_WUJUDUL_HILAL,
     {-(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0, 90.0, "Yogyakarta"},
     {0, 0, 0}, {2025, 6, 25},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 12, 12},
    /* The 2016 Istanbul global rule, computed by hijri__kind_global_rule
     * with the rule's 5 and 8 degree thresholds as the predicate. Ankara is
     * Diyanet's seat, and the conversion does not read it. rule_from is the
     * first start of the published calendar the rule was checked against,
     * and no source for an earlier date was found. */
    {"Diyanet, Turkey", HIJRI_BASIS_GLOBAL_RULE,
     HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8,
     {39.9334, 32.8597, 938.0, "Ankara"},
     {2021, 1, 14}, {0, 0, 0},
     HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 184, 186},
    /* rule_from is the first day of the published table. The counts are the
     * table against the months Muhammadiyah prints. How often the rule alone
     * agrees is pinned in test_khgt_published_calendar. Yogyakarta is the
     * Wujudul Hilal row's point, and the conversion does not read it. */
    {"Muhammadiyah, KHGT", HIJRI_BASIS_PUBLISHED_TABLE,
     HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8,
     {-(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0, 90.0, "Yogyakarta"},
     {2025, 6, 26}, {0, 0, 0},
     HIJRI_VALIDATION_PUBLISHED_TABLE, 552, 552},
    /* rule_from is this entry's first validated month start, Ramadan 1436.
     * The predicate is fatwa 12825 without its 15 h 40 min age condition,
     * which Dar al-Ifta's announcements show it does not apply. Against its
     * announced starts the rule gives the announced day on 80, starts 13 a
     * day early and 1 a day late. The full fatwa condition stays callable as
     * HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA. See
     * docs/research/2026-11-18-egypt-dar-al-ifta.md. */
    {"Dar al-Ifta, Egypt", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
     {30.0444, 31.2357, 23.0, "Cairo"},
     {2015, 6, 18}, {0, 0, 0},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 93, 94},
    /* The rule is Yallop's zone test at Islamabad, zone A or B. Pakistan's
     * Central Ruet-e-Hilal Committee decides by sighting. The rule gives the
     * announced day on 33 of the 36 starts and none a day early. See
     * docs/research/2026-12-10-pakistan-bangladesh-yallop.md. */
    {"Ruet-e-Hilal, Pakistan", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_YALLOP_A_OR_B,
     {33.6844, 73.0479, 540.0, "Islamabad"},
     {2015, 6, 19}, {0, 0, 0},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 33, 36},
    /* The rule is Yallop's zone test at Dhaka, zone A. Bangladesh's National
     * Moon Sighting Committee decides by sighting. The rule gives the
     * announced day on 35 of the 36 starts and starts 1 a day early. See
     * docs/research/2026-12-10-pakistan-bangladesh-yallop.md. */
    {"Moon Sighting Committee, Bangladesh", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_YALLOP_A,
     {23.8103, 90.4125, 4.0, "Dhaka"},
     {2015, 6, 19}, {0, 0, 0},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 36, 36},
    /* The rule is Yallop's zone test at Agadir, zone A or B, the westernmost
     * major city. The Ministry of Habous and Islamic Affairs decides by
     * sighting. The rule gives the announced day on 34 of the 36 starts, is a
     * day early on 1 and a day late on 1. See
     * docs/research/2026-12-10-round3-countries.md. */
    {"Ministry of Habous, Morocco", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_YALLOP_A_OR_B,
     {30.4278, -9.5981, 74.0, "Agadir"},
     {2015, 6, 18}, {0, 0, 0},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 35, 36},
    /* The rule gives the announced day on 17 of the 18 starts and is a day
     * early on 2015-07-18. Ghana publishes no numeric condition, so the rule
     * is the library's choice. See
     * docs/research/2026-12-11-round7-countries.md. */
    {"National Chief Imam, Ghana", HIJRI_BASIS_LOCAL_PREDICATE,
     HIJRI_PREDICATE_MABIMS_2021,
     {5.6037, -0.1870, 61.0, "Accra"},
     {2015, 7, 18}, {0, 0, 0},
     HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 18, 18},
};

/* Each authority's kind, positional in HijriAuthority order like the table
 * above. tests/test_hijri.c asserts every row. */
static const hijri__authority_convert_fn
    hijri__authority_kind[HIJRI_AUTHORITY_COUNT] = {
        hijri__kind_local_predicate, /* KEMENAG */
        hijri__kind_local_predicate, /* JAKIM */
        hijri__kind_local_predicate, /* MUIS */
        hijri__kind_local_predicate, /* BRUNEI_KHEU */
        hijri__kind_umm_al_qura,     /* UMM_AL_QURA */
        hijri__kind_local_predicate, /* MUHAMMADIYAH_WUJUDUL_HILAL */
        hijri__kind_global_rule,     /* DIYANET */
        hijri__kind_khgt,            /* MUHAMMADIYAH_KHGT */
        hijri__kind_local_predicate, /* EGYPT_DAR_AL_IFTA */
        hijri__kind_local_predicate, /* PAKISTAN_RUET_E_HILAL */
        hijri__kind_local_predicate, /* BANGLADESH_MOON_SIGHTING */
        hijri__kind_local_predicate, /* MOROCCO_HABOUS */
        hijri__kind_local_predicate, /* GHANA_CHIEF_IMAM */
};

HIJRIDEF const HijriAuthorityEntry *hijri_authority_get(HijriAuthority authority) {
  int index = (int)authority;
  if (index < 0 || index >= (int)HIJRI_AUTHORITY_COUNT) {
    return 0;
  }
  return &hijri__authority_table[index];
}

static double hijri__gregorian_date_jd(HijriGregorianDate date) {
  return floor(hijri_jd_from_gregorian(date.year, date.month, (double)date.day));
}

HIJRIDEF HijriAuthorityStatus
hijri_authority_from_gregorian(HijriAuthority authority, int gy, int gm,
                               int gd, HijriDate *out) {
  const HijriAuthorityEntry *entry = hijri_authority_get(authority);
  HijriDate date;
  double target_jd;
  int ok;

  if (!entry) {
    return HIJRI_AUTHORITY_UNRESOLVED;
  }
  ok = hijri__authority_kind[authority](entry, gy, gm, gd, &date);
  if (!ok) {
    return HIJRI_AUTHORITY_UNRESOLVED;
  }
  *out = date;

  target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  if (entry->rule_from.year != 0 &&
      target_jd < hijri__gregorian_date_jd(entry->rule_from)) {
    return HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD;
  }
  if (entry->rule_until.year != 0 &&
      target_jd > hijri__gregorian_date_jd(entry->rule_until)) {
    return HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD;
  }
  return HIJRI_AUTHORITY_IN_RULE_PERIOD;
}

/* ---- Announced month starts ------------------------------------------- */

static double hijri__announced_jd(const HijriAnnouncedStart *a) {
  return hijri__gregorian_date_jd(a->start);
}

static long hijri__hijri_month_index(int year, int month) {
  return (long)year * 12L + (long)(month - 1);
}

static int hijri__gregorian_date_valid(HijriGregorianDate date) {
  int y, m;
  double day_frac;
  if (date.month < 1 || date.month > 12 || date.day < 1 || date.day > 31) {
    return 0;
  }
  hijri_gregorian_from_jd(hijri__gregorian_date_jd(date) + 0.5, &y, &m,
                          &day_frac);
  return y == date.year && m == date.month && (int)floor(day_frac) == date.day;
}

/* The registry's answer for the civil day whose floor(JD) is jd_floor. */
static HijriAuthorityStatus hijri__authority_on_jd(HijriAuthority authority,
                                                   double jd_floor,
                                                   HijriDate *out) {
  int y, m;
  double day_frac;
  hijri_gregorian_from_jd(jd_floor + 0.5, &y, &m, &day_frac);
  return hijri_authority_from_gregorian(authority, y, m, (int)floor(day_frac),
                                        out);
}

/* Whether an entry names the Hijri month the calculation places within two
 * days of its date: the computed start of that month lies in
 * [start - 2, start + 2]. A wrong month label passes the gap checks, because
 * they only relate entries to each other, and it would shift every date the
 * entry reaches by a month. Two days is a chosen bound: the rulings in this
 * repository's fixtures sit at most one day from the calculation. Returns 1
 * when it does, 0 when it does not, and -1 when the registry cannot say. */
static int hijri__announced_label_ok(HijriAuthority authority,
                                     const HijriAnnouncedStart *a) {
  HijriDate after, before;
  double jd = hijri__announced_jd(a);
  long index = hijri__hijri_month_index(a->hijri_year, a->hijri_month);
  if (hijri__authority_on_jd(authority, jd + 2.0, &after) ==
          HIJRI_AUTHORITY_UNRESOLVED ||
      hijri__authority_on_jd(authority, jd - 3.0, &before) ==
          HIJRI_AUTHORITY_UNRESOLVED) {
    return -1;
  }
  return hijri__hijri_month_index(after.year, after.month) == index &&
         hijri__hijri_month_index(before.year, before.month) == index - 1;
}

/* Holds the start of month `index` to the days that let every month from it
 * up to the entry `next` run 29 or 30 days: with j months to go, between
 * next - 30j and next - 29j. Sets *moved when it changes the start. Holding
 * every month this way keeps each one 29 or 30 days long, as long as the
 * starts it is given are 29 or 30 days apart. */
static double hijri__announced_window(double start, long index,
                                      const HijriAnnouncedStart *next,
                                      int *moved) {
  double months = (double)(hijri__hijri_month_index(next->hijri_year,
                                                    next->hijri_month) -
                           index);
  double lo = hijri__announced_jd(next) - 30.0 * months;
  double hi = hijri__announced_jd(next) - 29.0 * months;
  if (start < lo) {
    *moved = 1;
    return lo;
  }
  if (start > hi) {
    *moved = 1;
    return hi;
  }
  return start;
}

/* The registry's start of the month that holds the day jd. */
static int hijri__registry_month_start(HijriAuthority authority, double jd,
                                       double *start) {
  HijriDate date;
  if (hijri__authority_on_jd(authority, jd, &date) ==
      HIJRI_AUTHORITY_UNRESOLVED) {
    return 0;
  }
  *start = jd - (double)(date.day - 1);
  return 1;
}

static void hijri__announced_set(HijriDate *out, long index, double day) {
  out->year = (int)hijri__floor_div(index, 12);
  out->month = (int)(index - hijri__floor_div(index, 12) * 12) + 1;
  out->day = (int)day + 1;
}

/* The registry's answer for target_jd, got with status, held to the window
 * of the next entry. fixed_index and fixed_start name the latest month whose
 * start the walk already settled, when has_fixed is set. The entry's label
 * check places the computed start of its month within two days of it, so
 * no start moves by a month and the answer is month c, c - 1 or c + 1. */
static HijriAnnouncedStatus hijri__announced_before_next(
    HijriAuthority authority, const HijriAnnouncedStart *next, int has_fixed,
    long fixed_index, double fixed_start, double target_jd, HijriDate got,
    HijriAuthorityStatus status, HijriDate *out) {
  long c = hijri__hijri_month_index(got.year, got.month);
  long next_index = hijri__hijri_month_index(next->hijri_year,
                                             next->hijri_month);
  double computed = target_jd - (double)(got.day - 1);
  int moved = 0, unused = 0;
  double start = hijri__announced_window(computed, c, next, &moved);

  if (target_jd < start) {
    double prev;
    if (has_fixed && fixed_index == c - 1) {
      prev = fixed_start;
    } else if (!hijri__registry_month_start(authority, computed - 1.0,
                                            &prev)) {
      return HIJRI_ANNOUNCED_UNRESOLVED;
    }
    prev = hijri__announced_window(prev, c - 1, next, &unused);
    hijri__announced_set(out, c - 1, target_jd - prev);
    return HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT;
  }
  if (c + 1 < next_index) {
    double after;
    if (!hijri__registry_month_start(authority, computed + 30.0, &after)) {
      return HIJRI_ANNOUNCED_UNRESOLVED;
    }
    after = hijri__announced_window(after, c + 1, next, &unused);
    if (target_jd >= after) {
      hijri__announced_set(out, c + 1, target_jd - after);
      return HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT;
    }
  }
  if (moved) {
    hijri__announced_set(out, c, target_jd - start);
    return HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT;
  }
  *out = got;
  return (HijriAnnouncedStatus)status;
}

HIJRIDEF HijriAnnouncedStatus hijri_authority_from_gregorian_announced(
    HijriAuthority authority, const HijriAnnouncedStart *starts, int count,
    int gy, int gm, int gd, HijriDate *out) {
  double target_jd = floor(hijri_jd_from_gregorian(gy, gm, (double)gd));
  double cur_start;
  long cur_index;
  int index, last = -1;
  HijriDate got;
  HijriAuthorityStatus status;

  for (index = 0; index < count; index++) {
    const HijriAnnouncedStart *a = &starts[index];
    if (a->hijri_month < 1 || a->hijri_month > 12 ||
        !hijri__gregorian_date_valid(a->start)) {
      return HIJRI_ANNOUNCED_INVALID_LIST;
    }
    if (index > 0) {
      const HijriAnnouncedStart *p = &starts[index - 1];
      double gap = hijri__announced_jd(a) - hijri__announced_jd(p);
      long months = hijri__hijri_month_index(a->hijri_year, a->hijri_month) -
                    hijri__hijri_month_index(p->hijri_year, p->hijri_month);
      if (months < 1 || gap < 29.0 * (double)months ||
          gap > 30.0 * (double)months) {
        return HIJRI_ANNOUNCED_INVALID_LIST;
      }
    }
    if (hijri__announced_jd(a) <= target_jd) {
      last = index;
    }
  }

  if (last < 0) {
    int label;
    status = hijri_authority_from_gregorian(authority, gy, gm, gd, &got);
    if (status == HIJRI_AUTHORITY_UNRESOLVED) {
      return HIJRI_ANNOUNCED_UNRESOLVED;
    }
    if (count == 0) {
      *out = got;
      return (HijriAnnouncedStatus)status;
    }
    label = hijri__announced_label_ok(authority, &starts[0]);
    if (label < 0) {
      return HIJRI_ANNOUNCED_UNRESOLVED;
    }
    if (!label) {
      return HIJRI_ANNOUNCED_INVALID_LIST;
    }
    return hijri__announced_before_next(authority, &starts[0], 0, 0, 0.0,
                                        target_jd, got, status, out);
  }
  if (!hijri_authority_get(authority)) {
    return HIJRI_ANNOUNCED_UNRESOLVED;
  }

  /* The entry in effect must name the right Hijri month. The gaps tie every
   * other entry's label to this one, so checking it checks them all. */
  {
    int label = hijri__announced_label_ok(authority, &starts[last]);
    if (label < 0) {
      return HIJRI_ANNOUNCED_UNRESOLVED;
    }
    if (!label) {
      return HIJRI_ANNOUNCED_INVALID_LIST;
    }
  }

  /* Every entry after `last` starts after the target, so the only one the
   * walk can meet is starts[last + 1], and only as the start that ends it. */
  cur_start = hijri__announced_jd(&starts[last]);
  cur_index = hijri__hijri_month_index(starts[last].hijri_year,
                                       starts[last].hijri_month);
  for (;;) {
    long next_index = cur_index + 1;
    double next_start;
    int from_list = 0, clamped = 0;

    if (last + 1 < count &&
        hijri__hijri_month_index(starts[last + 1].hijri_year,
                                 starts[last + 1].hijri_month) == next_index) {
      next_start = hijri__announced_jd(&starts[last + 1]);
      from_list = 1;
    } else {
      /* The computed start of the month that holds the day 30 days in. A
       * day number above 15 there means the computed month has not begun
       * yet, so it starts more than 30 days in. */
      HijriDate probe;
      if (hijri__authority_on_jd(authority, cur_start + 30.0, &probe) ==
          HIJRI_AUTHORITY_UNRESOLVED) {
        return HIJRI_ANNOUNCED_UNRESOLVED;
      }
      next_start = probe.day <= 15 ? cur_start + 30.0 - (double)(probe.day - 1)
                                   : cur_start + 31.0;
      if (next_start < cur_start + 29.0) {
        next_start = cur_start + 29.0;
        clamped = 1;
      } else if (next_start > cur_start + 30.0) {
        next_start = cur_start + 30.0;
        clamped = 1;
      }
      if (last + 1 < count) {
        next_start = hijri__announced_window(next_start, next_index,
                                             &starts[last + 1], &clamped);
      }
    }

    if (target_jd < next_start) {
      hijri__announced_set(out, cur_index, target_jd - cur_start);
      return HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT;
    }

    if (!from_list && !clamped) {
      HijriDate at;
      if (hijri__authority_on_jd(authority, next_start, &at) ==
          HIJRI_AUTHORITY_UNRESOLVED) {
        return HIJRI_ANNOUNCED_UNRESOLVED;
      }
      if (at.day == 1 &&
          hijri__hijri_month_index(at.year, at.month) == next_index) {
        status = hijri_authority_from_gregorian(authority, gy, gm, gd, &got);
        if (status == HIJRI_AUTHORITY_UNRESOLVED) {
          return HIJRI_ANNOUNCED_UNRESOLVED;
        }
        if (last + 1 < count) {
          return hijri__announced_before_next(authority, &starts[last + 1], 1,
                                              cur_index, cur_start, target_jd,
                                              got, status, out);
        }
        *out = got;
        return (HijriAnnouncedStatus)status;
      }
    }
    cur_start = next_start;
    cur_index = next_index;
  }
}

#endif /* HIJRI_IMPLEMENTATION */
