# libmuslim

Single-header C libraries for Muslim applications, in the stb style. Copy a header into your project, define its `*_IMPLEMENTATION` macro in one source file, and build. C11 and C++17, no build system, no package manager.

Full documentation is at [muslimtify.org](https://www.muslimtify.org/docs/category/c).

| Header | Version | Provides | Depends on |
|---|---|---|---|
| [`prayertimes.h`](prayertimes.h) | `v0.2.5` | Prayer times, 21 calculation methods | `<math.h>` |
| [`hijri.h`](hijri.h) | `v0.11.0` | Hijri calendar, crescent visibility models | `<math.h>` |
| [`timezone.h`](timezone.h) | `v0.1.2` | IANA zone name → UTC offset, DST applied | OS timezone database |

`prayertimes.h` and `hijri.h` have no dependencies besides `<math.h>`. `timezone.h` is optional and is the only header that reads the OS.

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

Each method sets a Fajr angle, an Isha angle or fixed interval, a Maghrib offset, an Asr shadow factor (1 = Shafi'i, 2 = Hanafi), and an ihtiyat precautionary margin. Kemenag is the default.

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

To loop over a date range without `struct tm` or `mktime`, use the `mt_days_from_civil` and `mt_civil_from_days` helpers:

```c
for (long s = mt_days_from_civil(2026, 7, 1); s <= mt_days_from_civil(2026, 7, 31); s++) {
    int y, m, d;
    mt_civil_from_days(s, &y, &m, &d);
    struct PrayerTimes t = calculate_prayer_times(y, m, d, lat, lon, tz, params);
}
```

Times agree with published timetables to within 1 or 2 minutes, depending on the method. See [`docs/KEMENAG_METHOD.md`](docs/KEMENAG_METHOD.md) for the mathematics.

## hijri.h

The API has three layers:

- `HijriEveningParameters`: the astronomical quantities for one evening at one place, such as sunset, moonset, conjunction, altitudes, elongation, Moon age and lag.
- `HijriLocalPredicate`: one visibility condition, such as MABIMS 2021, tested at one place.
- Authority entries: a named calendar, such as Kemenag or Umm al-Qura, that converts a Gregorian date to a Hijri date.

```c
HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
HijriDate date;
hijri_from_gregorian_with_local_predicate(
    2026, 7, 27, &jakarta, HIJRI_PREDICATE_MABIMS_2021, &date);

hijri_umm_al_qura_from_gregorian(2026, 7, 27, &date);   // Mecca-based, takes no location
```

A predicate at one place is not an authority's decision. Real authorities also weigh sighting reports and issue rulings. `hijri_yallop_evaluate_evening()` and `hijri_odeh_evaluate_evening()` grade visibility into zones, and turning a zone into a date is up to you.

### Authority registry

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
| `HIJRI_AUTHORITY_GHANA_CHIEF_IMAM` | MABIMS 2021 | Accra | 18 of 18 announced starts, 1 early |

An entry computes the authority's rule at one reference point. "Checked against" is how often that matches the authority's real calendar, and the test suite enforces every count. When an authority announces a month that differs from the calculation, pass its announcements to `hijri_authority_from_gregorian_announced()`:

```c
/* 1 Ramadan 1446 as Kemenag announced it, a day before the calculation. */
static const HijriAnnouncedStart announced[] = {{{2025, 3, 1}, 1446, 9}};
HijriDate date;
HijriAnnouncedStatus status = hijri_authority_from_gregorian_announced(
    HIJRI_AUTHORITY_KEMENAG, announced, 1, 2025, 3, 1, &date);
/* status == HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT, date is 1446-09-01 */
```

### Which entry to use

| Country | Use |
|---|---|
| Indonesia | `HIJRI_AUTHORITY_KEMENAG` (government), or `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT` (Muhammadiyah) |
| Malaysia | `HIJRI_AUTHORITY_JAKIM` |
| Singapore | `HIJRI_AUTHORITY_MUIS` |
| Brunei | `HIJRI_AUTHORITY_BRUNEI_KHEU` |
| Saudi Arabia, UAE, Qatar, Kuwait, Bahrain, Nigeria, Iraq, Yemen, Chad, Lebanon, Palestine, Guinea, Maldives, Turkmenistan, Uganda, Cote d'Ivoire, Benin, France, USA | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Turkey, Algeria, Kazakhstan, Kyrgyzstan, Albania, Kosovo, Bosnia and Herzegovina, Russia, Germany | `HIJRI_AUTHORITY_DIYANET` |
| Uzbekistan | `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES` at Nukus |
| Ghana | `HIJRI_AUTHORITY_GHANA_CHIEF_IMAM` |
| Egypt | `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` |
| Pakistan | `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` |
| Bangladesh, India | `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` |
| Morocco, Thailand | `HIJRI_AUTHORITY_MOROCCO_HABOUS` |
| Oman, Jordan, Afghanistan, Sudan, Senegal, Somalia, Tunisia, Libya, Mauritania, Niger, Tajikistan, Burkina Faso, Gambia, Comoros, Kenya, Cameroon, Philippines, Sri Lanka | no calendar here fits well enough, pass announced starts |
| Syria, Mali, Sierra Leone, Djibouti, Ethiopia, Tanzania, UK | too few sourced dates to judge |

The scores behind each row, and how each country was measured, are in [`docs/HIJRI_AUTHORITIES.md`](docs/HIJRI_AUTHORITIES.md).

### Accuracy and threads

The Moon's position is within 0.0051° of JPL Horizons in longitude from 1900 to 2100. The Umm al-Qura table gives 198 of 198 official month starts from 2015 to 2030 exactly. Every public function is pure, safe to call from many threads at once, and gives the same result run to run on the same platform and compiler. Details, caveats and validation are in [`docs/HIJRI_AUTHORITIES.md`](docs/HIJRI_AUTHORITIES.md). Nothing here decides religious validity.

## timezone.h

`prayertimes.h` takes a fixed UTC offset and knows nothing about daylight saving time. For a DST date, pass the adjusted offset yourself, such as `1.0` for London in summer. `timezone.h` can look it up from the OS timezone database:

```c
#define MUSLIM_TIMEZONE_IMPLEMENTATION   // exactly one translation unit
#include "timezone.h"

char zone[64];
get_system_timezone(zone, sizeof zone);              // "Europe/London"
double tz = 0.0;
parse_timezone_offset(zone, time(NULL), &tz);        // DST applied
```

`parse_timezone_offset` returns `0` and writes the offset on success, or `-1` and leaves `*out` untouched on failure. It is thread-safe. On a platform without a timezone database, keep passing the offset yourself.

## Building and tests

Using a header needs no build system. The `Makefile` checks the library itself and needs GNU make (`gmake` on the BSDs):

```sh
make                              # everything below
make test                         # build all tests strict-C11 and run them
make cxx                          # compile every header as C++17
make baseline                     # regenerate the research CSV and compare
make check CC=clang CXX=clang++   # same checks, different toolchain
```

CI runs `make test cxx examples` with gcc and clang on Linux and macOS and with mingw-w64 gcc on Windows, and `make baseline` on Linux only. The baseline CSV is generated by the library and is not reference truth. Regenerate it with `make baseline-update` after changing the ephemeris or the predicates. Sources and fixture decisions are in [`docs/research/`](docs/research/).

## Versioning

Each header has its own semantic version, because you copy one file, not the set. Release tags are dates, `YYYY.MM.DD`, and make no compatibility claim. Use the release tag to pin a download and the header version to judge compatibility. The first release, `v0.1.0`, predates this scheme.

## Bindings

Each binding vendors the C headers and pins the ABI in its own tests.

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

- [`docs/KEMENAG_METHOD.md`](docs/KEMENAG_METHOD.md): prayer-time mathematics (Indonesian)
- [`docs/INTERNATIONAL_METHODS.md`](docs/INTERNATIONAL_METHODS.md): method parameters
- [`docs/HIJRI_CALCULATIONS.md`](docs/HIJRI_CALCULATIONS.md): Hijri calculations
- [`docs/HIJRI_AUTHORITIES.md`](docs/HIJRI_AUTHORITIES.md): Hijri accuracy, authority entries and the country map
- [`docs/METHOD_TOLERANCES.md`](docs/METHOD_TOLERANCES.md): accuracy expectations
- [`ROADMAP.md`](ROADMAP.md): what is planned and what is deliberately not
- [Understanding Islamic Prayer Time Calculations](https://medium.com/@rizkirakasiwi09/understanding-islamic-prayer-time-calculations-the-mathematics-behind-libmuslim-library-ee169e3e97c3)

## Contributing

A change to a calculation method must be checked against a source, and the source recorded. [`docs/research/hijri-2020-2025-sources.md`](docs/research/hijri-2020-2025-sources.md) shows the standard: a fixture is admitted only when its value and its conventions are unambiguous.

## License

Licensed under the [Apache License, Version 2.0](https://www.apache.org/licenses/LICENSE-2.0)
