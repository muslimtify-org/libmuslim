# libmuslim

An stb-style collection of single-header C libraries for Muslim applications.
Drop a header in, define its `*_IMPLEMENTATION` macro in one translation unit,
and you are done. C11 and C++17, no build system, no package manager.

**Documentation:** [muslimtify.org](https://www.muslimtify.org/docs/category/c)

| Header | Version | Provides | Depends on |
|---|---|---|---|
| [`prayertimes.h`](prayertimes.h) | `v0.2.4` | Prayer times, 21 calculation methods | `<math.h>` |
| [`hijri.h`](hijri.h) | `v0.10.0` | Hijri calendar, crescent visibility models | `<math.h>` |
| [`timezone.h`](timezone.h) | `v0.1.2` | IANA zone name → UTC offset, DST applied | OS timezone database |

`prayertimes.h` and `hijri.h` are independent and dependency-free.
`timezone.h` is optional and is the only header that touches the OS.

## Quick start

```c
#define PRAYERTIMES_IMPLEMENTATION
#include "prayertimes.h"

const MethodParams *params = method_params_get(CALC_KEMENAG);

struct PrayerTimes t = calculate_prayer_times(
    2025, 11, 21,        // date
    -6.2851291,          // latitude, negative = South
    106.9814968,         // longitude, positive = East
    7.0,                 // UTC offset in hours
    params);

char buf[16];
format_time_hm(t.fajr, buf, sizeof buf);
printf("Fajr: %s\n", buf);   // Fajr: 04:05
```

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 examples/prayertimes_example.c -lm -o example
```

## prayertimes.h

Each method sets a Fajr angle, an Isha angle or fixed interval, a Maghrib
offset, an Asr shadow factor (1 = Shafi'i, 2 = Hanafi), and an ihtiyat
precautionary margin. Kemenag is the default.

| Key | Method | Region |
|---|---|---|
| `mwl` | Muslim World League | Europe, Far East |
| `makkah` | Umm al-Qura, Makkah | Arabian Peninsula |
| `isna` | ISNA | North America |
| `egypt` | Egyptian General Authority | Africa, Middle East |
| `karachi` | Univ. Islamic Sciences, Karachi | Pakistan, India, Bangladesh |
| `turkey` | Diyanet | Turkey |
| `singapore` | MUIS | Singapore |
| `jakim` | JAKIM | Malaysia |
| `kemenag` | KEMENAG (default) | Indonesia |
| `france` | UOIF | France |
| `russia` | Spiritual Administration | Russia |
| `dubai` | GAIAE | UAE |
| `qatar` · `kuwait` · `jordan` · `gulf` | Ministries of Awqaf | Gulf states |
| `tunisia` · `algeria` · `morocco` | Ministries of Religious Affairs | Maghreb |
| `portugal` | Comunidade Islâmica de Lisboa | Portugal |
| `moonsighting` | Moonsighting Committee | Worldwide |

```c
const MethodParams *mwl = method_params_get(CALC_MWL);
CalcMethod m = method_from_string("isna");        // case-insensitive
```

Pass `CALC_CUSTOM` with your own angles for anything not listed.

To walk a date range without `struct tm` or `mktime`, and therefore without
local-time hazards, use the `static inline` day-number helpers:

```c
for (long s = mt_days_from_civil(2026, 7, 1); s <= mt_days_from_civil(2026, 7, 31); s++) {
    int y, m, d;
    mt_civil_from_days(s, &y, &m, &d);
    struct PrayerTimes t = calculate_prayer_times(y, m, d, lat, lon, tz, params);
}
```

Times are cross-checked against published timetables to within 1–2 minutes
depending on method. Those references are third-party calculators, not primary
authorities. See [`docs/KEMENAG_METHOD.md`](docs/KEMENAG_METHOD.md) for the
worked mathematics.

## hijri.h

The API is layered deliberately, and the layers mean different things:

- `HijriEveningParameters` — explicit astronomical quantities for one evening
  at one location: sunset, moonset, conjunction, altitudes, both geocentric and
  topocentric elongation, Moon age, lag.
- `HijriLocalPredicate` — one threshold condition at one observer location.
- Calendar functions — convert a Gregorian date to a Hijri date.

**A local predicate is not a national or global authority decision.** Real
authorities combine calculation with geographic aggregation, actual sighting
reports, and administrative rulings. Applications must add that themselves.

```c
HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
HijriDate date;
hijri_from_gregorian_with_local_predicate(
    2026, 7, 27, &jakarta, HIJRI_PREDICATE_MABIMS_2021, &date);

hijri_umm_al_qura_from_gregorian(2026, 7, 27, &date);   // Mecca-based, takes no location
```

Yallop and Odeh are graded visibility classifications, not calendar policies —
`hijri_yallop_evaluate_evening()` and `hijri_odeh_evaluate_evening()` return
best-time parameters, a score, and a zone. Turning a zone into a date is an
application policy you define.

**Accuracy.** The lunar position uses the full Meeus ch. 47 series. Measured
against 24 JPL Horizons epochs spanning 1900–2100: 0.0051° in longitude,
0.0006° in latitude, 41.9 km in distance. Nutation and aberration are not
applied, so these are geometric positions referred to the mean equinox of date.
Calendar conversion is measured separately against a different reference.
`hijri_umm_al_qura_from_gregorian()` reads the published Umm al-Qura table for
1300–1600 AH (1882–2174 CE) rather than reconstructing it astronomically: 198
of 198 official month starts over 2015–2030, exact. The ~600-byte table is
derived from the ICU/CLDR `islamic-umalqura` calendar, verified byte-identical
to ICU's own Unicode-licensed data, and corroborated by independently
documented Saudi dates for the modern era. One honest caveat: for years before
~1423 AH (2002) the table everyone ships is a retro-computation, and three of
five documented historical correspondences (1932, 1979, 1992) differ from it
by one day. Outside the table's range the astronomical reconstruction (92.4%
measured) takes over. The measurements, anchors, and why reconstruction is
capped — including months where the official table departs from its own
stated rule — are recorded in
[`docs/research/2026-08-01-umm-al-qura-oracle.md`](docs/research/2026-08-01-umm-al-qura-oracle.md).

Against Indonesia's official calendar (Kemenag, 37 month starts 2024–2026,
validated via seven independent government announcements), the MABIMS 2021
predicate at the westernmost point is never one day early and supports 33 of
37 official starts — measured, fixture-enforced, and deliberately not
claimed as exact reproduction: the official calendar includes months the
criterion alone does not produce. Details and the geocentric-elongation
convention finding are in
[`docs/research/2026-08-01-kemenag-reference.md`](docs/research/2026-08-01-kemenag-reference.md).

Against the published calendars of Malaysia, Singapore and Brunei, every month from 2024 to 2026 that each publishes, the same predicate supports every month start and is never one day early, fixture-enforced: JAKIM 37 starts, MUIS 27, Brunei's Taqwim 27. The three calendars agree on every month they share. Malaysia and Brunei are evaluated at Kuala Lumpur and Singapore at Singapore. Brunei uses Kuala Lumpur because its Taqwim follows the regional calendar, and Bandar Seri Begawan misses two months of that shared calendar, one of them in Brunei's own record. See [`docs/research/2026-10-16-mabims-full-calendars.md`](docs/research/2026-10-16-mabims-full-calendars.md).

Against Muhammadiyah's official calendar, the Wujudul Hilal predicate at
Yogyakarta reproduces all twelve Maklumat-announced month starts of 1443 to
1446 H, never early, matching every published wujud/belum-wujud verdict,
fixture-enforced. See
[`docs/research/2026-08-01-muhammadiyah-reference.md`](docs/research/2026-08-01-muhammadiyah-reference.md).

From 1447 H Muhammadiyah follows KHGT (Kalender Hijriah Global Tunggal,
Istanbul 2016), which the registry has as `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT`.
Wujudul Hilal reproduces the Muhammadiyah calendar through 1446 H and no
further. Selecting it for dates after that computes the criterion Muhammadiyah
used previously, not the one it uses now.

**Authority registry.** `hijri_authority_get()` returns a calculation profile for a named authority: which rule, at which reference point, for which dates, and what it was checked against. `hijri_authority_from_gregorian()` converts a date under that profile.

```c
HijriDate date;
HijriAuthorityStatus status = hijri_authority_from_gregorian(
    HIJRI_AUTHORITY_KEMENAG, 2026, 7, 27, &date);

if (status == HIJRI_AUTHORITY_IN_RULE_PERIOD) {
    /* date is filled, and the rule governed that day */
} else if (status == HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD) {
    /* date is filled, but the library has no source for the rule governing that day */
}
```

| Authority | Rule | Reference point | Checked against |
|---|---|---|---|
| `HIJRI_AUTHORITY_KEMENAG` | MABIMS 2021 | Sabang | 33 of 37 official calendar months |
| `HIJRI_AUTHORITY_JAKIM` | MABIMS 2021 | Kuala Lumpur | 37 of 37 official calendar months |
| `HIJRI_AUTHORITY_MUIS` | MABIMS 2021 | Singapore | 27 of 27 official calendar months |
| `HIJRI_AUTHORITY_BRUNEI_KHEU` | MABIMS 2021 | Kuala Lumpur | 27 of 27 official calendar months |
| `HIJRI_AUTHORITY_UMM_AL_QURA` | published table | none | 198 of 198 months |
| `HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL` | Wujudul Hilal | Yogyakarta | 12 of 12 announced starts, through 1446 H |
| `HIJRI_AUTHORITY_DIYANET` | global rule, 5° altitude and 8° elongation | none | 184 of 186 official calendar months |
| `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT` | published table 1447 to 1492 H, then a global rule with geocentric 5° altitude and 8° elongation | none | 552 of 552 published months from the table, 496 of 552 from the rule alone |
| `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` | conjunction before sunset and moonset after sunset | Cairo | 93 of 94 announced starts, 13 early |
| `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` | Yallop zone A or B | Islamabad | 33 of 36 announced starts, 0 early |
| `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` | Yallop zone A | Dhaka | 36 of 36 announced starts, 1 early |
| `HIJRI_AUTHORITY_MOROCCO_HABOUS` | Yallop zone A or B | Agadir | 35 of 36 announced starts, 1 early |

`HIJRI_AUTHORITY_DIYANET` computes the 2016 Istanbul rule Diyanet states in its own bulletin. Day D begins a month when the crescent reaches 5 degrees of altitude and 8 degrees of elongation somewhere on Earth with sunset before 00:00 UT of D, or on the Americas mainland provided the conjunction falls before dawn in Wellington. Checked against Diyanet's published calendar, every month start from 2021-01-14 to 2035-12-31 as printed on two Diyanet sites, it reproduces 184 of the 186. The rule has no end date. Because it searches the globe, a conversion costs about 9 ms. See [`docs/research/2026-10-25-diyanet-global-rule.md`](docs/research/2026-10-25-diyanet-global-rule.md) for the search and the score, and [`docs/research/2026-10-17-diyanet-calendar.md`](docs/research/2026-10-17-diyanet-calendar.md) for the published calendar.

`HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT` reads Muhammadiyah's published calendar from 2025-06-26 to 2070-02-11. Outside those dates it computes the rule the calendar states, the same search as Diyanet's with a geocentric altitude, at about 9 ms a conversion. Dates before 2025-06-26 return `HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD`. The rule alone reproduces 496 of the 552 published months, starting 51 a day late and 5 a day early, and why the calendar departs from its stated rule is not known, so treat a date past the table as about nine in ten. See [`docs/research/2026-11-03-khgt-calendar.md`](docs/research/2026-11-03-khgt-calendar.md).

`HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` computes `HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET` at Cairo: the conjunction falls before sunset and the Moon sets after the Sun. That is the part of Dar al-Ifta al-Misriyya's fatwa 12825 of 16 June 2016 its announcements bear out. Dar al-Ifta decides each month by sighting. Against the 94 month starts it announced from Ramadan 1436 to Jumada al-Akhira 1448, the entry gives the announced day on 80, starts 13 a day early and 1 a day late. The fatwa's full condition, which also needs 15 hours 40 minutes or more from the conjunction to moonset, is `HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA`. It gives the announced day on 60 and starts the other 34 a day late, because Dar al-Ifta has accepted sightings it rules out. Pass Dar al-Ifta's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-11-18-egypt-dar-al-ifta.md`](docs/research/2026-11-18-egypt-dar-al-ifta.md).

`HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` computes `HIJRI_PREDICATE_YALLOP_A_OR_B` at Islamabad: Yallop's q above -0.014, his zone A or B, a crescent visible in perfect conditions or better. Pakistan's Central Ruet-e-Hilal Committee decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 33 and starts the other 3 a day late, never early. Pass the committee's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](docs/research/2026-12-10-pakistan-bangladesh-yallop.md).

`HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` computes `HIJRI_PREDICATE_YALLOP_A` at Dhaka: Yallop's q above 0.216, his zone A, a crescent easily visible. Bangladesh's National Moon Sighting Committee decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 35 and starts 1 a day early. Pass the committee's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](docs/research/2026-12-10-pakistan-bangladesh-yallop.md).

`HIJRI_AUTHORITY_MOROCCO_HABOUS` computes `HIJRI_PREDICATE_YALLOP_A_OR_B` at Agadir: Yallop's q above -0.014, his zone A or B. Morocco's Ministry of Habous and Islamic Affairs decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 35 and starts 1 a day early, on 2025-05-29. Agadir is the westernmost major city and the round 3 note scored it 34 of 36 against 31 at Rabat. Chosen on each half of the starts and scored on the other, it held at 16 of 18 and 18 of 18, so both halves of the check chose it. Pass the Ministry's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-round3-countries.md`](docs/research/2026-12-10-round3-countries.md).

**Countries without their own entry.** Egypt, Pakistan, Bangladesh and Morocco, which have one, are listed for comparison. The seven rows after Bangladesh, and the Oman and Jordan rows, come from [`docs/research/2026-12-10-round3-countries.md`](docs/research/2026-12-10-round3-countries.md), which scored each against every calendar here. Ramadan, Shawwal and Dhu al-Hijjah starts from 1436 to 1447 H, as each country announced them, scored against the Umm al-Qura table and against the Saudi Supreme Court's rulings. A country uses `HIJRI_AUTHORITY_UMM_AL_QURA` when the table gives day 1 on at least 90% of its starts.

| Country | Umm al-Qura table | Saudi court | Best option | Use |
|---|---|---|---|---|
| UAE | 26 of 27 | 27 of 27 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Qatar | 24 of 25 | 25 of 25 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Kuwait | 18 of 19 | 19 of 19 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Bahrain | 12 of 13 | 13 of 13 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Oman | 16 of 32 | 18 of 32 | `HIJRI_PREDICATE_MABIMS_2021` at Muscat, 28 of 32 | no good fit |
| Jordan | 19 of 26 | 20 of 26 | `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES` at Amman, 21 of 26 | no good fit |
| Egypt | 30 of 36 | 33 of 36 | Umm al-Qura table | its own entry, `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA`, listed for comparison. The table and the entry tie on these three months, at 30 each |
| Nigeria | 32 of 35 | 35 of 35 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Iraq (Sunni Endowment) | 21 of 22 | 21 of 22 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Afghanistan | 12 of 16 | 12 of 16 | Umm al-Qura table, 12 of 16 | no good fit |
| Pakistan | 6 of 36 | 7 of 36 | `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL`, 33 of 36 | its own entry, `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` |
| Bangladesh | 0 of 36 | 0 of 36 | `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`, 35 of 36 | its own entry, `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` |
| Morocco | 13 of 36 | 16 of 36 | `HIJRI_PREDICATE_YALLOP_A_OR_B` at Agadir, 34 of 36 | its own entry, `HIJRI_AUTHORITY_MOROCCO_HABOUS` |
| Algeria | 31 of 36 | 34 of 36 | `HIJRI_AUTHORITY_DIYANET`, 33 of 36 | `HIJRI_AUTHORITY_DIYANET` |
| Sudan | 17 of 21 | 19 of 21 | Umm al-Qura table, 17 of 21 | no good fit |
| Yemen | 11 of 11 | 11 of 11 | Umm al-Qura table, 11 of 11 | insufficient record |
| Uzbekistan | 22 of 24 | 23 of 24 | `HIJRI_AUTHORITY_DIYANET`, 23 of 24 | `HIJRI_AUTHORITY_DIYANET`, candidate for an entry |
| Somalia | 5 of 7 | 5 of 7 | Umm al-Qura table, 5 of 7 | insufficient record |
| Senegal | 8 of 29 | 8 of 29 | `HIJRI_PREDICATE_YALLOP_A` at Dakar, 25 of 29 | no good fit |

The four Gulf states started every sourced month on the Saudi court's day. The table misses only the months where the court itself started a day after the table, 3 of its 36 here. For those months, and for any country above, pass the country's announced starts to `hijri_authority_from_gregorian_announced`. Most of these dates come from press reports of the announcement, since several official sites could not be fetched. See [`docs/research/2026-11-18-gulf-levant-saudi-alignment.md`](docs/research/2026-11-18-gulf-levant-saudi-alignment.md) for every date, its source and the scoring program.

Nigeria, Iraq, Afghanistan, Pakistan and Bangladesh decide by sighting, so they were also scored against every other calendar here: the Diyanet and KHGT rules, the Egypt entry, and each local predicate through `hijri_from_gregorian_with_local_predicate` at the capital and at the westernmost major city. "Best option" is the one that gives day 1 on the most of the country's starts, and it becomes the "Use" when it reaches the same 90% line. Nigeria and Iraq's Sunni Endowment follow the Saudi court closely enough for the table. Pakistan and Bangladesh start most months a day after Saudi Arabia, and Bangladesh every one sourced here, and no other calendar here reaches the 90% line for them. Yallop's visibility zones at the capital do, which is what their entries compute. See [`docs/research/2026-11-30-sighting-countries-alignment.md`](docs/research/2026-11-30-sighting-countries-alignment.md) and [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](docs/research/2026-12-10-pakistan-bangladesh-yallop.md).

An entry is a calculation profile, not the authority. The result is the rule computed at one point and chained month to month, and each authority can and does depart from it by ruling. The counts above are read from the entry itself, and the test suite recomputes them from the fixtures, so the table in the header cannot drift from the tests. Only authorities with a fixture have an entry. The sourced period for each rule is in [`docs/research/2026-10-10-authority-rule-periods.md`](docs/research/2026-10-10-authority-rule-periods.md), and why one reference point stands in for a territory is in [`docs/research/2026-10-10-region-aggregation-measured.md`](docs/research/2026-10-10-region-aggregation-measured.md).

**Announced month starts.** An authority rules on a month, and the ruling can differ from the calculation. `hijri_authority_from_gregorian_announced()` takes the caller's list of announced starts and applies it over the registry. A month an announcement moves keeps the month after it at 29 or 30 days, and once a month start agrees with the calculation again the registry's own answer is returned. The next announced start after a date holds the months before it the same way, so the day before an announced start is always the last day of the month before it, also for dates before every entry.

```c
/* 1 Ramadan 1446 as Kemenag announced it, a day before the calculation. */
static const HijriAnnouncedStart announced[] = {{{2025, 3, 1}, 1446, 9}};
HijriDate date;
HijriAnnouncedStatus status = hijri_authority_from_gregorian_announced(
    HIJRI_AUTHORITY_KEMENAG, announced, 1, 2025, 3, 1, &date);
/* status == HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT, date is 1446-09-01 */
```

The header ships no announcements and never judges one. The caller decides where announcements come from and whether to trust them. A list out of date order, with two entries whose gap cannot fit 29 or 30 days a month, or whose entry in effect or next entry names a Hijri month the calculation does not place within two days of its date, is rejected with `HIJRI_ANNOUNCED_INVALID_LIST`. Against the official Kemenag calendar from Rajab 1445 to Rajab 1448, the seven starts the government announced bring the days the registry gets wrong from 90 to 30. The 30 left are the two Rajab months, which nobody announced.

A calculated result is still not an observation, and nothing here decides
religious validity.

**Numerical uncertainty and policy.** `hijri_predicate_margins()` reports how
far each term of a predicate sits from its own threshold, in that term's own
units, and nothing else. It does not combine terms, convert between units, or
label a margin as near, so it cannot change a decision. Whether a margin is
small enough to be unsafe is left to the application, and whether a term
sitting at exactly its threshold passes is a convention the criterion states,
not a measurement, which is why `HijriDecisionTermMargin` reports `strict`
per term. The error bars a margin should be read against are the ones
documented in `hijri.h` itself, under NUMERICAL UNCERTAINTY AND POLICY and
ACCURACY CAVEAT, and are not repeated here since duplicated figures are how
this file's past accuracy mistakes happened. That section also records that
the solar longitude residual is biased rather than symmetric, so a margin
should be weighed against the relevant side of that range, not against a
symmetric tolerance.

**Thread safety and determinism.** Every public function in `hijri.h` is a
pure function of its arguments, keeps no state between calls, and is safe to
call from any number of threads at once. Results are bit-identical run to
run on the same platform, same compiler, and same flags, which is exactly
what `make baseline` checks on every run. Measured between glibc 2.44 and
musl 1.2.6 on x86-64, the baseline CSV is byte-identical and Julian Day
instants never differ across a 336-row sweep, though angular quantities
occasionally differ by 1 to 2 units in the last place. Other platforms and
architectures are not measured. This determinism claim is specific to
`hijri.h`, see `hijri.h` itself for the full contract.

## timezone.h

> `prayertimes.h` takes a fixed numeric UTC offset and has no notion of zones or
> DST — deliberately, since DST is a political rule rather than an astronomical
> one. **For a DST-active date you must pass the adjusted offset yourself**
> (`1.0` for London in summer, `0.0` in winter).

`timezone.h` will resolve it for you from the host OS timezone database:

```c
#define MUSLIM_TIMEZONE_IMPLEMENTATION   // exactly one translation unit
#include "timezone.h"

char zone[64];
get_system_timezone(zone, sizeof zone);              // "Europe/London"
double tz = 0.0;
parse_timezone_offset(zone, time(NULL), &tz);        // DST applied
```

`parse_timezone_offset` returns `0` on success with the offset written to
`*out`, or `-1` on failure (unresolvable zone, or a NULL argument), in which
case `*out` is left untouched — check the return value before trusting `tz`.
It touches no global timezone state, so it is safe to call from multiple
threads at once.

On a platform without a timezone database, keep supplying the offset yourself.

## Building and tests

Using the library needs no build system — drop the header in. The `Makefile` is
for checking the library itself, and needs **GNU make** (`gmake` on the BSDs):

```sh
make                              # everything below
make test                         # build all tests strict-C11 and run them
make cxx                          # compile every header as C++17
make baseline                     # regenerate the research CSV and compare
make check CC=clang CXX=clang++   # same checks, different toolchain
```

CI runs `make test cxx examples` on Linux and macOS with gcc and clang on every
push and pull request, and `make baseline` on Linux only — the CSV prints Julian
Days to nine decimals and libm rounding differs between platforms, so a
byte-exact comparison is reproducible per-platform rather than universally.

Each target enforces something the project asserts and which was previously
checked only by remembering to run a command — `prayertimes.h` once shipped
broken under its own documented build line because nobody ran it, and the first
CI run caught a macOS/glibc difference no local check could have.

`tests/test_ephemeris_oracle.c` validates the lunar series against a vendored JPL
Horizons fixture, Meeus's own printed worked example, and published ΔT values.
`tests/test_hijri.c` covers calendar arithmetic, predicate thresholds, and a
longitude sweep asserting each observer's own local evening is used.

The research baseline is a generated artifact, committed so changes to it are
visible in review. Any change to the ephemeris, the predicates, or the evening
calculation moves it, and `make baseline` fails until it is regenerated with
`make baseline-update`. **No value in that CSV is reference truth**: it is
produced by the library it is used to check, and its nine-decimal Julian Days
imply precision the underlying accuracy does not support.

Sources, conventions, and fixture admission decisions are recorded in
[`docs/research/`](docs/research/).

## Versioning

**The release tag and the header versions are different numbers on purpose.**
If you downloaded `2026.08.18` and opened `prayertimes.h` to find `v0.1.1`,
nothing is wrong.

| | Looks like | Answers |
|---|---|---|
| Release tag | `2026.08.18` | When this snapshot was cut |
| Header version | `v0.1.1` | Whether this header is compatible with the one you already have |

The headers are independent libraries that happen to share a repository. You
vendor one file, not the set, so each carries its own semantic version and they
move at their own pace. A header that did not change does not get a new number,
which is why the three above are not all equal.

That leaves nothing sensible for a single repository-wide semantic version to
mean. It would have to describe three libraries at once, so it could not tell
you anything reliable about the one you actually copied. Release tags are
therefore calendar dates, `YYYY.MM.DD`, which make no compatibility claim at
all. Every release lists the version of each header it contains.

Use the release tag to pin a download. Use the header version to reason about
compatibility.

The first release, `v0.1.0`, predates this scheme and keeps its name.

## Bindings

Language bindings maintained alongside this repository. Each vendors the C
headers directly and pins the ABI in its own test suite, so a changed struct or
signature fails there rather than diverging silently.

| Language | Repository | Vendors |
|---|---|---|
| Rust | [libmuslim-rs](https://github.com/muslimtify-org/libmuslim-rs) | `prayertimes.h`, `timezone.h` |
| Dart | [libmuslim-dart](https://github.com/muslimtify-org/libmuslim-dart) | `prayertimes.h` |
| Kotlin (Android) | [libmuslim-kt](https://github.com/muslimtify-org/libmuslim-kt) | `prayertimes.h` |

## Built with libmuslim

| Project | What it is |
|---|---|
| [muslimtify](https://github.com/muslimtify-org/muslimtify) | Prayer time CLI and notification daemon for Linux and Windows |

## Documentation

- [`docs/KEMENAG_METHOD.md`](docs/KEMENAG_METHOD.md) — prayer-time mathematics (Indonesian)
- [`docs/INTERNATIONAL_METHODS.md`](docs/INTERNATIONAL_METHODS.md) — method parameters
- [`docs/HIJRI_CALCULATIONS.md`](docs/HIJRI_CALCULATIONS.md) — Hijri calculations
- [`docs/METHOD_TOLERANCES.md`](docs/METHOD_TOLERANCES.md) — accuracy expectations
- [`ROADMAP.md`](ROADMAP.md) — what is planned and what is deliberately not
- [Understanding Islamic Prayer Time Calculations](https://medium.com/@rizkirakasiwi09/understanding-islamic-prayer-time-calculations-the-mathematics-behind-libmuslim-library-ee169e3e97c3)

## Contributing

Changes to calculation methods must be verified against a source, and the
source recorded. `docs/research/hijri-2020-2025-sources.md` shows the standard:
a fixture is admitted only when its value *and its conventions* are
unambiguous, and an unknown convention is recorded as a gap rather than guessed.

## License

Licensed under the [Apache License, Version 2.0](https://www.apache.org/licenses/LICENSE-2.0)
