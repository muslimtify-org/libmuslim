#define HIJRI_IMPLEMENTATION
#include "../hijri.h"

#include <math.h>
#include <stdio.h>

static int checks;
static int failures;

static void check_int(const char *name, int actual, int expected) {
  checks++;
  if (actual != expected) {
    failures++;
    printf("FAIL exact/%s actual=%d expected=%d\n", name, actual, expected);
  }
}

/* The comparison must be the negated form, not the direct greater-than form.
 * fabs(NAN - expected) is NAN, and comparing NAN with tolerance using a
 * direct greater-than test is false, so that direct form counts a NAN
 * actual as a pass. Confirmed with a temporary assertion passing NAN as
 * actual, which produced:
 * FAIL exact/nan_probe actual=nan expected=8.000000000000 diff=nan tol=0.000000001000
 */
static void check_close(const char *name, double actual, double expected,
                        double tolerance) {
  double difference = fabs(actual - expected);
  checks++;
  if (!(difference <= tolerance)) {
    failures++;
    printf("FAIL exact/%s actual=%.12f expected=%.12f diff=%.12f tol=%.12f\n",
           name, actual, expected, difference, tolerance);
  }
}

static void check_date(const char *name, HijriDate actual, int year, int month,
                       int day) {
  checks++;
  if (actual.year != year || actual.month != month || actual.day != day) {
    failures++;
    printf("FAIL exact/%s actual=%04d-%02d-%02d expected=%04d-%02d-%02d\n",
           name, actual.year, actual.month, actual.day, year, month, day);
  }
}

static void check_true(const char *name, int condition) {
  checks++;
  if (!condition) {
    failures++;
    printf("FAIL synthetic/%s expected=true\n", name);
  }
}

static HijriEveningParameters parameters(double center_altitude,
                                          double upper_limb_altitude,
                                          double geocentric_elongation,
                                          double topocentric_elongation,
                                          double age, double lag,
                                          int conjunction_before,
                                          int moonset_after) {
  HijriEveningParameters value = {
      0.0, 0.0, 0.0, HIJRI_EVENT_OK, HIJRI_EVENT_OK, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0,              0,
      0.0, 0.0};
  value.sunset_status = HIJRI_EVENT_OK;
  value.moonset_status = HIJRI_EVENT_OK;
  value.moon_center_geometric_altitude_deg = center_altitude;
  value.moon_center_geocentric_altitude_deg = center_altitude;
  value.moon_upper_limb_apparent_altitude_deg = upper_limb_altitude;
  value.geocentric_elongation_deg = geocentric_elongation;
  value.topocentric_elongation_deg = topocentric_elongation;
  value.moon_age_hours = age;
  value.lag_time_minutes = lag;
  value.conjunction_before_sunset = conjunction_before;
  value.moonset_after_sunset = moonset_after;
  return value;
}

static HijriEveningParameters with_q(double q) {
  HijriEveningParameters value = parameters(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1, 1);
  value.yallop_q = q;
  return value;
}

static void test_julian_day(void) {
  int year;
  int month;
  double day;

  check_close("j2000", hijri_jd_from_gregorian(2000, 1, 1.5), 2451545.0,
              1e-9);
  check_close("unix_epoch", hijri_jd_from_gregorian(1970, 1, 1.0),
              2440587.5, 1e-9);
  check_close("gregorian_reform",
              hijri_jd_from_gregorian(1582, 10, 15.0), 2299160.5, 1e-9);

  hijri_gregorian_from_jd(2451545.0, &year, &month, &day);
  check_int("j2000_year", year, 2000);
  check_int("j2000_month", month, 1);
  check_close("j2000_day", day, 1.5, 1e-9);

  check_int("weekday_2000_01_01",
            hijri_jd_weekday(hijri_jd_from_gregorian(2000, 1, 1.0)), 6);
  check_close("centuries_j2000", hijri_julian_centuries(2451545.0), 0.0,
              1e-15);
}

static void test_tabular_calendar(void) {
  HijriDate epoch = {1, 1, 1};
  HijriDate last_common = {1, 12, 29};
  HijriDate first_second_year = {2, 1, 1};
  HijriDate leap_end = {2, 12, 30};

  check_close("tabular_epoch_jd", hijri_tabular_to_jd(epoch), 1948439.5,
              1e-9);
  check_date("tabular_epoch_inverse", hijri_tabular_from_jd(1948439.5), 1, 1,
             1);
  check_close("year_1_last_day", hijri_tabular_to_jd(last_common), 1948792.5,
              1e-9);
  check_close("year_2_first_day", hijri_tabular_to_jd(first_second_year),
              1948793.5, 1e-9);
  check_close("year_2_leap_end", hijri_tabular_to_jd(leap_end), 1949147.5,
              1e-9);
  check_date("year_3_first_day", hijri_tabular_from_jd(1949148.5), 3, 1, 1);

  {
    const HijriDate samples[] = {
        {1, 1, 1}, {2, 12, 30}, {30, 12, 29}, {1442, 9, 1}, {1500, 1, 1}};
    size_t index;
    for (index = 0; index < sizeof(samples) / sizeof(samples[0]); index++) {
      HijriDate result =
          hijri_tabular_from_jd(hijri_tabular_to_jd(samples[index]));
      char name[48];
      snprintf(name, sizeof(name), "tabular_roundtrip_%lu",
               (unsigned long)index);
      check_date(name, result, samples[index].year, samples[index].month,
                 samples[index].day);
    }
  }

  /* Mutation record: cycle constant 10631 -> 10630 at all three sites in
   * both converters (hijri_tabular_to_jd and hijri_tabular_from_jd), then
   * `make test`. Observed FAIL line, verbatim:
   * FAIL exact/tabular_negative_roundtrip_year_-480 actual=-479-01-01
   * expected=-480-12-29
   * (369 total failures were reported; this is the first.) Reverted after
   * recording. */

  /* Round-trip every day of Hijri years 1 through 9999 and every day of
   * years -999 through 0, proving the closed form equals the loop it
   * replaced. Negative years take a different code path in the original,
   * so they are covered explicitly here (the design-time cycle check only
   * covered years 1 to 2999). */
  {
    long total_days = 0;
    int year;

    for (year = 1; year <= 9999; year++) {
      int month;
      for (month = 1; month <= 12; month++) {
        int length = hijri__month_length(year, month);
        int day;
        for (day = 1; day <= length; day++) {
          HijriDate d;
          HijriDate result;
          d.year = year;
          d.month = month;
          d.day = day;
          result = hijri_tabular_from_jd(hijri_tabular_to_jd(d));
          total_days++;
          if (result.year != d.year || result.month != d.month ||
              result.day != d.day) {
            checks++;
            failures++;
            printf("FAIL exact/tabular_year_full_roundtrip_year_%d "
                   "actual=%04d-%02d-%02d expected=%04d-%02d-%02d\n",
                   year, result.year, result.month, result.day, d.year,
                   d.month, d.day);
          }
        }
      }
    }

    for (year = -999; year <= 0; year++) {
      int month;
      for (month = 1; month <= 12; month++) {
        int length = hijri__month_length(year, month);
        int day;
        for (day = 1; day <= length; day++) {
          HijriDate d;
          HijriDate result;
          d.year = year;
          d.month = month;
          d.day = day;
          result = hijri_tabular_from_jd(hijri_tabular_to_jd(d));
          total_days++;
          if (result.year != d.year || result.month != d.month ||
              result.day != d.day) {
            checks++;
            failures++;
            printf("FAIL exact/tabular_negative_roundtrip_year_%d "
                   "actual=%04d-%02d-%02d expected=%04d-%02d-%02d\n",
                   year, result.year, result.month, result.day, d.year,
                   d.month, d.day);
          }
        }
      }
    }

    check_true("tabular_roundtrip_nonempty", total_days >= 1);
    printf("tabular_roundtrip covered %ld days\n", total_days);
  }

  /* Mutation record: range guard in hijri_tabular_from_jd mutated to
   * `jd < HIJRI__TABULAR_MIN_JD || jd > HIJRI__TABULAR_MAX_JD`, which lets
   * NAN through (NAN compares false against every operand, so it fails
   * both disjuncts and reaches the undefined (long)floor(NAN)). The brief
   * for this task expects this mutation to hang rather than fail, with no
   * FAIL line to quote. Measured behavior differs: `timeout 20
   * ./build/tests/test_hijri` (gcc and clang, -O0 and -O2, all four
   * combinations) completed normally with exit status 0, not 124. It
   * printed:
   * FAIL exact/tabular_totality_nan actual=-383399864-02-02
   * expected=0000-00-00
   * The reason is structural: (long)floor(NAN) is undefined behavior, but
   * on this toolchain it produces a large, finite (if nonsensical) long
   * rather than a value that drives the recovery loop unboundedly. The
   * closed-form rewrite in this task computes the year in O(1) from
   * `cycles` and only loops at most 29 times regardless of how large or
   * malformed `days_elapsed` is, so even a UB cast result cannot reopen
   * the original unbounded loop; the guard's job here is to stop
   * nonsensical output for non-finite input, not to prevent a hang. This
   * is a stronger property than the brief assumed, not a weaker one, but
   * it does mean this step's evidence is a FAIL line and an exit status of
   * 0, not a timeout and exit status 124. Reverted after recording. */

  /* Totality: hijri_tabular_from_jd must return the {0,0,0} sentinel for
   * non-finite and grossly out-of-range input, never hang or invoke
   * undefined behaviour. NAN and the infinities are built through a
   * volatile double so -std=c11 -Wpedantic cannot fold them away. */
  {
    volatile double zero = 0.0;
    volatile double one = 1.0;
    double nan_v = zero / zero;
    double pos_inf = one / zero;
    double neg_inf = -one / zero;

    check_date("tabular_totality_nan", hijri_tabular_from_jd(nan_v), 0, 0, 0);
    check_date("tabular_totality_pos_inf", hijri_tabular_from_jd(pos_inf), 0,
               0, 0);
    check_date("tabular_totality_neg_inf", hijri_tabular_from_jd(neg_inf), 0,
               0, 0);
    check_date("tabular_totality_1e18", hijri_tabular_from_jd(1e18), 0, 0, 0);
    check_date("tabular_totality_neg_1e18", hijri_tabular_from_jd(-1e18), 0,
               0, 0);
  }

  /* hijri_tabular_date_valid checks the representable range, not the
   * tested one, so it must accept and reject on the shape of the date
   * itself, not on hard-coded years. */
  {
    int leap_year;
    HijriDate d;

    check_true("tabular_date_valid_month_zero",
               !hijri_tabular_date_valid((HijriDate){1, 0, 1}));
    check_true("tabular_date_valid_month_13",
               !hijri_tabular_date_valid((HijriDate){1, 13, 1}));
    check_true("tabular_date_valid_day_zero",
               !hijri_tabular_date_valid((HijriDate){1, 1, 0}));
    check_true("tabular_date_valid_day_30_of_29_day_month",
               !hijri_tabular_date_valid((HijriDate){1, 2, 30}));

    /* Year 1 is not a leap year (hijri__month_length(1, 12) == 29), so
     * find a nearby leap year by asking the helper rather than hard-coding
     * one, that way this case cannot silently stop being a leap year. */
    for (leap_year = 1; hijri__month_length(leap_year, 12) != 30;
         leap_year++)
      ;
    d.year = leap_year;
    d.month = 12;
    d.day = hijri__month_length(leap_year, 12);
    check_true("tabular_date_valid_leap_year_last_day",
               hijri_tabular_date_valid(d));
  }

  /* Mutation record: widened the month test in hijri_tabular_date_valid
   * from `date.month > 12` to `date.month > 13`, so month 13 is accepted,
   * then `make test`. Observed FAIL line, verbatim:
   * FAIL synthetic/tabular_date_valid_month_13 expected=true
   * Reverted after recording. */

  /* HIJRI__TABULAR_MIN_JD and HIJRI__TABULAR_MAX_JD are the Julian Days of
   * the first day of HIJRI__TABULAR_MIN_YEAR and the last day of
   * HIJRI__TABULAR_MAX_YEAR. The four constants are derived from each
   * other, so this checks they still agree. */
  {
    HijriDate min_year_first = {HIJRI__TABULAR_MIN_YEAR, 1, 1};
    HijriDate max_year_last = {
        HIJRI__TABULAR_MAX_YEAR, 12,
        hijri__month_length(HIJRI__TABULAR_MAX_YEAR, 12)};

    check_close("tabular_min_year_matches_min_jd",
                hijri_tabular_to_jd(min_year_first), HIJRI__TABULAR_MIN_JD,
                0.0);
    check_close("tabular_max_year_matches_max_jd",
                hijri_tabular_to_jd(max_year_last), HIJRI__TABULAR_MAX_JD,
                0.0);

    check_true("tabular_date_valid_min_year_accepted",
               hijri_tabular_date_valid(
                   (HijriDate){HIJRI__TABULAR_MIN_YEAR, 1, 1}));
    check_true("tabular_date_valid_below_min_year_rejected",
               !hijri_tabular_date_valid(
                   (HijriDate){HIJRI__TABULAR_MIN_YEAR - 1, 1, 1}));
    check_true("tabular_date_valid_max_year_accepted",
               hijri_tabular_date_valid(max_year_last));
    check_true("tabular_date_valid_above_max_year_rejected",
               !hijri_tabular_date_valid(
                   (HijriDate){HIJRI__TABULAR_MAX_YEAR + 1, 1, 1}));
  }

  /* Mutation record: changed HIJRI__TABULAR_MAX_YEAR to 999998 without
   * changing HIJRI__TABULAR_MAX_JD, then `make test`. Observed FAIL line,
   * verbatim:
   * FAIL exact/tabular_max_year_matches_max_jd actual=356314396.500000000000 expected=356314750.500000000000 diff=354.000000000000 tol=0.000000000000
   * Reverted after recording. */
}

static void check_predicate(const char *name, HijriLocalPredicate predicate,
                            HijriEveningParameters value, int expected) {
  check_int(name, hijri_local_predicate_evaluate(predicate, &value), expected);
}

static void test_binary_criteria(void) {
  HijriEveningParameters unavailable_moonset =
      parameters(0, 0, 0, 0, 0, 5.0, 0, 0);
  unavailable_moonset.moonset_status = HIJRI_EVENT_NEVER_SETS;

  check_predicate("mabims_1992_below", HIJRI_PREDICATE_MABIMS_1992,
                  parameters(1.999, 0, 2.999, 99, 7.999, 0, 0, 0), 0);
  check_predicate("mabims_1992_all_at_threshold",
                  HIJRI_PREDICATE_MABIMS_1992,
                  parameters(2.0, 0, 3.0, 0, 8.0, 0, 0, 0), 1);
  check_predicate("mabims_1992_altitude_below_others_pass",
                  HIJRI_PREDICATE_MABIMS_1992,
                  parameters(1.999, 0, 3.0, 0, 8.0, 0, 0, 0), 0);
  check_predicate("mabims_1992_elongation_below_others_pass",
                  HIJRI_PREDICATE_MABIMS_1992,
                  parameters(2.0, 0, 2.999, 0, 8.0, 0, 0, 0), 0);
  check_predicate("mabims_1992_age_below_others_pass",
                  HIJRI_PREDICATE_MABIMS_1992,
                  parameters(2.0, 0, 3.0, 0, 7.999, 0, 0, 0), 0);
  /* Under the shipped disjunctive form this passed on age alone, letting a
   * crescent at zero altitude and zero elongation clear the criterion. That
   * is the defect this change fixes: the conjunctive form fails it. */
  check_predicate("mabims_1992_age_only_old_form_fails",
                  HIJRI_PREDICATE_MABIMS_1992,
                  parameters(0, 0, 0, 0, 8.0, 0, 0, 0), 0);
  /* MABIMS 2021 uses the TOPOCENTRIC elongation, not the geocentric one.
   * Every case below except the altitude test deliberately sets the geocentric
   * elongation to a value that contradicts the expected result, so that
   * reverting the predicate to geocentric makes these fail rather than pass
   * silently. Argument 3 is geocentric, argument 4 is topocentric. */
  check_predicate("mabims_2021_below_altitude",
                  HIJRI_PREDICATE_MABIMS_2021,
                  parameters(2.999, 0, 99.0, 6.4, 0, 0, 0, 0), 0);
  check_predicate("mabims_2021_below_topocentric",
                  HIJRI_PREDICATE_MABIMS_2021,
                  parameters(3.0, 0, 99.0, 6.399, 0, 0, 0, 0), 0);
  check_predicate("mabims_2021_topocentric_equal",
                  HIJRI_PREDICATE_MABIMS_2021,
                  parameters(3.0, 0, 0.0, 6.4, 0, 0, 0, 0), 1);
  check_predicate("mabims_2021_altitude_above",
                  HIJRI_PREDICATE_MABIMS_2021,
                  parameters(3.001, 0, 0.0, 6.4, 0, 0, 0, 0), 1);
  check_predicate("mabims_2021_elongation_above",
                  HIJRI_PREDICATE_MABIMS_2021,
                  parameters(3.0, 0, 0.0, 6.401, 0, 0, 0, 0), 1);
  check_predicate("wujud_upper_limb_zero", HIJRI_PREDICATE_WUJUDUL_HILAL,
                  parameters(1.0, 0.0, 0, 0, 0, 0, 1, 0), 0);
  check_predicate("wujud_upper_limb_positive",
                  HIJRI_PREDICATE_WUJUDUL_HILAL,
                  parameters(-0.5, 0.001, 0, 0, 0, 0, 1, 0), 1);
  check_predicate("wujud_no_conjunction", HIJRI_PREDICATE_WUJUDUL_HILAL,
                  parameters(1.0, 1.0, 0, 0, 0, 0, 0, 0), 0);
  check_predicate("lag_below", HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
                  parameters(0, 0, 0, 0, 0, 4.999, 0, 0), 0);
  check_predicate("lag_equal", HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
                  parameters(0, 0, 0, 0, 0, 5.0, 0, 0), 1);
  check_predicate("lag_unavailable", HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
                  unavailable_moonset, 0);
  check_predicate("altitude_5_elongation_8_below",
                  HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8,
                  parameters(4.999, 0, 8.0, 99, 0, 0, 0, 0), 0);
  check_predicate("altitude_5_elongation_8_equal",
                  HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8,
                  parameters(5.0, 0, 8.0, 7.0, 0, 0, 0, 0), 1);
}

static void test_yallop(void) {
  const double base = 11.8371;
  static const struct {
    double q;
    HijriYallopZone zone;
  } yallop_cases[] = {
      {0.217, HIJRI_YALLOP_A_EASILY_VISIBLE},
      {0.000, HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS},
      {-0.100, HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID},
      {-0.200, HIJRI_YALLOP_D_NEEDS_OPTICAL_AID},
      {-0.250, HIJRI_YALLOP_E_NOT_VISIBLE_TELESCOPE},
      {-0.300, HIJRI_YALLOP_F_NOT_VISIBLE_BELOW_LIMIT}};
  static const struct {
    const char *name;
    double boundary;
    HijriYallopZone above;
    HijriYallopZone below;
  } yallop_boundaries[] = {
      {"a_b", 0.216, HIJRI_YALLOP_A_EASILY_VISIBLE,
       HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS},
      {"b_c", -0.014, HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS,
       HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID},
      {"c_d", -0.160, HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID,
       HIJRI_YALLOP_D_NEEDS_OPTICAL_AID},
      {"d_e", -0.232, HIJRI_YALLOP_D_NEEDS_OPTICAL_AID,
       HIJRI_YALLOP_E_NOT_VISIBLE_TELESCOPE},
      {"e_f", -0.293, HIJRI_YALLOP_E_NOT_VISIBLE_TELESCOPE,
       HIJRI_YALLOP_F_NOT_VISIBLE_BELOW_LIMIT}};
  const HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
  const HijriLocation north_pole = {90.0, 0.0, 0.0, "North Pole"};
  HijriEveningParameters evening = hijri_compute_evening_parameters(
      2025, 2, 28, &jakarta, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
  HijriYallopResult result =
      hijri_yallop_evaluate_evening(2025, 2, 28, &jakarta);
  HijriYallopResult unavailable =
      hijri_yallop_evaluate_evening(2025, 6, 21, &north_pole);
  size_t index;

  check_close("yallop_q_zero", hijri_yallop_q(base, 0.0), 0.0, 1e-12);
  for (index = 0; index < sizeof(yallop_cases) / sizeof(yallop_cases[0]);
       index++) {
    char name[48];
    snprintf(name, sizeof(name), "yallop_zone_%lu", (unsigned long)index);
    check_int(name,
              hijri_yallop_classify(base + 10.0 * yallop_cases[index].q, 0.0),
              yallop_cases[index].zone);
  }
  for (index = 0;
       index < sizeof(yallop_boundaries) / sizeof(yallop_boundaries[0]);
       index++) {
    char above_name[64];
    char below_name[64];
    snprintf(above_name, sizeof(above_name), "yallop_boundary_%s_above",
             yallop_boundaries[index].name);
    snprintf(below_name, sizeof(below_name), "yallop_boundary_%s_below",
             yallop_boundaries[index].name);
    check_int(above_name,
              hijri_yallop_classify(
                  base + 10.0 * (yallop_boundaries[index].boundary + 1e-6),
                  0.0),
              yallop_boundaries[index].above);
    check_int(below_name,
              hijri_yallop_classify(
                  base + 10.0 * (yallop_boundaries[index].boundary - 1e-6),
                  0.0),
              yallop_boundaries[index].below);
  }
  check_close("yallop_best_time_relation",
              (result.jd_best_time_ut - evening.jd_sunset_ut) * 1440.0,
              evening.lag_time_minutes * 4.0 / 9.0, 1e-5);
  check_true("yallop_unavailable_best_time_nan",
             isnan(unavailable.jd_best_time_ut));
  check_true("yallop_unavailable_arcv_nan", isnan(unavailable.arcv_deg));
  check_true("yallop_unavailable_width_nan",
             isnan(unavailable.crescent_width_arcmin));
  check_true("yallop_unavailable_q_nan", isnan(unavailable.q));
  {
    const HijriLocation islamabad = {33.6844, 73.0479, 540.0, "Islamabad"};
    const HijriLocation dhaka = {23.8103, 90.4125, 4.0, "Dhaka"};
    check_close("yallop_q_params_islamabad",
                hijri_compute_evening_parameters(
                    2015, 6, 18, &islamabad,
                    &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL)
                    .yallop_q,
                hijri_yallop_evaluate_evening(2015, 6, 18, &islamabad).q, 0.0);
    check_close("yallop_q_params_dhaka",
                hijri_compute_evening_parameters(
                    2015, 6, 18, &dhaka,
                    &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL)
                    .yallop_q,
                hijri_yallop_evaluate_evening(2015, 6, 18, &dhaka).q, 0.0);
    check_true("yallop_q_params_no_sunset_nan",
               isnan(hijri_compute_evening_parameters(
                         2025, 6, 21, &north_pole,
                         &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL)
                         .yallop_q));
  }
}

static void test_odeh(void) {
  const double base = 7.1651;
  static const struct {
    double v;
    HijriOdehZone zone;
  } odeh_cases[] = {
      {6.0, HIJRI_ODEH_VISIBLE_NAKED_EYE},
      {3.0, HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE},
      {0.0, HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_ONLY},
      {-2.0, HIJRI_ODEH_NOT_VISIBLE}};
  const HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
  const HijriLocation north_pole = {90.0, 0.0, 0.0, "North Pole"};
  HijriEveningParameters evening = hijri_compute_evening_parameters(
      2025, 2, 28, &jakarta, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
  HijriOdehResult result =
      hijri_odeh_evaluate_evening(2025, 2, 28, &jakarta);
  HijriOdehResult unavailable =
      hijri_odeh_evaluate_evening(2025, 6, 21, &north_pole);
  size_t index;

  check_close("odeh_v_zero", hijri_odeh_v(base, 0.0), 0.0, 1e-12);
  for (index = 0; index < sizeof(odeh_cases) / sizeof(odeh_cases[0]);
       index++) {
    char name[48];
    snprintf(name, sizeof(name), "odeh_zone_%lu", (unsigned long)index);
    check_int(name, hijri_odeh_classify(base + odeh_cases[index].v, 0.0),
              odeh_cases[index].zone);
  }
  check_close("odeh_best_time_relation",
              (result.jd_best_time_ut - evening.jd_sunset_ut) * 1440.0,
              evening.lag_time_minutes * 4.0 / 9.0, 1e-5);
  check_true("odeh_unavailable_best_time_nan",
             isnan(unavailable.jd_best_time_ut));
  check_true("odeh_unavailable_arcv_nan", isnan(unavailable.arcv_deg));
  check_true("odeh_unavailable_width_nan",
             isnan(unavailable.crescent_width_arcmin));
  check_true("odeh_unavailable_v_nan", isnan(unavailable.v));

  /* Odeh (2004) record 274 (Pierce), https://astronomycenter.net/pdf/2006_cri.pdf:
   * geocentric new moon 1990-02-25 08:54 UT, first visibility 1990-02-25
   * 23:55 UT, minimum naked-eye elongation at that instant 7.7 degrees.
   * Observer coordinates come from the TN69 fixture, which carries the
   * same observation independently: latitude 35.6, longitude -83.5
   * (positive east), elevation 0.0. Elevation is 0.0 because neither TN69
   * nor the extractable part of Odeh publishes one for this observation,
   * and the Yallop fixture makes the same assumption for all of its rows,
   * so a reader must not take 0.0 here as a sourced value.
   *
   * ODEH_PIERCE_ELONGATION_TOLERANCE_DEG is measured, not assumed. A
   * temporary reporting pass (removed before commit) printed, for this
   * instant:
   *   geocentric elongation  = 8.634165964619 deg
   *   topocentric elongation = 7.646658966843 deg
   *   conjunction            = JD 2447947.871761254035 (1990-02-25 08:55:20 UT)
   * The elongation tolerance below splits into two parts: 0.0534 deg is
   * the measured residual between our topocentric figure and Odeh's
   * published 7.7 (|7.7 - 7.646658966843| = 0.053341...), and 0.05 deg is
   * the half-interval of Odeh's one-decimal precision (7.7 covers 7.65 to
   * 7.75). This same constant is shared by the Step 3 topocentric
   * assertion and the Step 4 geocentric discriminator below: a bound
   * loose enough to admit either frame would prove nothing. */
  {
    static const double kElongationToleranceDeg = 0.0534 + 0.05;
    /* The conjunction tolerance splits the same way: 80.18 seconds is the
     * measured residual between our conjunction instant and Odeh's
     * published 08:54 UT, and 30 seconds is the half-interval of his
     * to-the-minute precision. Expressed in Julian Days since
     * hijri_find_relevant_conjunction() returns a JD. */
    static const double kConjunctionToleranceDays = (80.18 + 30.0) / 86400.0;
    double jd_ut =
        hijri_jd_from_gregorian(1990, 2, 25.0 + (23.0 + 55.0 / 60.0) / 24.0);
    double jd_tt = hijri_jd_tt_from_ut(jd_ut);
    HijriSunPosition sun = hijri_sun_position(jd_tt);
    HijriMoonPosition moon = hijri_moon_position(jd_tt);
    double ra_topo, dec_topo;
    double topo_elong;
    double geo_elong;
    double conj_jd;
    double conj_expected_jd =
        hijri_jd_from_gregorian(1990, 2, 25.0 + (8.0 + 54.0 / 60.0) / 24.0);
    HijriEventStatus conj_status;

    /* Step 3: topocentric elongation against Odeh's published 7.7 deg. */
    hijri_moon_topocentric(&moon, jd_ut, 35.6, -83.5, 0.0, &ra_topo,
                           &dec_topo);
    topo_elong = hijri__angular_separation_deg(
        ra_topo, dec_topo, sun.right_ascension_deg, sun.declination_deg);
    check_close("odeh_pierce_topocentric_elongation", topo_elong, 7.7,
                kElongationToleranceDeg);

    /* Step 4: the discriminator. The geocentric elongation must NOT fall
     * within the same tolerance used above, which is what makes the Step
     * 3 assertion meaningful: if a bound this wide admitted the wrong
     * frame too, agreement with Odeh's figure would not distinguish
     * topocentric from geocentric. */
    geo_elong = hijri__angular_separation_deg(
        moon.right_ascension_deg, moon.declination_deg,
        sun.right_ascension_deg, sun.declination_deg);
    check_true("odeh_pierce_geocentric_elongation_discriminator",
               !(fabs(geo_elong - 7.7) <= kElongationToleranceDeg));

    /* Mutation record, Step 9: with the topocentric assertion above fed
     * the geocentric Moon coordinates instead of the topocentric ones
     * (the frame swap this guards), make test printed:
     * FAIL exact/odeh_pierce_topocentric_elongation actual=8.634165964619 expected=7.700000000000 diff=0.934165964619 tol=0.103400000000
     * Reverted.
     *
     * Mutation record, Step 10: with kElongationToleranceDeg widened to
     * 1.0, enough to admit the geocentric value, make test printed:
     * FAIL synthetic/odeh_pierce_geocentric_elongation_discriminator expected=true
     * Reverted to 0.0534 + 0.05. */

    /* Step 5: the conjunction instant against Odeh's published 08:54 UT. */
    conj_status = hijri_find_relevant_conjunction(jd_ut, &conj_jd);
    check_true("odeh_pierce_conjunction_status",
               conj_status == HIJRI_EVENT_OK);
    check_close("odeh_pierce_conjunction_instant", conj_jd, conj_expected_jd,
                kConjunctionToleranceDays);
  }
}

static void test_relevant_conjunction(void) {
  const HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
  HijriEveningParameters before = hijri_compute_evening_parameters(
      2026, 2, 17, &jakarta, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
  HijriEveningParameters after = hijri_compute_evening_parameters(
      2025, 2, 28, &jakarta, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);

  check_true("before_conjunction_sunset_ok",
             before.sunset_status == HIJRI_EVENT_OK);
  check_true("before_conjunction_negative_age", before.moon_age_hours < 0.0);
  check_int("before_conjunction_order",
            before.conjunction_before_sunset, 0);
  check_true("before_conjunction_not_previous_lunation",
             before.moon_age_hours > -24.0);

  check_true("after_conjunction_sunset_ok",
             after.sunset_status == HIJRI_EVENT_OK);
  check_true("after_conjunction_small_positive_age",
             after.moon_age_hours >= 0.0 && after.moon_age_hours < 24.0);
  check_int("after_conjunction_order", after.conjunction_before_sunset, 1);

  {
    double jd_tt = hijri_jd_tt_from_ut(after.jd_sunset_ut);
    HijriSunPosition sun = hijri_sun_position(jd_tt);
    HijriMoonPosition moon = hijri_moon_position(jd_tt);
    double moon_ra_topo;
    double moon_dec_topo;
    double expected_geocentric;
    double expected_topocentric;
    double expected_center;
    double expected_upper_limb;

    hijri_moon_topocentric(&moon, after.jd_sunset_ut, jakarta.latitude_deg,
                           jakarta.longitude_deg, jakarta.elevation_m,
                           &moon_ra_topo, &moon_dec_topo);
    expected_geocentric = hijri__angular_separation_deg(
        moon.right_ascension_deg, moon.declination_deg,
        sun.right_ascension_deg, sun.declination_deg);
    expected_topocentric = hijri__angular_separation_deg(
        moon_ra_topo, moon_dec_topo,
        sun.right_ascension_deg, sun.declination_deg);
    expected_center = hijri__altitude_deg(
        moon_ra_topo, moon_dec_topo, after.jd_sunset_ut, &jakarta);
    expected_upper_limb =
        expected_center + 0.2725076 * moon.horizontal_parallax_deg +
        HIJRI_SUNSET_CONVENTION_ASTRONOMICAL.refraction_at_horizon_deg;

    check_close("geocentric_elongation_reproduced",
                after.geocentric_elongation_deg, expected_geocentric, 1e-12);
    check_close("topocentric_elongation_reproduced",
                after.topocentric_elongation_deg, expected_topocentric, 1e-12);
    check_close("moon_center_altitude_reproduced",
                after.moon_center_geometric_altitude_deg, expected_center,
                1e-12);
    check_close("moon_upper_limb_reproduced",
                after.moon_upper_limb_apparent_altitude_deg,
                expected_upper_limb, 1e-12);
  }
}

static void test_orchestration(void) {
  const HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
  const HijriLocation north_pole = {90.0, 0.0, 0.0, "North Pole"};
  static const struct {
    const char *name;
    int year;
    int month;
    int day;
  } dates[] = {
      {"before_conjunction", 2025, 2, 27},
      {"on_conjunction", 2025, 2, 28},
      {"after_conjunction", 2025, 3, 1}};
  static const struct {
    const char *name;
    HijriLocalPredicate predicate;
  } predicates[] = {
      {"mabims_1992", HIJRI_PREDICATE_MABIMS_1992},
      {"mabims_2021", HIJRI_PREDICATE_MABIMS_2021},
      {"wujudul_hilal", HIJRI_PREDICATE_WUJUDUL_HILAL},
      {"lag_at_least_5_minutes", HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES},
      {"altitude_5_elongation_8", HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8},
      {"conjunction_and_moonset",
       HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET},
      {"geocentric_altitude_5_elongation_8",
       HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8},
      {"egypt_dar_al_ifta", HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA},
      {"yallop_a", HIJRI_PREDICATE_YALLOP_A},
      {"yallop_a_or_b", HIJRI_PREDICATE_YALLOP_A_OR_B}};
  size_t date_index;
  size_t predicate_index;

  for (date_index = 0; date_index < sizeof(dates) / sizeof(dates[0]);
       date_index++) {
    for (predicate_index = 0;
         predicate_index < sizeof(predicates) / sizeof(predicates[0]);
         predicate_index++) {
      HijriDate out;
      char name[96];
      int ok = hijri_from_gregorian_with_local_predicate(
          dates[date_index].year, dates[date_index].month,
          dates[date_index].day, &jakarta,
          predicates[predicate_index].predicate, &out);
      if (ok) {
        snprintf(name, sizeof(name), "orchestration_%s_%s_month_in_range",
                 dates[date_index].name, predicates[predicate_index].name);
        check_true(name, out.month >= 1 && out.month <= 12);
        snprintf(name, sizeof(name), "orchestration_%s_%s_day_in_range",
                 dates[date_index].name, predicates[predicate_index].name);
        check_true(name, out.day >= 1 && out.day <= 30);
      }
    }
  }

  {
    HijriMonthDecision unavailable = hijri_evaluate_evening(
        2025, 6, 21, &north_pole, HIJRI_PREDICATE_MABIMS_1992);
    check_true("orchestration_high_latitude_sunset_unavailable",
               unavailable.parameters.sunset_status != HIJRI_EVENT_OK);
    check_int("orchestration_unavailable_sunset_cannot_start_month",
              unavailable.month_starts_next_day, 0);
  }
}

/* The evening-parameter entry point takes a civil date and must return THAT
 * date's local evening. It previously passed 0h UT into a sunset search that
 * scans forward only 24 hours, so west of about 90 deg W -- where local sunset
 * falls after 00:00 UT the next day -- the search returned the PREVIOUS local
 * evening. Every predicate, both visibility models and the calendar conversion
 * inherited a one-day error across the Americas and the Pacific, and no test
 * saw it because every fixture site was in the eastern hemisphere.
 *
 * The sweep is the real guard: it fails at 7 of 25 longitudes without the fix.
 * The named sites are there so a failure reports somewhere recognisable. */
static void test_local_evening_date(void) {
  static const int dates[][3] = {{2024, 3, 11}, {2024, 12, 21}};
  static const double lats[] = {-45.0, 0.0, 45.0};
  size_t di, li;
  int lon;

  /* Longitudes every 15 degrees, three latitudes, two dates. Latitudes are
   * kept within +/-45 so sunset always exists and the assertion is
   * unconditional -- an earlier revision skipped unavailable-sunset cases with
   * a check that could never fail, which would have let a regression making
   * sunset unavailable report success. Polar behaviour is asserted separately
   * below. */
  for (di = 0; di < sizeof(dates) / sizeof(dates[0]); di++) {
    for (li = 0; li < sizeof(lats) / sizeof(lats[0]); li++) {
      for (lon = -180; lon <= 180; lon += 15) {
        HijriLocation loc = {lats[li], (double)lon, 0.0, "sweep"};
        HijriEveningParameters p = hijri_compute_evening_parameters(
            dates[di][0], dates[di][1], dates[di][2], &loc,
            &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
        char name[80];
        int ly, lm;
        double ld;
        snprintf(name, sizeof(name), "local_evening_%04d%02d%02d_lat%+d_lon%+d",
                 dates[di][0], dates[di][1], dates[di][2], (int)lats[li], lon);
        check_int(name, (int)p.sunset_status, (int)HIJRI_EVENT_OK);
        hijri_gregorian_from_jd(p.jd_sunset_ut + (double)lon / 360.0, &ly, &lm,
                                &ld);
        check_int(name, (int)ld, dates[di][2]);
      }
    }
  }

  /* Named sites, so a failure names somewhere recognisable. The first three are
   * west of 90 W, where the pre-fix code returned the previous local evening. */
  {
    const HijriLocation sites[] = {
        {34.05, -118.24, 71.0, "Los Angeles"},
        {21.31, -157.86, 6.0, "Honolulu"},
        {39.74, -104.98, 1609.0, "Denver"},
        {-33.87, 151.21, 58.0, "Sydney"},
    };
    size_t i;
    for (i = 0; i < sizeof(sites) / sizeof(sites[0]); i++) {
      HijriEveningParameters p = hijri_compute_evening_parameters(
          2024, 3, 11, &sites[i], &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
      char name[80];
      int ly, lm;
      double ld;
      snprintf(name, sizeof(name), "local_evening_site_%s", sites[i].name);
      hijri_gregorian_from_jd(p.jd_sunset_ut + sites[i].longitude_deg / 360.0,
                              &ly, &lm, &ld);
      check_int(name, (int)ld, 11);
    }
  }

  /* Local midnight is derived from longitude as mean solar time, not civil
   * time, because hijri.h ships no zone database. These are the worst
   * realistic solar-vs-civil offsets -- zones far from their solar meridian --
   * checked at the June solstice when northern sunsets are latest and the two
   * are most likely to land on different civil days. They do not. This encodes
   * the evidence for that approximation rather than leaving it in prose. */
  {
    const struct {
      double lat, lon, utc_offset_hours;
      const char *name;
    } zones[] = {
        {43.83, 87.62, 8.0, "Urumqi"},   {39.47, 75.99, 8.0, "Kashgar"},
        {42.24, -8.72, 2.0, "Vigo"},     {43.36, -8.41, 2.0, "ACoruna"},
        {61.22, -149.90, -8.0, "Anchorage"}, {51.88, -176.63, -9.0, "Adak"},
    };
    size_t i;
    for (i = 0; i < sizeof(zones) / sizeof(zones[0]); i++) {
      HijriLocation loc = {zones[i].lat, zones[i].lon, 0.0, zones[i].name};
      HijriEveningParameters p = hijri_compute_evening_parameters(
          2024, 6, 21, &loc, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
      char name[80];
      int sy, sm, cy, cm;
      double sd, cd;
      snprintf(name, sizeof(name), "solar_vs_civil_day_%s", zones[i].name);
      check_int(name, (int)p.sunset_status, (int)HIJRI_EVENT_OK);
      hijri_gregorian_from_jd(p.jd_sunset_ut + zones[i].lon / 360.0, &sy, &sm,
                              &sd);
      hijri_gregorian_from_jd(p.jd_sunset_ut + zones[i].utc_offset_hours / 24.0,
                              &cy, &cm, &cd);
      check_int(name, (int)sd, (int)cd);
    }
  }

  /* Polar behaviour, asserted rather than skipped: above the Arctic circle at
   * the June solstice the Sun does not set, and the API must say so. */
  {
    HijriLocation polar = {78.0, 15.0, 0.0, "Svalbard"};
    HijriEveningParameters p = hijri_compute_evening_parameters(
        2024, 6, 21, &polar, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
    check_true("polar_midsummer_reports_no_sunset",
               p.sunset_status != HIJRI_EVENT_OK);
  }
}

static void test_umm_al_qura_policy(void) {
  HijriDate dedicated;
  HijriDate direct;
  int dedicated_ok =
      hijri_umm_al_qura_from_gregorian(2025, 3, 1, &dedicated);
  int direct_ok = hijri_from_gregorian_with_local_predicate(
      2025, 3, 1, &HIJRI_LOCATION_MECCA,
      HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET, &direct);
  check_int("umm_dedicated_status", dedicated_ok, direct_ok);
  if (dedicated_ok && direct_ok)
    check_true("umm_dedicated_matches_mecca",
               dedicated.year == direct.year &&
               dedicated.month == direct.month &&
               dedicated.day == direct.day);
}

/* Official Umm al-Qura month starts, 2015-2030.
 *
 * Source: the `islamic-umalqura` calendar in ICU/CLDR -- the Umm al-Qura table
 * that ships in browsers and operating systems -- enumerated with Node's
 * Intl.DateTimeFormat. Regeneration command and the cross-check that validates
 * it are recorded in docs/research/.
 *
 * The oracle was validated against five Saudi dates known independently of any
 * calendar table before being admitted:
 *   2025-03-01 = 1 Ramadan 1446   (fasting began)
 *   2025-03-30 = 1 Shawwal 1446   (Eid al-Fitr)
 *   2024-03-11 = 1 Ramadan 1445   (fasting began)
 *   2024-04-10 = 1 Shawwal 1445   (Eid al-Fitr)
 *   2023-06-27 = 9 Dhu al-Hijjah 1444 (Day of Arafah)
 * This matters: an earlier attempt at this work used a hand-parsed table whose
 * epoch was misread by one day, and the resulting 95%-disagreement "finding"
 * was entirely an artifact of the reference. Cross-check the oracle, always.
 *
 * Columns: Gregorian year, month, day; expected Hijri year, month. Every row
 * is day 1 of the named Hijri month by construction. */
static const int HIJRI_UMM_OFFICIAL[][5] = {
  {2015, 1, 21, 1436, 4},
  {2015, 2, 20, 1436, 5},
  {2015, 3, 21, 1436, 6},
  {2015, 4, 20, 1436, 7},
  {2015, 5, 19, 1436, 8},
  {2015, 6, 18, 1436, 9},
  {2015, 7, 17, 1436, 10},
  {2015, 8, 16, 1436, 11},
  {2015, 9, 14, 1436, 12},
  {2015, 10, 14, 1437, 1},
  {2015, 11, 13, 1437, 2},
  {2015, 12, 12, 1437, 3},
  {2016, 1, 11, 1437, 4},
  {2016, 2, 10, 1437, 5},
  {2016, 3, 10, 1437, 6},
  {2016, 4, 8, 1437, 7},
  {2016, 5, 8, 1437, 8},
  {2016, 6, 6, 1437, 9},
  {2016, 7, 6, 1437, 10},
  {2016, 8, 4, 1437, 11},
  {2016, 9, 2, 1437, 12},
  {2016, 10, 2, 1438, 1},
  {2016, 11, 1, 1438, 2},
  {2016, 11, 30, 1438, 3},
  {2016, 12, 30, 1438, 4},
  {2017, 1, 29, 1438, 5},
  {2017, 2, 28, 1438, 6},
  {2017, 3, 29, 1438, 7},
  {2017, 4, 27, 1438, 8},
  {2017, 5, 27, 1438, 9},
  {2017, 6, 25, 1438, 10},
  {2017, 7, 24, 1438, 11},
  {2017, 8, 23, 1438, 12},
  {2017, 9, 21, 1439, 1},
  {2017, 10, 21, 1439, 2},
  {2017, 11, 19, 1439, 3},
  {2017, 12, 19, 1439, 4},
  {2018, 1, 18, 1439, 5},
  {2018, 2, 17, 1439, 6},
  {2018, 3, 18, 1439, 7},
  {2018, 4, 17, 1439, 8},
  {2018, 5, 16, 1439, 9},
  {2018, 6, 15, 1439, 10},
  {2018, 7, 14, 1439, 11},
  {2018, 8, 12, 1439, 12},
  {2018, 9, 11, 1440, 1},
  {2018, 10, 10, 1440, 2},
  {2018, 11, 9, 1440, 3},
  {2018, 12, 8, 1440, 4},
  {2019, 1, 7, 1440, 5},
  {2019, 2, 6, 1440, 6},
  {2019, 3, 8, 1440, 7},
  {2019, 4, 6, 1440, 8},
  {2019, 5, 6, 1440, 9},
  {2019, 6, 4, 1440, 10},
  {2019, 7, 4, 1440, 11},
  {2019, 8, 2, 1440, 12},
  {2019, 8, 31, 1441, 1},
  {2019, 9, 30, 1441, 2},
  {2019, 10, 29, 1441, 3},
  {2019, 11, 28, 1441, 4},
  {2019, 12, 27, 1441, 5},
  {2020, 1, 26, 1441, 6},
  {2020, 2, 25, 1441, 7},
  {2020, 3, 25, 1441, 8},
  {2020, 4, 24, 1441, 9},
  {2020, 5, 24, 1441, 10},
  {2020, 6, 22, 1441, 11},
  {2020, 7, 22, 1441, 12},
  {2020, 8, 20, 1442, 1},
  {2020, 9, 18, 1442, 2},
  {2020, 10, 18, 1442, 3},
  {2020, 11, 16, 1442, 4},
  {2020, 12, 16, 1442, 5},
  {2021, 1, 14, 1442, 6},
  {2021, 2, 13, 1442, 7},
  {2021, 3, 14, 1442, 8},
  {2021, 4, 13, 1442, 9},
  {2021, 5, 13, 1442, 10},
  {2021, 6, 11, 1442, 11},
  {2021, 7, 11, 1442, 12},
  {2021, 8, 9, 1443, 1},
  {2021, 9, 8, 1443, 2},
  {2021, 10, 7, 1443, 3},
  {2021, 11, 6, 1443, 4},
  {2021, 12, 5, 1443, 5},
  {2022, 1, 4, 1443, 6},
  {2022, 2, 2, 1443, 7},
  {2022, 3, 4, 1443, 8},
  {2022, 4, 2, 1443, 9},
  {2022, 5, 2, 1443, 10},
  {2022, 5, 31, 1443, 11},
  {2022, 6, 30, 1443, 12},
  {2022, 7, 30, 1444, 1},
  {2022, 8, 28, 1444, 2},
  {2022, 9, 27, 1444, 3},
  {2022, 10, 26, 1444, 4},
  {2022, 11, 25, 1444, 5},
  {2022, 12, 25, 1444, 6},
  {2023, 1, 23, 1444, 7},
  {2023, 2, 21, 1444, 8},
  {2023, 3, 23, 1444, 9},
  {2023, 4, 21, 1444, 10},
  {2023, 5, 21, 1444, 11},
  {2023, 6, 19, 1444, 12},
  {2023, 7, 19, 1445, 1},
  {2023, 8, 17, 1445, 2},
  {2023, 9, 16, 1445, 3},
  {2023, 10, 16, 1445, 4},
  {2023, 11, 15, 1445, 5},
  {2023, 12, 14, 1445, 6},
  {2024, 1, 13, 1445, 7},
  {2024, 2, 11, 1445, 8},
  {2024, 3, 11, 1445, 9},
  {2024, 4, 10, 1445, 10},
  {2024, 5, 9, 1445, 11},
  {2024, 6, 7, 1445, 12},
  {2024, 7, 7, 1446, 1},
  {2024, 8, 5, 1446, 2},
  {2024, 9, 4, 1446, 3},
  {2024, 10, 4, 1446, 4},
  {2024, 11, 3, 1446, 5},
  {2024, 12, 2, 1446, 6},
  {2025, 1, 1, 1446, 7},
  {2025, 1, 31, 1446, 8},
  {2025, 3, 1, 1446, 9},
  {2025, 3, 30, 1446, 10},
  {2025, 4, 29, 1446, 11},
  {2025, 5, 28, 1446, 12},
  {2025, 6, 26, 1447, 1},
  {2025, 7, 26, 1447, 2},
  {2025, 8, 24, 1447, 3},
  {2025, 9, 23, 1447, 4},
  {2025, 10, 23, 1447, 5},
  {2025, 11, 22, 1447, 6},
  {2025, 12, 21, 1447, 7},
  {2026, 1, 20, 1447, 8},
  {2026, 2, 18, 1447, 9},
  {2026, 3, 20, 1447, 10},
  {2026, 4, 18, 1447, 11},
  {2026, 5, 18, 1447, 12},
  {2026, 6, 16, 1448, 1},
  {2026, 7, 15, 1448, 2},
  {2026, 8, 14, 1448, 3},
  {2026, 9, 12, 1448, 4},
  {2026, 10, 12, 1448, 5},
  {2026, 11, 11, 1448, 6},
  {2026, 12, 10, 1448, 7},
  {2027, 1, 9, 1448, 8},
  {2027, 2, 8, 1448, 9},
  {2027, 3, 9, 1448, 10},
  {2027, 4, 8, 1448, 11},
  {2027, 5, 7, 1448, 12},
  {2027, 6, 6, 1449, 1},
  {2027, 7, 5, 1449, 2},
  {2027, 8, 3, 1449, 3},
  {2027, 9, 2, 1449, 4},
  {2027, 10, 1, 1449, 5},
  {2027, 10, 31, 1449, 6},
  {2027, 11, 29, 1449, 7},
  {2027, 12, 29, 1449, 8},
  {2028, 1, 28, 1449, 9},
  {2028, 2, 26, 1449, 10},
  {2028, 3, 27, 1449, 11},
  {2028, 4, 26, 1449, 12},
  {2028, 5, 25, 1450, 1},
  {2028, 6, 24, 1450, 2},
  {2028, 7, 23, 1450, 3},
  {2028, 8, 22, 1450, 4},
  {2028, 9, 20, 1450, 5},
  {2028, 10, 19, 1450, 6},
  {2028, 11, 18, 1450, 7},
  {2028, 12, 17, 1450, 8},
  {2029, 1, 16, 1450, 9},
  {2029, 2, 14, 1450, 10},
  {2029, 3, 16, 1450, 11},
  {2029, 4, 15, 1450, 12},
  {2029, 5, 14, 1451, 1},
  {2029, 6, 13, 1451, 2},
  {2029, 7, 13, 1451, 3},
  {2029, 8, 12, 1451, 4},
  {2029, 9, 10, 1451, 5},
  {2029, 10, 9, 1451, 6},
  {2029, 11, 8, 1451, 7},
  {2029, 12, 7, 1451, 8},
  {2030, 1, 5, 1451, 9},
  {2030, 2, 4, 1451, 10},
  {2030, 3, 6, 1451, 11},
  {2030, 4, 4, 1451, 12},
  {2030, 5, 4, 1452, 1},
  {2030, 6, 3, 1452, 2},
  {2030, 7, 2, 1452, 3},
  {2030, 8, 1, 1452, 4},
  {2030, 8, 31, 1452, 5},
  {2030, 9, 29, 1452, 6},
  {2030, 10, 28, 1452, 7},
  {2030, 11, 27, 1452, 8},
  {2030, 12, 26, 1452, 9},
};

/* Asserted as EQUALITY: the conversion is now a lookup into the official
 * table (1300-1600 AH), so every in-range fixture row must be exact. The
 * fixture window 2015-2030 is entirely in range.
 *
 * History, kept because it explains why the table exists at all:
 *   - astronomical reconstruction (per-date scan): 183/198, 92.4%
 *   - sequential chain: 191/198, reverted for non-monotonic days at 60-65N
 *   - 198/198 was proven unreachable from the published rule: for seven
 *     months in the window the official table departs from its own stated
 *     criterion (see docs/research/2026-08-01-umm-al-qura-oracle.md)
 * The table closes the gap by shipping the published facts instead of
 * recomputing them.
 *
 * Mutation-tested on 2026-08-01: flipping one bit of the 1447 table entry
 * (0x0BAA -> 0x0BAB) fails umm_official_exact_month_starts (actual=141
 * expected=198), umm_official_muharram_1448 (actual=1447-12-30
 * expected=1448-01-01), and umm_boundary_last_day (actual=1600-12-29
 * expected=1600-12-30); reverting restores 452 checks, 0 failures. The
 * fixture therefore detects a single-day error in a single table entry. */
static void test_umm_al_qura_official_calendar(void) {
  const size_t total = sizeof(HIJRI_UMM_OFFICIAL) / sizeof(HIJRI_UMM_OFFICIAL[0]);
  size_t index;
  int exact = 0;
  int identity_mismatches = 0;

  for (index = 0; index < total; index++) {
    const int *row = HIJRI_UMM_OFFICIAL[index];
    HijriDate got;
    if (!hijri_umm_al_qura_from_gregorian(row[0], row[1], row[2], &got)) {
      continue;
    }
    if (got.day == 1) {
      exact++;
      if (got.year != row[3] || got.month != row[4]) {
        identity_mismatches++;
      }
    }
  }

  check_int("umm_official_exact_month_starts", exact, 198);

  check_int("umm_official_month_identity_consistent", identity_mismatches, 0);

  /* Named individual dates, so a regression names a date rather than a count. */
  {
    HijriDate d;
    if (hijri_umm_al_qura_from_gregorian(2025, 3, 1, &d)) {
      check_date("umm_official_ramadan_1446", d, 1446, 9, 1);
    }
    if (hijri_umm_al_qura_from_gregorian(2025, 3, 30, &d)) {
      check_date("umm_official_shawwal_1446", d, 1446, 10, 1);
    }
    if (hijri_umm_al_qura_from_gregorian(2026, 6, 16, &d)) {
      check_date("umm_official_muharram_1448", d, 1448, 1, 1);
    }
  }

  /* Table-INDEPENDENT anchors. The fixture above derives from ICU, and so
   * does the embedded table, so the fixture alone cannot detect an
   * ICU-vs-KACST divergence. These two dates come from historically
   * documented dual-dated Saudi events, not from any calendar table:
   *   1953-11-09 = 2 Rabi al-Awwal 1373  (death of King Abdulaziz)
   *   2005-08-01 = 26 Jumada al-Akhirah 1426  (death of King Fahd)
   * Three other documented anchors (1932, 1979, 1992 -- all before the
   * modern Umm al-Qura system took force in 1423 AH) DISAGREE with the
   * retro-computed table by one day and are deliberately not asserted;
   * see docs/research/2026-08-01-umm-al-qura-oracle.md. */
  {
    HijriDate d;
    if (hijri_umm_al_qura_from_gregorian(1953, 11, 9, &d)) {
      check_date("umm_anchor_king_abdulaziz_1373", d, 1373, 3, 2);
    }
    if (hijri_umm_al_qura_from_gregorian(2005, 8, 1, &d)) {
      check_date("umm_anchor_king_fahd_1426", d, 1426, 6, 26);
    }
  }
}

/* The property whose violation killed the reverted chain design: consecutive
 * Gregorian days must map to consecutive Hijri days, or to a day-1 rollover
 * with correct month succession. With the table this is structural; the test
 * guards against any future implementation reintroducing query-dependence.
 *
 * Note: against the astronomical implementation this sweep takes ~11 s
 * (5844 conversions, each solving sunset/moonset). Against the table it is
 * effectively instant. Slow is expected only while the test is failing. */
static void test_umm_al_qura_day_sequence_coherent(void) {
  double jd = hijri_jd_from_gregorian(2015, 1, 1.0);
  double jd_end = hijri_jd_from_gregorian(2030, 12, 31.0);
  int have = 0, py = 0, pm = 0, pd = 0;
  int incoherent = 0, conversion_failures = 0;

  for (; jd <= jd_end; jd += 1.0) {
    int gy, gm;
    double gd_frac;
    HijriDate h;
    hijri_gregorian_from_jd(jd, &gy, &gm, &gd_frac);
    if (!hijri_umm_al_qura_from_gregorian(gy, gm, (int)floor(gd_frac), &h)) {
      conversion_failures++;
      have = 0;
      continue;
    }
    if (have) {
      int ok = (h.year == py && h.month == pm && h.day == pd + 1) ||
               (h.day == 1 &&
                ((h.year == py && h.month == pm + 1) ||
                 (h.year == py + 1 && pm == 12 && h.month == 1)));
      if (!ok) {
        incoherent++;
      }
    }
    have = 1;
    py = h.year;
    pm = h.month;
    pd = h.day;
  }
  check_int("umm_sequence_incoherent_transitions", incoherent, 0);
  check_int("umm_sequence_conversion_failures", conversion_failures, 0);
}

/* Table range: 1 Muharram 1300 (1882-11-12) through 30 Dhu al-Hijjah 1600
 * (2174-11-25). Inside, the answer is the official table, asserted exactly.
 * Outside, the function falls back to the astronomical reconstruction, whose
 * result is asserted only to be a sane date -- the fallback's accuracy is not
 * this test's subject. */
static void test_umm_al_qura_table_boundaries(void) {
  HijriDate h;

  check_int("umm_boundary_first_day_status",
            hijri_umm_al_qura_from_gregorian(1882, 11, 12, &h), 1);
  check_date("umm_boundary_first_day", h, 1300, 1, 1);

  {
    int ok = hijri_umm_al_qura_from_gregorian(1882, 11, 11, &h);
    check_true("umm_boundary_pre_table_sane",
               !ok || (h.day >= 1 && h.day <= 30));
  }

  check_int("umm_boundary_last_day_status",
            hijri_umm_al_qura_from_gregorian(2174, 11, 25, &h), 1);
  check_date("umm_boundary_last_day", h, 1600, 12, 30);

  {
    int ok = hijri_umm_al_qura_from_gregorian(2174, 11, 26, &h);
    check_true("umm_boundary_post_table_sane",
               !ok || (h.day >= 1 && h.day <= 30));
  }

  /* hijri_umm_al_qura_covers is the second question a caller needs: it must
   * flip across both table boundaries while hijri_umm_al_qura_from_gregorian
   * keeps returning 1 on all four dates (a table answer on two, the
   * astronomical fallback on the other two). Asserting only the covers
   * flip would not show that the two functions answer different
   * questions, asserting both in the same loop does. */
  {
    static const struct {
      int y, m, d;
      int expect_covers;
      const char *name;
    } cases[] = {
        {1882, 11, 12, 1, "umm_covers_first_day"},
        {1882, 11, 11, 0, "umm_covers_before_first_day"},
        {2174, 11, 25, 1, "umm_covers_last_day"},
        {2174, 11, 26, 0, "umm_covers_after_last_day"},
    };
    size_t index;
    char name[64];

    for (index = 0; index < sizeof(cases) / sizeof(cases[0]); index++) {
      snprintf(name, sizeof(name), "%s", cases[index].name);
      check_int(name, hijri_umm_al_qura_covers(cases[index].y, cases[index].m,
                                                cases[index].d),
                cases[index].expect_covers);

      snprintf(name, sizeof(name), "%s_from_gregorian_status",
               cases[index].name);
      check_int(name,
                hijri_umm_al_qura_from_gregorian(cases[index].y,
                                                  cases[index].m,
                                                  cases[index].d, &h),
                1);
    }
  }

  /* Mutation record: hijri_umm_al_qura_covers mutated to `return 1;`
   * unconditionally, then `make test`. Observed FAIL lines, verbatim:
   * FAIL exact/umm_covers_before_first_day actual=1 expected=0
   * FAIL exact/umm_covers_after_last_day actual=1 expected=0
   * Reverted after recording. */
}

/* One Moon-horizon convention: at the instant hijri_find_moonset reports,
 * the Moon's upper limb must sit on the apparent horizon -- the same
 * definition under which moon_upper_limb_apparent_altitude_deg reads zero,
 * and the same shape of convention hijri_find_sunset uses for the Sun.
 * Under the old centre-based moonset the limb reads +1 semidiameter
 * (~0.26-0.28 deg) at the reported moonset, which is what this test
 * rejects.
 *
 * Mutation-tested on 2026-08-01: reverting the solver to the centre
 * convention fails all three checks (jakarta actual=0.275054192314,
 * mecca actual=0.270914380280, london actual=0.262178151012); grafting
 * the superseded dip credit onto the predicate fails wujud_upper_limb_zero
 * (actual=1 expected=0). Reverting either restores 469 checks, 0 failures. */
static void test_moonset_crossing_convention(void) {
  static const struct {
    double lat, lon, elev;
    int y, m, d;
    const char *name;
  } cases[] = {
      {-6.2088, 106.8456, 8.0, 2025, 3, 1, "jakarta"},
      {21.4225, 39.8262, 240.0, 2025, 6, 25, "mecca"},
      {51.5074, -0.1278, 11.0, 2026, 2, 18, "london"},
  };
  size_t index;
  char name[96];

  for (index = 0; index < sizeof(cases) / sizeof(cases[0]); index++) {
    HijriLocation loc = {cases[index].lat, cases[index].lon,
                         cases[index].elev, cases[index].name};
    HijriEveningParameters p = hijri_compute_evening_parameters(
        cases[index].y, cases[index].m, cases[index].d, &loc,
        &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
    if (p.moonset_status != HIJRI_EVENT_OK) {
      continue;
    }
    {
      double jd_tt = hijri_jd_tt_from_ut(p.jd_moonset_ut);
      HijriMoonPosition moon = hijri_moon_position(jd_tt);
      double sd = 0.2725076 * moon.horizontal_parallax_deg;
      double ra_topo, dec_topo, center, limb;
      hijri_moon_topocentric(&moon, p.jd_moonset_ut, loc.latitude_deg,
                             loc.longitude_deg, loc.elevation_m, &ra_topo,
                             &dec_topo);
      center = hijri__altitude_deg(ra_topo, dec_topo, p.jd_moonset_ut, &loc);
      limb = center + sd +
             HIJRI_SUNSET_CONVENTION_ASTRONOMICAL.refraction_at_horizon_deg;
      snprintf(name, sizeof(name), "moonset_crossing_%s", cases[index].name);
      check_close(name, limb, 0.0, 0.01);
    }
  }
}

/* On crescent-relevant evenings, "the Moon sets after the Sun" and "the
 * Moon's upper limb is above the horizon at sunset" are the same claim.
 * Scoped to Moon age 0-48 h with sunset and moonset available: on gibbous
 * evenings the day's found moonset is the PREVIOUS night's Moon setting
 * before dawn, so the ordering comparison is legitimately unrelated to the
 * sunset-time altitude there (measured: 2738 of 5844 evenings), and an
 * unscoped test would be asserting noise.
 *
 * The sweep is lunation-driven: for each conjunction 2015-2030 it evaluates
 * the five candidate civil dates around it, which contains every evening
 * that can pass the age filter. Verified to produce IDENTICAL counts,
 * mismatches, and guard-band hits to the full 5,844-day-per-city sweep
 * (379/375/374 crescent evenings; measured 2026-08-01) at about a sixth of
 * the cost. The count floor below keeps the scoping from hollowing the
 * test either way. */
static void test_crescent_equivalence_property(void) {
  static const struct {
    double lat, lon, elev;
    const char *name;
  } cities[] = {
      {-(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0, 90.0, "yogyakarta"},
      {-6.2088, 106.8456, 8.0, "jakarta"},
      {21.4225, 39.8262, 240.0, "mecca"},
  };
  size_t index;
  char name[96];

  for (index = 0; index < sizeof(cities) / sizeof(cities[0]); index++) {
    HijriLocation loc = {cities[index].lat, cities[index].lon,
                         cities[index].elev, cities[index].name};
    double jd_start = hijri_jd_from_gregorian(2015, 1, 1.0);
    double jd_end = hijri_jd_from_gregorian(2030, 12, 31.0);
    int crescent = 0, mismatches = 0, guard_band = 0;
    double conjunction = 0.0;
    int conj_search_failures = 0;
    if (hijri_find_next_conjunction(jd_start - 3.0, &conjunction) !=
        HIJRI_EVENT_OK) {
      conj_search_failures++;
      conjunction = jd_end + 3.0; /* skip the sweep; the counter reports it */
    }

    while (conjunction <= jd_end + 2.0) {
      int day_offset;
      for (day_offset = -1; day_offset <= 3; day_offset++) {
        double jd = floor(conjunction) + (double)day_offset + 0.5;
        int gy, gm;
        double gd_frac;
        HijriEveningParameters p;
        if (jd < jd_start || jd > jd_end) {
          continue;
        }
        hijri_gregorian_from_jd(jd, &gy, &gm, &gd_frac);
        p = hijri_compute_evening_parameters(gy, gm, (int)floor(gd_frac),
                                             &loc,
                                             &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
        if (p.sunset_status != HIJRI_EVENT_OK ||
            p.moonset_status != HIJRI_EVENT_OK) {
          continue;
        }
        if (p.moon_age_hours < 0.0 || p.moon_age_hours > 48.0) {
          continue;
        }
        crescent++;
        if (fabs(p.moon_upper_limb_apparent_altitude_deg) < 0.02) {
          guard_band++;
        } else if (p.moonset_after_sunset !=
                   (p.moon_upper_limb_apparent_altitude_deg > 0.0)) {
          mismatches++;
        }
      }
      if (hijri_find_next_conjunction(conjunction + 2.0, &conjunction) !=
          HIJRI_EVENT_OK) {
        conj_search_failures++;
        break;
      }
    }
    snprintf(name, sizeof(name), "equiv_conj_search_failures_%s",
             cities[index].name);
    check_int(name, conj_search_failures, 0);
    snprintf(name, sizeof(name), "equiv_crescent_count_%s",
             cities[index].name);
    check_true(name, crescent >= 350);
    snprintf(name, sizeof(name), "equiv_mismatches_%s", cities[index].name);
    check_int(name, mismatches, 0);
    snprintf(name, sizeof(name), "equiv_guard_band_%s", cities[index].name);
    check_true(name, guard_band <= 2);
  }
}

/* Pedoman Hisab Muhammadiyah (Majelis Tarjih dan Tajdid, 2009), pp. 88-95,
 * worked example: 29 Ramadan 1429 H = 2008-09-29, Yogyakarta (phi -7d48',
 * lambda 110d21', elevation 90 m), printed result h'b = -0d52'03.82".
 *
 * The library's upper-limb quantity omits the book's +Dip credit AND the
 * book's dip-delayed sunset; the two dip effects cancel to ~1', so the
 * library reproduces the printed value directly (measured delta 0.4').
 * The +-3' bound is wide enough for the ephemeris floor and the book's
 * rounding, and tight enough to refute the superseded design that added
 * the dip credit on the altitude side only (that lands 16.7' off).
 * See docs/research/2026-08-01-wujudul-hilal-convention.md. */
/* Task 1 pins hijri_sun_position() against values captured from the
 * pre-refactor header on 2026-08-05, so extracting the nutation term into a
 * shared helper cannot change the solar position. These are printed with
 * %.17g, i.e. round-trip exact for IEEE754 double.
 *
 * The tolerance is 1e-9, not 1e-12, because 1e-12 is a non-portable claim.
 * hijri_sun_position computes L0 = 280.46646 + 36000.76983*T + ..., which
 * reaches 8931.887617 deg at jd_tt 2460322.4 before hijri__norm_deg reduces
 * it. One ulp of that intermediate propagates to 1.933e-12 deg in the
 * returned right ascension. arm64 has FMA in its base ISA and macOS
 * contracts by default, x86-64 does not without -mfma, and that one
 * difference moves the result by exactly that quantum, so a 1e-12 tolerance
 * sits below the smallest difference two architectures can exhibit.
 *
 * Measured on GitHub Actions run 31014887576, macos-latest:
 *   FAIL exact/solar_position_unchanged_ra_2 actual=293.947677491489
 *   expected=293.947677491487 diff=0.000000000002 tol=0.000000000001
 *
 * 1e-9 is about 500x above the 1.933e-12 architecture quantum, and about
 * 5 million times below the 0.00478 deg error a sign or algebra mistake in
 * the shared nutation term would produce, so it still fails loudly for any
 * real defect. .github/workflows/ci.yml already restricts `make baseline`
 * to ubuntu-latest for the same underlying reason, this file now follows
 * that precedent. */
static void test_solar_position_pin(void) {
  HijriSunPosition a = hijri_sun_position(2451545.0);
  HijriSunPosition b = hijri_sun_position(2460322.4);

  check_close("solar_position_unchanged_ra", a.right_ascension_deg,
              281.28235602161232, 1e-9);
  check_close("solar_position_unchanged_dec", a.declination_deg,
              -23.032515829102056, 1e-9);
  check_close("solar_position_unchanged_ra_2", b.right_ascension_deg,
              293.94767749148741, 1e-9);
  check_close("solar_position_unchanged_dec_2", b.declination_deg,
              -21.614342073587583, 1e-9);
}

/* HijriEveningParameters field contracts, one evening where sunset, moonset
 * and the conjunction are all available. Jakarta 2025-03-01 is one of the grid
 * dates tests/test_ephemeris_oracle.c already solves against DE440, so the two
 * Julian Days these assertions read are externally pinned rather than merely
 * self-consistent.
 *
 * THE FIRST ASSERTION IS A GENUINE CROSS-CHECK. It recomputes the selected
 * convention's own crossing target at the reported sunset instant, from the
 * convention's constants and the Sun's distance at that instant, and requires
 * sun_center_geometric_altitude_deg to sit on it. That establishes two separate
 * things: that hijri_find_sunset converged on the target the convention
 * specifies, and that this field reports the same quantity the solver was
 * driving to zero rather than some other altitude.
 *
 * THE OTHER THREE ARE WIRING CHECKS, NOT REPRODUCTIONS, and describing them
 * otherwise would be a false claim. Each is plain arithmetic on jd_sunset_ut,
 * jd_moonset_ut and jd_relevant_conjunction_ut, which the oracle fixtures
 * already pin against DE440. They therefore CANNOT discover an astronomy
 * error, because any error in those instants moves both sides of the
 * comparison identically. What they catch is a field assigned from the wrong
 * variable, a sign flipped, a unit dropped, or a comparison written the wrong
 * way round, which is exactly the class of defect the field comments in
 * hijri.h now promise against.
 *
 * MEASURED MUTATION SENSITIVITY (2026-08-15). The unmutated suite is "570
 * checks, 0 failures", exit 0. Comparing the first assertion against a
 * different convention's target, by reading
 * HIJRI_SUNSET_CONVENTION_ASTRONOMICAL.refraction_at_horizon_deg in place of
 * the Kemenag value the parameters were computed with, fails it, verbatim:
 *   FAIL exact/field_sun_center_altitude_on_convention_target actual=-0.844118173768 expected=-0.835818069952 diff=0.008300103817 tol=0.000000210000
 * The suite went to "570 checks, 1 failures", exit 1. The mutation was
 * reverted. The three wiring checks carry no mutation record of their own,
 * because a mutation of a fixture cannot reach them: they read only the
 * struct's own fields, which is precisely the limitation stated above. */
static void test_evening_field_contracts(void) {
  HijriLocation jakarta = {-6.2088, 106.8456, 0.0, "Jakarta"};
  HijriEveningParameters p = hijri_compute_evening_parameters(
      2025, 3, 1, &jakarta, &HIJRI_SUNSET_CONVENTION_KEMENAG);
  double target;

  check_int("field_sunset_available", p.sunset_status, HIJRI_EVENT_OK);
  check_int("field_moonset_available", p.moonset_status, HIJRI_EVENT_OK);
  if (p.sunset_status != HIJRI_EVENT_OK ||
      p.moonset_status != HIJRI_EVENT_OK) {
    return;
  }

  target =
      -(HIJRI_SUNSET_CONVENTION_KEMENAG.refraction_at_horizon_deg +
        (HIJRI_SUNSET_CONVENTION_KEMENAG.solar_semidiameter_arcsec_at_1au /
         3600.0) /
            hijri_sun_position(hijri_jd_tt_from_ut(p.jd_sunset_ut))
                .distance_au);
  /* 2.1e-7 deg is the residual measured on 2026-08-15 with the bound set to
   * zero to read it off, 1.038e-7 deg, rounded up to leave 2.02x margin. That
   * residual is bisection convergence and nothing else. It is about 100000x
   * above the 1.933e-12 deg architecture quantum documented at
   * test_solar_position_pin above, and about 80000x below the 0.0083 deg by
   * which the astronomical convention's target differs from this one, so the
   * bound still separates the conventions by a wide margin. */
  check_close("field_sun_center_altitude_on_convention_target",
              p.sun_center_geometric_altitude_deg, target, 2.1e-7);

  check_close("field_lag_time_minutes",
              p.lag_time_minutes,
              (p.jd_moonset_ut - p.jd_sunset_ut) * 1440.0, 1e-9);
  check_int("field_conjunction_before_sunset", p.conjunction_before_sunset,
            p.jd_relevant_conjunction_ut < p.jd_sunset_ut);
  check_int("field_moonset_after_sunset", p.moonset_after_sunset,
            p.jd_moonset_ut > p.jd_sunset_ut);
}

/* The geocentric predicate reads the geocentric altitude and no other, on
 * both sides of each threshold, and the field holds that altitude: the
 * Moon's unparallaxed position at sunset, above the topocentric altitude by
 * less than the Moon's greatest horizontal parallax, and NAN with no sunset. */
static void test_geocentric_altitude_predicate(void) {
  const HijriLocalPredicate predicate =
      HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8;
  const double above = 1e-9;
  HijriEveningParameters p = parameters(-40.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0, 0);
  HijriDecisionMargins m;

  p.moon_center_geocentric_altitude_deg = HIJRI_RESEARCH_ALTITUDE_DEG;
  p.geocentric_elongation_deg = HIJRI_RESEARCH_ELONGATION_DEG;
  check_int("geocentric_predicate_on_both_thresholds",
            hijri_local_predicate_evaluate(predicate, &p), 1);
  m = hijri_predicate_margins(predicate, &p);
  check_int("geocentric_margin_altitude_term", (int)m.terms[0].term,
            (int)HIJRI_TERM_MOON_GEOCENTRIC_ALTITUDE);
  check_close("geocentric_margin_altitude_zero", m.terms[0].margin, 0.0, 0.0);
  check_close("geocentric_margin_elongation_zero", m.terms[1].margin, 0.0, 0.0);
  p.moon_center_geocentric_altitude_deg = HIJRI_RESEARCH_ALTITUDE_DEG - above;
  check_int("geocentric_predicate_altitude_below",
            hijri_local_predicate_evaluate(predicate, &p), 0);
  p.moon_center_geocentric_altitude_deg = HIJRI_RESEARCH_ALTITUDE_DEG + above;
  check_int("geocentric_predicate_altitude_above",
            hijri_local_predicate_evaluate(predicate, &p), 1);
  p.geocentric_elongation_deg = HIJRI_RESEARCH_ELONGATION_DEG - above;
  check_int("geocentric_predicate_elongation_below",
            hijri_local_predicate_evaluate(predicate, &p), 0);
  p.geocentric_elongation_deg = HIJRI_RESEARCH_ELONGATION_DEG + above;
  check_int("geocentric_predicate_elongation_above",
            hijri_local_predicate_evaluate(predicate, &p), 1);
  /* A topocentric altitude that passes does not stand in for it. */
  p.moon_center_geometric_altitude_deg = 40.0;
  p.moon_center_geocentric_altitude_deg = HIJRI_RESEARCH_ALTITUDE_DEG - above;
  check_int("geocentric_predicate_ignores_topocentric",
            hijri_local_predicate_evaluate(predicate, &p), 0);

  {
    const HijriLocation jakarta = {-6.2088, 106.8456, 0.0, "Jakarta"};
    const HijriLocation polar = {78.0, 15.0, 0.0, "Longyearbyen"};
    const HijriEveningParameters evening = hijri_compute_evening_parameters(
        2026, 3, 22, &jakarta, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
    const HijriEveningParameters no_sunset = hijri_compute_evening_parameters(
        2026, 6, 21, &polar, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
    const HijriMoonPosition moon =
        hijri_moon_position(hijri_jd_tt_from_ut(evening.jd_sunset_ut));
    const double parallax = evening.moon_center_geocentric_altitude_deg -
                            evening.moon_center_geometric_altitude_deg;
    check_close("geocentric_field_is_the_moon_position",
                evening.moon_center_geocentric_altitude_deg,
                hijri__altitude_deg(moon.right_ascension_deg,
                                    moon.declination_deg, evening.jd_sunset_ut,
                                    &jakarta),
                0.0);
    check_true("geocentric_field_above_topocentric_by_parallax",
               parallax > 0.0 && parallax < 1.05);
    check_int("geocentric_field_no_sunset_status", no_sunset.sunset_status,
              HIJRI_EVENT_NEVER_SETS);
    check_int("geocentric_field_no_sunset_nan",
              isnan(no_sunset.moon_center_geocentric_altitude_deg) != 0, 1);
  }
}

static void test_pedoman_worked_example(void) {
  HijriLocation yogyakarta = {-(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0,
                              90.0, "Yogyakarta"};
  HijriEveningParameters p = hijri_compute_evening_parameters(
      2008, 9, 29, &yogyakarta, &HIJRI_SUNSET_CONVENTION_MUHAMMADIYAH);
  double book_hb = -(52.0 / 60.0 + 3.82 / 3600.0);

  check_int("pedoman_sunset_available", p.sunset_status, HIJRI_EVENT_OK);
  check_close("pedoman_upper_limb_matches_book",
              p.moon_upper_limb_apparent_altitude_deg, book_hb, 3.0 / 60.0);
  check_int("pedoman_conjunction_before_sunset", p.conjunction_before_sunset,
            1);
}

/* Containment bound for the topocentric elongation against Kemenag's published
 * ranges. Measured worst excursion over these rows, printed by the temporary
 * harness in the preceding commit: 0.0106 deg. Bound below is that rounded up to
 * leave roughly 2x margin.
 *
 * The single excursion is explained rather than absorbed. Sabang sits at the
 * elongation MINIMUM in Safar 1445, where in every other row it sits near the
 * maximum, so the residual is the library's own elongation error against DE440
 * rather than a convention difference. The altitude assertion below needs no
 * tolerance at all. */
#define TOL_KEMENAG_PUBLISHED_ELONG_DEG 0.022

/* Kemenag's own published hilal figures, Ephemeris Hisab Rukyat 2023, page
 * 604, table "DAFTAR WAKTU IJTIMAK TINGGI HILAL ELONGASI PENENTU AWAL BULAN
 * HIJRIAH TAHUN 2023 M". Published by Direktorat Urusan Agama Islam dan
 * Pembinaan Syariah, Kementerian Agama RI, 2022.
 *
 * The book's own footnote states the data conforms to the new MABIMS criteria
 * and comes from the Sinkronisasi Data Hisab Taqwim Standar Indonesia held
 * 20-22 October 2021. That footnote is what makes these rows an authority
 * statement rather than one team's calculation.
 *
 * WHY THIS FIXTURE EXISTS ALONGSIDE test_kemenag_official_calendar. That test
 * validates against announced month starts, which are the OUTPUT of Kemenag's
 * method, so it can only check whether the library's predicate agrees with a
 * yes or no. These rows are the INPUTS the decision is made from, so they
 * check the quantities themselves. Both are kept.
 *
 * UNITS ARE AS PRINTED: degrees and decimal arcminutes, with the sign carried
 * in its own field. Converting to decimal degrees here would hide a
 * transcription error that a reader comparing against the page would catch.
 * Row 8's altitude minimum is printed "-00 21,78" with a comma decimal
 * separator, rendered as a period below.
 *
 * DATE IS THE IJTIMAK DATE, WITH ONE EXCEPTION. The published altitude and
 * elongation describe the sunset of the ijtimak day. Sya'ban 1444 shows why
 * that matters: ijtimak Monday 20 February, published altitude below the 3 deg
 * threshold, so Kemenag applied istikmal and the month began Wednesday 22
 * February rather than Tuesday. Sampling the announced start date instead
 * would read the wrong evening and still produce plausible numbers.
 *
 * The exception is Zulqa'dah 1444, row 5, whose printed footnote reads
 * "Posisi hilal pada tanggal 20 Mei 2023 M / 29 Syawal 1444 H". Its ijtimak
 * falls at 22:53 WIB, after sunset, so its figures describe the FOLLOWING
 * evening. The `d` field below carries the evening actually sampled, which is
 * 20 May for that row and the ijtimak date for every other. */
typedef struct {
  int y, m, d;              /* the evening sampled, see note above */
  int alt_lo_sign;
  double alt_lo_deg, alt_lo_min;
  int alt_hi_sign;
  double alt_hi_deg, alt_hi_min;
  double el_lo_deg, el_lo_min;
  double el_hi_deg, el_hi_min;
  const char *name;
} KemenagPublished;

static const KemenagPublished KEMENAG_PUBLISHED_2023[] = {
  {2023,  1, 22,  1,  6, 34.11,  1,  8,  5.57,  7, 48.85,  9, 16.20, "Rajab 1444"},
  {2023,  2, 20,  1,  1, 19.73,  1,  2, 38.94,  4,  4.89,  4, 33.93, "Sya'ban 1444"},
  {2023,  3, 22,  1,  7,  0.32,  1,  8, 43.21,  7, 56.32,  9, 32.41, "Ramadan 1444"},
  {2023,  4, 20,  1,  0, 51.24,  1,  2, 21.39,  1, 28.72,  3,  5.41, "Syawal 1444"},
  {2023,  5, 20,  1,  5, 18.88,  1,  7, 51.44,  8,  3.17,  9, 31.09, "Zulqa'dah 1444"},
  {2023,  6, 18,  1,  0, 11.78,  1,  2, 21.57,  4, 23.93,  4, 56.21, "Zulhijjah 1444"},
  {2023,  7, 18,  1,  5, 21.77,  1,  7, 29.15,  7, 26.68,  8, 34.15, "Muharram 1445"},
  {2023,  8, 16, -1,  0, 21.78,  1,  1, 26.80,  4,  6.38,  4, 28.11, "Safar 1445"},
  {2023,  9, 15,  1,  2, 25.07,  1,  3, 39.75,  3, 14.72,  4, 17.36, "Rabi'ul Awal 1445"},
  {2023, 10, 15,  1,  5,  1.40,  1,  6,  0.40,  6,  5.48,  7, 34.41, "Rabi'ul Akhir 1445"},
  {2023, 11, 13, -1,  2, 21.07, -1,  0, 47.32,  2, 29.16,  2, 49.66, "Jumadal Ula 1445"},
  {2023, 12, 13,  1,  3, 16.27,  1,  4, 50.36,  6,  0.24,  7, 14.31, "Jumadal Akhirah 1445"},
};

/* MEASURED MUTATION SENSITIVITY of the fixture above and of the assertions in
 * test_kemenag_published_quantities().
 *
 * Each mutation below was applied to the source, the suite was rebuilt with
 * `make test` and run, and the FAIL line quoted is what the binary actually
 * printed. Every mutation was reverted afterwards; nothing in this file carries
 * one. The unmutated suite reports "Hijri tests: 539 checks, 0 failures".
 *
 * Coverage: K1 and K3 attack the fixture data, one per quantity, so a corrupted
 * transcription is caught. K2 attacks the altitude CONVENTION, which is the
 * mutation that shows the altitude assertion discriminates rather than merely
 * passing because the ranges are wide. K4 inverts the geocentric counterfactual,
 * proving that asserting a failure is itself an assertion. K5 mis-dates the one
 * footnoted row, proving the ijtimak-date warning above is load-bearing.
 *
 * K1  Rajab 1444 altitude minimum, 6 34.11 -> 8 34.11 (+2 deg).
 *     CAUGHT
 *       FAIL synthetic/kemenag_published_altitude_contained_Rajab 1444 expected=true
 *     Suite went to "Hijri tests: 539 checks, 1 failures", exit 1.
 *
 * K2  The altitude read by the test, p.moon_center_geometric_altitude_deg ->
 *     p.moon_upper_limb_apparent_altitude_deg, i.e. the convention swapped from
 *     centre-geometric to upper-limb apparent.
 *     CAUGHT, and caught in 10 of the 12 rows:
 *       FAIL synthetic/kemenag_published_altitude_contained_Rajab 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Sya'ban 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Ramadan 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Syawal 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Zulqa'dah 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Zulhijjah 1444 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Muharram 1445 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Safar 1445 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Rabi'ul Awal 1445 expected=true
 *       FAIL synthetic/kemenag_published_altitude_contained_Rabi'ul Akhir 1445 expected=true
 *     Suite went to "Hijri tests: 539 checks, 10 failures", exit 1. Only Jumadal
 *     Ula and Jumadal Akhirah 1445 survive the swap, so the published ranges
 *     admit the upper-limb apparent altitude in 2 rows of 12 against 12 of 12
 *     for the shipped centre-geometric quantity. That 10-row margin is the
 *     evidence that the altitude assertion selects a convention.
 *
 * K3  Safar 1445 elongation minimum, 4 6.38 -> 5 6.38 (+1 deg).
 *     CAUGHT
 *       FAIL synthetic/kemenag_published_elongation_contained_Safar 1445 expected=true
 *     Suite went to "Hijri tests: 539 checks, 1 failures", exit 1.
 *
 * K4  The geocentric counterfactual condition, (g < elo || g > ehi) ->
 *     (g >= elo && g <= ehi), i.e. counting the rows that fall INSIDE the
 *     published range instead of outside it.
 *     CAUGHT
 *       FAIL synthetic/kemenag_published_elongation_is_topocentric expected=true
 *     Suite went to "Hijri tests: 539 checks, 1 failures", exit 1. The majority
 *     that holds for the geocentric form falling outside does not hold when
 *     inverted, so the check is measuring the frame and not a tautology.
 *
 * K5  Zulqa'dah 1444 `d` field, 20 -> 19, the ijtimak date rather than the
 *     evening the published figures describe.
 *     CAUGHT twice, once per quantity:
 *       FAIL synthetic/kemenag_published_altitude_contained_Zulqa'dah 1444 expected=true
 *       FAIL synthetic/kemenag_published_elongation_contained_Zulqa'dah 1444 expected=true
 *     Suite went to "Hijri tests: 539 checks, 2 failures", exit 1. The row's
 *     ijtimak falls at 22:53 WIB, after sunset, so 19 May reads an evening
 *     before conjunction. The date exception documented above is therefore
 *     verified rather than asserted. */

/* Degrees and decimal arcminutes to decimal degrees, sign applied to the whole
 * quantity rather than to the degree field, so "-00 21.78" is negative. */
static double kemenag_dm(int sign, double deg, double min) {
  return sign * (deg + min / 60.0);
}

/* Group: the library against Kemenag's own published quantities.
 *
 * The assertion is CONTAINMENT, not agreement with an endpoint, and the reason
 * is the whole design. The published ranges span Indonesia, and the location
 * producing the extreme moves from month to month, so no fixed reference point
 * reproduces the endpoints. Sabang is inside Indonesia, so if the library
 * computes the same quantity Kemenag publishes, the library's value at Sabang
 * must lie between the published minimum and maximum. That argument needs no
 * assumption about where the endpoints are evaluated.
 *
 * An earlier analysis fitted one reference location to the published maxima and
 * concluded from the RMS that the library's centre-geometric altitude fits
 * worst and that Kemenag's altitude is mar'i. Containment reverses that
 * conclusion, and containment is the sounder test because the fit assumed a
 * fixed extreme location that does not exist. The record is kept here so the
 * fit is not attempted again.
 *
 * The geocentric check asserts a FAILURE on purpose. Kemenag's published
 * elongation is topocentric, and asserting that the geocentric form falls
 * outside the published ranges pins that as a measured fact rather than a
 * citation. It is the check that would catch a future simplification of
 * HIJRI_PREDICATE_MABIMS_2021 to the geocentric elongation. */
static void test_kemenag_published_quantities(void) {
  HijriLocation sabang = {5.8926, 95.3238, 10.0, "Sabang"};
  size_t n = sizeof(KEMENAG_PUBLISHED_2023) / sizeof(KEMENAG_PUBLISHED_2023[0]);
  size_t i;
  int geo_outside = 0;

  for (i = 0; i < n; i++) {
    const KemenagPublished *r = &KEMENAG_PUBLISHED_2023[i];
    HijriEveningParameters p = hijri_compute_evening_parameters(
        r->y, r->m, r->d, &sabang, &HIJRI_SUNSET_CONVENTION_KEMENAG);
    double alo = kemenag_dm(r->alt_lo_sign, r->alt_lo_deg, r->alt_lo_min);
    double ahi = kemenag_dm(r->alt_hi_sign, r->alt_hi_deg, r->alt_hi_min);
    double elo = kemenag_dm(1, r->el_lo_deg, r->el_lo_min);
    double ehi = kemenag_dm(1, r->el_hi_deg, r->el_hi_min);
    char label[96];
    double a, e, g;

    check_int("kemenag_published_sunset_available", p.sunset_status,
              HIJRI_EVENT_OK);
    if (p.sunset_status != HIJRI_EVENT_OK) {
      continue;
    }
    a = p.moon_center_geometric_altitude_deg;
    e = p.topocentric_elongation_deg;
    g = p.geocentric_elongation_deg;

    /* Altitude, exact containment. No tolerance: this separates the candidate
     * conventions, since adding the Moon's semidiameter or refraction pushes
     * rows outside these same ranges. */
    sprintf(label, "kemenag_published_altitude_contained_%s", r->name);
    check_true(label, a >= alo && a <= ahi);

    /* Topocentric elongation, containment within the measured bound. */
    sprintf(label, "kemenag_published_elongation_contained_%s", r->name);
    check_true(label, e >= elo - TOL_KEMENAG_PUBLISHED_ELONG_DEG &&
                          e <= ehi + TOL_KEMENAG_PUBLISHED_ELONG_DEG);

    if (g < elo || g > ehi) {
      geo_outside++;
    }
  }

  /* The geocentric form must fall outside the published range in the MAJORITY
   * of rows. Stated as a majority rather than a count so this does not become a
   * transcription of one run's output. */
  check_true("kemenag_published_elongation_is_topocentric",
             (size_t)geo_outside * 2 > n);
}

/* Official Kemenag month starts, Kalender Hijriah Indonesia 2024-2026
 * (Rajab 1445 through Rajab 1448), Ditjen Bimas Islam.
 *
 * Provenance: transcriptions of the official releases (al-habib.info,
 * cross-checked against detik.com's independent transcription for the two
 * astronomically surprising months), validated BEFORE measurement against
 * seven independently documented government announcements (Ramadan and
 * Syawal 1445, Ramadan and Syawal 1446, Ramadan 1447, Dzulhijjah 1447,
 * Muharram 1448) -- all seven match. Residual risk: a never-announced month
 * mis-transcribed identically by both sources; retrieving the official PDF
 * from the simbi.kemenag.go.id flipbook would close it. Full analysis:
 * docs/research/2026-08-01-kemenag-reference.md.
 *
 * What these tests claim, and deliberately do not claim: the library's
 * single-point MABIMS 2021 predicate is NEVER one day early against the
 * official calendar (0/37, asserted exactly, under both the shipped
 * topocentric-elongation reading and the geocentric reading Kemenag's
 * operational numbers pin), and it supports at least 33/37 official starts
 * at Indonesia's westernmost point. It does NOT reproduce the calendar
 * exactly: two Rajab starts sit ~0.85 deg below the altitude criterion at
 * the westernmost point under every convention tested. Floors are >= so a
 * genuine ephemeris improvement cannot fail the suite; never-early is
 * asserted as equality because it is the claim that matters.
 *
 * topo_ok calls hijri_local_predicate_evaluate(HIJRI_PREDICATE_MABIMS_2021,
 * &p) directly, so this fixture exercises the library's own predicate
 * rather than a copy of it. geo_ok stays inline because no predicate offers
 * the geocentric-elongation variant this fixture also checks, and its two
 * literals were replaced with HIJRI_MABIMS_2021_ALTITUDE_DEG and
 * HIJRI_MABIMS_2021_ELONGATION_DEG so it cannot drift from the criterion it
 * varies either. Confirmed the switch to hijri_local_predicate_evaluate
 * changed none of support_topo, support_geo, early_topo or early_geo from
 * their prior values (33, 34, 0, 0), so the inline copy and the predicate
 * agreed.
 *
 * Mutation-tested on 2026-08-01: shifting one fixture date by one day
 * fails both never-early checks (actual=1); raising the altitude
 * threshold to 4.0 fails both support floors (support drops to 31).
 * Reverting either restores 475 checks, 0 failures.
 *
 * Mutation-tested on 2026-08-15: raising HIJRI_MABIMS_2021_ALTITUDE_DEG
 * from 3.0 to 4.0 in hijri.h fails both support floors, confirming this
 * fixture now guards the constant through the predicate rather than a
 * hardcoded copy. Reverted, original state restored. Observed FAIL lines:
 *
 *   FAIL synthetic/kemenag_support_floor_topocentric expected=true
 *   FAIL synthetic/kemenag_support_floor_geocentric expected=true */
static const int KEMENAG_STARTS[][3] = {
    {2024, 1, 13},  {2024, 2, 11}, {2024, 3, 12}, {2024, 4, 10},
    {2024, 5, 10},  {2024, 6, 8},  {2024, 7, 7},  {2024, 8, 6},
    {2024, 9, 5},   {2024, 10, 4}, {2024, 11, 3}, {2024, 12, 3},
    {2025, 1, 1},   {2025, 1, 31}, {2025, 3, 1},  {2025, 3, 31},
    {2025, 4, 29},  {2025, 5, 28}, {2025, 6, 27}, {2025, 7, 26},
    {2025, 8, 25},  {2025, 9, 23}, {2025, 10, 23}, {2025, 11, 22},
    {2025, 12, 21}, {2026, 1, 20}, {2026, 2, 19}, {2026, 3, 21},
    {2026, 4, 19},  {2026, 5, 18}, {2026, 6, 16}, {2026, 7, 16},
    {2026, 8, 14},  {2026, 9, 13}, {2026, 10, 12}, {2026, 11, 11},
    {2026, 12, 10}};
static void test_kemenag_official_calendar(void) {
  HijriLocation sabang = {5.8926, 95.3238, 10.0, "Sabang"};
  const size_t total = sizeof(KEMENAG_STARTS) / sizeof(KEMENAG_STARTS[0]);
  size_t index;
  int support_topo = 0, support_geo = 0;
  int early_topo = 0, early_geo = 0;

  for (index = 0; index < total; index++) {
    double start_jd = floor(hijri_jd_from_gregorian(KEMENAG_STARTS[index][0],
                                                    KEMENAG_STARTS[index][1],
                                                    (double)KEMENAG_STARTS[index][2]));
    int offset;
    for (offset = 1; offset <= 2; offset++) {
      int gy, gm;
      double gd_frac;
      HijriEveningParameters p;
      int topo_ok, geo_ok;
      hijri_gregorian_from_jd(start_jd - (double)offset + 0.5, &gy, &gm,
                              &gd_frac);
      p = hijri_compute_evening_parameters(gy, gm, (int)floor(gd_frac),
                                           &sabang,
                                           &HIJRI_SUNSET_CONVENTION_KEMENAG);
      if (p.sunset_status != HIJRI_EVENT_OK) {
        continue;
      }
      topo_ok = hijri_local_predicate_evaluate(HIJRI_PREDICATE_MABIMS_2021, &p);
      geo_ok = (p.moon_center_geometric_altitude_deg >=
                    HIJRI_MABIMS_2021_ALTITUDE_DEG &&
                p.geocentric_elongation_deg >=
                    HIJRI_MABIMS_2021_ELONGATION_DEG);
      if (offset == 1) {
        support_topo += topo_ok;
        support_geo += geo_ok;
      } else {
        early_topo += topo_ok;
        early_geo += geo_ok;
      }
    }
  }

  check_int("kemenag_never_early_topocentric", early_topo, 0);
  check_int("kemenag_never_early_geocentric", early_geo, 0);
  check_true("kemenag_support_floor_topocentric", support_topo >= 33);
  check_true("kemenag_support_floor_geocentric", support_geo >= 34);

  /* The convention pin. For the 28 Feb 2025 itsbat, Kemenag announced
   * elongation across Indonesia up to 6 deg 24.14 min = 6.4023 deg. At the
   * westernmost point this library computes geocentric 6.3952 (0.43 arcmin
   * from the announcement) while topocentric is a full degree away --
   * Kemenag's operational elongation is geocentric. Kept as a living check
   * so ephemeris drift or a convention regression surfaces here. */
  {
    HijriEveningParameters pin = hijri_compute_evening_parameters(
        2025, 2, 28, &sabang, &HIJRI_SUNSET_CONVENTION_KEMENAG);
    check_close("kemenag_pin_geocentric_matches_announcement",
                pin.geocentric_elongation_deg, 6.4023, 0.05);
    check_true("kemenag_pin_topocentric_is_far_below",
               pin.topocentric_elongation_deg < 5.5);
  }
}

/* Official Muhammadiyah month starts of the wujudul-hilal era, from the
 * primary sources: the annual Maklumat PP Muhammadiyah documents
 * (muhammadiyah.or.id) setting Ramadan, Syawal, and Zulhijah for
 * 1443-1446 H. No transcription layer -- these dates ARE the official
 * announcements. Full analysis and the published hisab pins:
 * docs/research/2026-08-01-muhammadiyah-reference.md.
 *
 * SCOPE BOUNDARY, do not extend: Muhammadiyah used hisab hakiki wujudul
 * hilal through the END of 1446 H and switched to KHGT (a different,
 * global criterion) from 1447 H. Dates from 1447 H onward must never be
 * added to this fixture under HIJRI_PREDICATE_WUJUDUL_HILAL.
 *
 * Asserted as EQUALITIES (support == 12, early == 0), unlike the Kemenag
 * fixture's floors: the measured score is perfect and the tightest margin
 * in the set is ~0.9 deg (the 2024-03-10 razor case: published +0 deg
 * 56' 28", our upper-limb quantity +1.06 deg) -- any change that flips
 * these is a regression this fixture exists to catch. The set includes
 * three 30-day negatives (belum wujud) and covers both failure modes of
 * the criterion (Moon below horizon; ijtimak after the decision evening).
 *
 * Mutation-tested on 2026-08-01: shifting one start date by one day fails
 * muh_never_early (actual=1); raising the predicate's limb threshold to
 * 1.5 deg fails muh_official_starts_supported (actual=10) and the razor
 * pin muh_maklumat_2024_03_10 (actual=0). Reverting either restores
 * 485 checks, 0 failures. */
static const int MUH_STARTS[][3] = {
    {2022, 4, 2},  {2022, 5, 2},  {2022, 6, 30},
    {2023, 3, 23}, {2023, 4, 21}, {2023, 6, 19},
    {2024, 3, 11}, {2024, 4, 10}, {2024, 6, 8},
    {2025, 3, 1},  {2025, 3, 31}, {2025, 5, 28}};
static void test_muhammadiyah_official_calendar(void) {
  /* Decision evenings whose Maklumat publishes an explicit altitude and
   * wujud/belum-wujud verdict (altitudes quoted in the research note). */
  static const struct {
    int y, m, d, wujud;
    const char *name;
  } MUH_PINS[] = {
      {2022, 4, 1, 1, "muh_maklumat_2022_04_01"},
      {2022, 5, 1, 1, "muh_maklumat_2022_05_01"},
      {2022, 6, 29, 1, "muh_maklumat_2022_06_29"},
      {2024, 3, 10, 1, "muh_maklumat_2024_03_10"},
      {2024, 6, 6, 0, "muh_maklumat_2024_06_06"},
      {2025, 2, 28, 1, "muh_maklumat_2025_02_28"},
      {2025, 3, 29, 0, "muh_maklumat_2025_03_29"},
      {2025, 5, 27, 1, "muh_maklumat_2025_05_27"}};
  HijriLocation yogyakarta = {-(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0,
                              90.0, "Yogyakarta"};
  size_t index;
  int support = 0, early = 0;

  for (index = 0; index < sizeof(MUH_STARTS) / sizeof(MUH_STARTS[0]);
       index++) {
    double start_jd = floor(hijri_jd_from_gregorian(
        MUH_STARTS[index][0], MUH_STARTS[index][1],
        (double)MUH_STARTS[index][2]));
    int offset;
    for (offset = 1; offset <= 2; offset++) {
      int gy, gm;
      double gd_frac;
      HijriMonthDecision decision;
      hijri_gregorian_from_jd(start_jd - (double)offset + 0.5, &gy, &gm,
                              &gd_frac);
      decision = hijri_evaluate_evening(gy, gm, (int)floor(gd_frac),
                                        &yogyakarta,
                                        HIJRI_PREDICATE_WUJUDUL_HILAL);
      if (decision.parameters.sunset_status != HIJRI_EVENT_OK) {
        continue;
      }
      if (offset == 1) {
        support += decision.month_starts_next_day;
      } else {
        early += decision.month_starts_next_day;
      }
    }
  }
  check_int("muh_official_starts_supported", support, 12);
  check_int("muh_never_early", early, 0);

  for (index = 0; index < sizeof(MUH_PINS) / sizeof(MUH_PINS[0]); index++) {
    HijriMonthDecision decision = hijri_evaluate_evening(
        MUH_PINS[index].y, MUH_PINS[index].m, MUH_PINS[index].d, &yogyakarta,
        HIJRI_PREDICATE_WUJUDUL_HILAL);
    check_int(MUH_PINS[index].name, decision.month_starts_next_day,
              MUH_PINS[index].wujud);
  }
}


/* Counts, for a table of official month starts, how many the predicate
 * supports and how many it would have started a day early. For each start
 * S the decision evening is S-1, and S-2 is the evening before it. An
 * evening without a sunset is skipped, the same rule the Kemenag and
 * Muhammadiyah fixtures above apply inline. */
static void count_start_support(const int (*starts)[3], size_t total,
                                const HijriLocation *loc,
                                HijriLocalPredicate predicate, int *support,
                                int *early) {
  size_t index;
  *support = 0;
  *early = 0;
  for (index = 0; index < total; index++) {
    double start_jd = floor(hijri_jd_from_gregorian(
        starts[index][0], starts[index][1], (double)starts[index][2]));
    int offset;
    for (offset = 1; offset <= 2; offset++) {
      int gy, gm;
      double gd_frac;
      HijriMonthDecision decision;
      hijri_gregorian_from_jd(start_jd - (double)offset + 0.5, &gy, &gm,
                              &gd_frac);
      decision = hijri_evaluate_evening(gy, gm, (int)floor(gd_frac), loc,
                                        predicate);
      if (decision.parameters.sunset_status != HIJRI_EVENT_OK) {
        continue;
      }
      if (offset == 1) {
        *support += decision.month_starts_next_day;
      } else {
        *early += decision.month_starts_next_day;
      }
    }
  }
}

/* Egypt: every month start Dar al-Ifta al-Misriyya announced that a source
 * gives, Ramadan 1436 to Jumada al-Akhira 1448.
 *
 * Provenance: Dar al-Ifta's own statements on dar-alifta.org from Rajab 1437,
 * and press reports of its announcements for 1436 H. Each date, its source
 * and its quoted wording are in docs/research/2026-11-18-egypt-dar-al-ifta.md.
 * Months no source gives are left out, never inferred.
 *
 * The entry computes the conjunction before sunset and the Moon setting after
 * the Sun at Cairo, and Dar al-Ifta announces after sighting. Against the
 * announcements the entry starts some months a day early, 13 of 94 here.
 *
 * Mutation record, run on 2026-11-30:
 * The registry row's predicate set back to HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA.
 * Observed:
 *      FAIL exact/egypt_supported_matches_entry actual=60 expected=93
 *      FAIL exact/egypt_early_count actual=0 expected=13
 *      FAIL synthetic/egypt_computed_2025_03_31 expected=true
 *      FAIL exact/authority_egypt_predicate actual=7 expected=5
 *      FAIL exact/authority_egypt_supported_matches_fixture actual=60 expected=93
 *      Hijri tests: 3499 checks, 5 failures
 * Reverting restores 3499 checks with 0 failures. */
static const int EGYPT_STARTS[][3] = {
    {2015, 6, 18}, {2015, 7, 17}, {2015, 9, 15}, {2016, 4, 8},
    {2016, 5, 8}, {2016, 6, 6}, {2016, 7, 6}, {2016, 9, 3},
    {2016, 10, 31}, {2016, 11, 30}, {2017, 3, 29}, {2017, 4, 27},
    {2017, 5, 27}, {2017, 6, 25}, {2017, 7, 24}, {2017, 8, 23},
    {2017, 10, 21}, {2017, 11, 20}, {2018, 4, 17}, {2018, 5, 17},
    {2018, 6, 15}, {2018, 8, 12}, {2018, 9, 11}, {2018, 11, 9},
    {2019, 3, 8}, {2019, 4, 7}, {2019, 5, 6}, {2019, 6, 5},
    {2019, 7, 4}, {2019, 8, 2}, {2019, 9, 30}, {2019, 12, 27},
    {2020, 2, 25}, {2020, 4, 24}, {2020, 5, 24}, {2020, 7, 22},
    {2020, 9, 18}, {2021, 2, 13}, {2021, 3, 14}, {2021, 4, 13},
    {2021, 5, 13}, {2021, 6, 12}, {2021, 7, 11}, {2021, 9, 8},
    {2022, 2, 2}, {2022, 3, 4}, {2022, 4, 2}, {2022, 5, 2},
    {2022, 6, 1}, {2022, 6, 30}, {2022, 8, 28}, {2022, 9, 27},
    {2022, 12, 25}, {2023, 1, 23}, {2023, 2, 21}, {2023, 3, 23},
    {2023, 4, 21}, {2023, 6, 19}, {2023, 7, 19}, {2023, 8, 17},
    {2023, 10, 16}, {2023, 11, 15}, {2024, 1, 13}, {2024, 2, 11},
    {2024, 3, 11}, {2024, 4, 10}, {2024, 6, 7}, {2024, 7, 7},
    {2024, 8, 6}, {2024, 9, 4}, {2025, 1, 1}, {2025, 1, 31},
    {2025, 3, 1}, {2025, 3, 31}, {2025, 4, 29}, {2025, 5, 28},
    {2025, 6, 26}, {2025, 7, 26}, {2025, 8, 24}, {2025, 9, 23},
    {2025, 10, 23}, {2025, 11, 22}, {2025, 12, 21}, {2026, 1, 20},
    {2026, 2, 19}, {2026, 3, 20}, {2026, 4, 19}, {2026, 5, 18},
    {2026, 6, 16}, {2026, 7, 15}, {2026, 8, 14}, {2026, 9, 13},
    {2026, 10, 12}, {2026, 11, 11}};
static void test_egypt_official_calendar(void) {
  const HijriAuthorityEntry *e =
      hijri_authority_get(HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA);
  const size_t total = sizeof(EGYPT_STARTS) / sizeof(EGYPT_STARTS[0]);
  HijriAnnouncedStart announced[1] = {{{2025, 3, 31}, 1446, 10}};
  HijriEveningParameters p;
  HijriDecisionMargins m;
  HijriDate got;
  int support, early;

  check_true("egypt_entry_present", e != 0);
  if (e == 0) {
    return;
  }
  count_start_support(EGYPT_STARTS, total, &e->reference, e->predicate,
                      &support, &early);
  check_int("egypt_supported_matches_entry", support, e->validated_supported);
  check_int("egypt_total_matches_entry", (int)total, e->validated_total);
  check_int("egypt_early_count", early, 13);

  /* Real Cairo evenings for the entry's rule. 2015-06-16: conjunction before
   * sunset, Moon sets first. 2015-07-15: conjunction after sunset. */
  check_int("egypt_entry_passes_2015_06_17",
            hijri_evaluate_evening(2015, 6, 17, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
  check_int("egypt_entry_moonset_first_2015_06_16",
            hijri_evaluate_evening(2015, 6, 16, &e->reference, e->predicate)
                .month_starts_next_day,
            0);
  check_int("egypt_entry_conjunction_after_2015_07_15",
            hijri_evaluate_evening(2015, 7, 15, &e->reference, e->predicate)
                .month_starts_next_day,
            0);

  /* Real Cairo evenings on each side of the age threshold. */
  check_int("egypt_age_above_2015_07_16",
            hijri_evaluate_evening(2015, 7, 16, &e->reference,
                                   HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA)
                .month_starts_next_day,
            1);
  check_int("egypt_age_below_2017_06_24",
            hijri_evaluate_evening(2017, 6, 24, &e->reference,
                                   HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA)
                .month_starts_next_day,
            0);
  /* No real evening falls within a minute of the lag threshold once the
   * Moon is old enough, so the lag edge is fabricated. */
  p = parameters(0.0, 0.0, 0.0, 0.0, 20.0, 0.5, 1, 1);
  check_int("egypt_lag_half_minute_passes",
            hijri_local_predicate_evaluate(HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA, &p), 1);
  m = hijri_predicate_margins(HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA, &p);
  check_int("egypt_margin_terms", m.count, 2);
  check_true("egypt_margin_terms_pass",
             m.terms[0].passes && m.terms[1].passes);
  check_close("egypt_margin_age_at_moonset", m.terms[1].value,
              20.0 + 0.5 / 60.0, 1e-12);
  p.lag_time_minutes = 0.0;
  check_int("egypt_lag_zero_fails",
            hijri_local_predicate_evaluate(HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA, &p), 0);

  /* An announcement the rule misses moves the date. Dar al-Ifta began
   * Shawwal 1446 on 2025-03-31, a day after the rule. */
  check_int("egypt_computed_status_2025_03_31",
            (int)hijri_authority_from_gregorian(
                HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, 2025, 3, 31, &got),
            (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
  check_true("egypt_computed_2025_03_31",
             got.year == 1446 && got.month == 10 && got.day == 2);
  check_int("egypt_announced_status_2025_03_31",
            (int)hijri_authority_from_gregorian_announced(
                HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, announced, 1, 2025, 3, 31,
                &got),
            (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
  check_true("egypt_announced_2025_03_31",
             got.year == 1446 && got.month == 10 && got.day == 1);
}

/* Pakistan: every Ramadan, Shawwal and Dhu al-Hijjah start the Central
 * Ruet-e-Hilal Committee announced, Ramadan 1436 to Dhu al-Hijjah 1447.
 *
 * Provenance: the "Pakistan" rows of STARTS in the program under "Fixtures" of
 * docs/research/2026-11-30-sighting-countries-alignment.md, copied in the
 * same order. The unofficial Peshawar committee's days are not scored.
 *
 * The entry is Yallop's zone A or B at Islamabad, and the committee decides by
 * sighting. The rule gives the announced day on 33 of the 36 starts and none
 * a day early. See docs/research/2026-12-10-pakistan-bangladesh-yallop.md.
 *
 * Mutation record, run on 2026-12-10:
 * The two registry rows' predicates swapped, Pakistan on HIJRI_PREDICATE_YALLOP_A
 * and Bangladesh on HIJRI_PREDICATE_YALLOP_A_OR_B.
 * Observed:
 *      FAIL exact/pakistan_supported_matches_entry actual=29 expected=33
 *      FAIL exact/bangladesh_early_count actual=7 expected=1
 *      FAIL exact/authority_pakistan_predicate actual=8 expected=9
 *      FAIL exact/authority_bangladesh_predicate actual=9 expected=8
 *      FAIL exact/authority_pakistan_supported_matches_fixture actual=29 expected=33
 *      Hijri tests: 3971 checks, 5 failures
 * Swapping back restores 3971 checks with 0 failures. */
static const int PAKISTAN_STARTS[][3] = {
    {2015, 6, 19}, {2015, 7, 18}, {2015, 9, 16}, {2016, 6, 7},
    {2016, 7, 6}, {2016, 9, 4}, {2017, 5, 28}, {2017, 6, 26},
    {2017, 8, 24}, {2018, 5, 17}, {2018, 6, 16}, {2018, 8, 13},
    {2019, 5, 7}, {2019, 6, 5}, {2019, 8, 3}, {2020, 4, 25},
    {2020, 5, 24}, {2020, 7, 23}, {2021, 4, 14}, {2021, 5, 13},
    {2021, 7, 12}, {2022, 4, 3}, {2022, 5, 3}, {2022, 7, 1},
    {2023, 3, 23}, {2023, 4, 22}, {2023, 6, 20}, {2024, 3, 12},
    {2024, 4, 10}, {2024, 6, 8}, {2025, 3, 2}, {2025, 3, 31},
    {2025, 5, 29}, {2026, 2, 19}, {2026, 3, 21}, {2026, 5, 18}};

/* Bangladesh: every Ramadan, Shawwal and Dhu al-Hijjah start the National
 * Moon Sighting Committee announced, Ramadan 1436 to Dhu al-Hijjah 1447.
 *
 * Provenance: the "Bangladesh" rows of STARTS in the program under "Fixtures"
 * of docs/research/2026-11-30-sighting-countries-alignment.md, copied in the
 * same order.
 *
 * The entry is Yallop's zone A at Dhaka, and the committee decides by
 * sighting. The rule gives the announced day on 35 of the 36 starts and
 * starts 1 a day early. See docs/research/2026-12-10-pakistan-bangladesh-yallop.md. */
static const int BANGLADESH_STARTS[][3] = {
    {2015, 6, 19}, {2015, 7, 18}, {2015, 9, 16}, {2016, 6, 7},
    {2016, 7, 7}, {2016, 9, 4}, {2017, 5, 28}, {2017, 6, 26},
    {2017, 8, 24}, {2018, 5, 18}, {2018, 6, 16}, {2018, 8, 13},
    {2019, 5, 7}, {2019, 6, 5}, {2019, 8, 3}, {2020, 4, 25},
    {2020, 5, 25}, {2020, 7, 23}, {2021, 4, 14}, {2021, 5, 14},
    {2021, 7, 12}, {2022, 4, 3}, {2022, 5, 3}, {2022, 7, 1},
    {2023, 3, 24}, {2023, 4, 22}, {2023, 6, 20}, {2024, 3, 12},
    {2024, 4, 11}, {2024, 6, 8}, {2025, 3, 2}, {2025, 3, 31},
    {2025, 5, 29}, {2026, 2, 19}, {2026, 3, 21}, {2026, 5, 19}};

static void test_pakistan_official_calendar(void) {
  const HijriAuthorityEntry *e =
      hijri_authority_get(HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL);
  const size_t total = sizeof(PAKISTAN_STARTS) / sizeof(PAKISTAN_STARTS[0]);
  HijriAnnouncedStart announced[1] = {{{2016, 7, 6}, 1437, 10}};
  HijriDate got;
  int support, early;

  check_true("pakistan_entry_present", e != 0);
  if (e == 0) {
    return;
  }
  count_start_support(PAKISTAN_STARTS, total, &e->reference, e->predicate,
                      &support, &early);
  check_int("pakistan_supported_matches_entry", support, e->validated_supported);
  check_int("pakistan_total_matches_entry", (int)total, e->validated_total);
  check_int("pakistan_early_count", early, 0);

  /* Real Islamabad evenings. The committee began Ramadan 1437 on 2016-06-07:
   * the evening before passes zone A or B and the one before that fails. */
  check_int("pakistan_entry_passes_2016_06_06",
            hijri_evaluate_evening(2016, 6, 6, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
  check_int("pakistan_entry_fails_2016_06_05",
            hijri_evaluate_evening(2016, 6, 5, &e->reference, e->predicate)
                .month_starts_next_day,
            0);

  /* An announcement the rule misses moves the date. The committee began
   * Shawwal 1437 on 2016-07-06, a day after the rule. */
  check_int("pakistan_computed_status_2016_07_06",
            (int)hijri_authority_from_gregorian(
                HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, 2016, 7, 6, &got),
            (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
  check_true("pakistan_computed_2016_07_06",
             got.year == 1437 && got.month == 9 && got.day == 30);
  check_int("pakistan_announced_status_2016_07_06",
            (int)hijri_authority_from_gregorian_announced(
                HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, announced, 1, 2016, 7,
                6, &got),
            (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
  check_true("pakistan_announced_2016_07_06",
             got.year == 1437 && got.month == 10 && got.day == 1);
}

static void test_bangladesh_official_calendar(void) {
  const HijriAuthorityEntry *e =
      hijri_authority_get(HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING);
  const size_t total = sizeof(BANGLADESH_STARTS) / sizeof(BANGLADESH_STARTS[0]);
  int support, early;

  check_true("bangladesh_entry_present", e != 0);
  if (e == 0) {
    return;
  }
  count_start_support(BANGLADESH_STARTS, total, &e->reference, e->predicate,
                      &support, &early);
  check_int("bangladesh_supported_matches_entry", support,
            e->validated_supported);
  check_int("bangladesh_total_matches_entry", (int)total, e->validated_total);
  check_int("bangladesh_early_count", early, 1);

  /* Real Dhaka evenings. The committee began Ramadan 1436 on 2015-06-19: the
   * evening before passes zone A and the one before that fails. 2018-05-16
   * passes too, a day before the committee's start of 2018-05-18. */
  check_int("bangladesh_entry_passes_2015_06_18",
            hijri_evaluate_evening(2015, 6, 18, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
  check_int("bangladesh_entry_fails_2015_06_17",
            hijri_evaluate_evening(2015, 6, 17, &e->reference, e->predicate)
                .month_starts_next_day,
            0);
  check_int("bangladesh_entry_early_2018_05_16",
            hijri_evaluate_evening(2018, 5, 16, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
}

/* Morocco: every Ramadan, Shawwal and Dhu al-Hijjah start the Ministry of
 * Habous and Islamic Affairs announced, Ramadan 1436 to Dhu al-Hijjah 1447.
 *
 * Provenance: the 36 rows of the final table of
 * docs/research/2026-12-10-round3-fixtures/morocco.md, the gregorian column,
 * copied in the same order. See docs/research/2026-12-10-round3-countries.md.
 *
 * The entry is Yallop's zone A or B at Agadir, and Morocco decides by
 * sighting. The rule gives the announced day on 34 of the 36 starts, starts
 * 1 a day early and 1 a day late.
 *
 * Mutation record, run on 2026-12-10:
 * The registry row's predicate changed to HIJRI_PREDICATE_YALLOP_A.
 * Observed:
 *      FAIL exact/morocco_supported_matches_entry actual=28 expected=35
 *      FAIL exact/morocco_early_count actual=0 expected=1
 *      FAIL exact/morocco_entry_passes_2015_06_17 actual=0 expected=1
 *      FAIL exact/authority_morocco_predicate actual=8 expected=9
 *      FAIL exact/authority_morocco_supported_matches_fixture actual=28 expected=35
 *      Hijri tests: 4001 checks, 5 failures
 * Changing it back restores 4001 checks with 0 failures. */
static const int MOROCCO_STARTS[][3] = {
    {2015, 6, 18}, {2015, 7, 18}, {2015, 9, 15}, {2016, 6, 7},
    {2016, 7, 6}, {2016, 9, 3}, {2017, 5, 27}, {2017, 6, 26},
    {2017, 8, 23}, {2018, 5, 17}, {2018, 6, 15}, {2018, 8, 13},
    {2019, 5, 7}, {2019, 6, 5}, {2019, 8, 3}, {2020, 4, 25},
    {2020, 5, 24}, {2020, 7, 22}, {2021, 4, 14}, {2021, 5, 13},
    {2021, 7, 12}, {2022, 4, 3}, {2022, 5, 2}, {2022, 7, 1},
    {2023, 3, 23}, {2023, 4, 22}, {2023, 6, 20}, {2024, 3, 12},
    {2024, 4, 10}, {2024, 6, 8}, {2025, 3, 2}, {2025, 3, 31},
    {2025, 5, 29}, {2026, 2, 19}, {2026, 3, 20}, {2026, 5, 18}};

static void test_morocco_official_calendar(void) {
  const HijriAuthorityEntry *e =
      hijri_authority_get(HIJRI_AUTHORITY_MOROCCO_HABOUS);
  const size_t total = sizeof(MOROCCO_STARTS) / sizeof(MOROCCO_STARTS[0]);
  HijriAnnouncedStart announced[1] = {{{2026, 3, 20}, 1447, 10}};
  HijriDate got;
  int support, early;

  check_true("morocco_entry_present", e != 0);
  if (e == 0) {
    return;
  }
  count_start_support(MOROCCO_STARTS, total, &e->reference, e->predicate,
                      &support, &early);
  check_int("morocco_supported_matches_entry", support, e->validated_supported);
  check_int("morocco_total_matches_entry", (int)total, e->validated_total);
  check_int("morocco_early_count", early, 1);

  /* Real Agadir evenings. The Ministry began Ramadan 1436 on 2015-06-18: the
   * evening before passes zone A or B and the one before that fails. */
  check_int("morocco_entry_passes_2015_06_17",
            hijri_evaluate_evening(2015, 6, 17, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
  check_int("morocco_entry_fails_2015_06_16",
            hijri_evaluate_evening(2015, 6, 16, &e->reference, e->predicate)
                .month_starts_next_day,
            0);

  /* An announcement the rule misses moves the date. The Ministry began
   * Shawwal 1447 on 2026-03-20, a day before the rule. */
  check_int("morocco_computed_status_2026_03_20",
            (int)hijri_authority_from_gregorian(
                HIJRI_AUTHORITY_MOROCCO_HABOUS, 2026, 3, 20, &got),
            (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
  check_true("morocco_computed_2026_03_20",
             got.year == 1447 && got.month == 9 && got.day == 30);
  check_int("morocco_announced_status_2026_03_20",
            (int)hijri_authority_from_gregorian_announced(
                HIJRI_AUTHORITY_MOROCCO_HABOUS, announced, 1, 2026, 3, 20,
                &got),
            (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
  check_true("morocco_announced_2026_03_20",
             got.year == 1447 && got.month == 10 && got.day == 1);
}

/* Ghana: every Ramadan, Shawwal and Dhu al-Hijjah start the Office of the
 * National Chief Imam announced that a source records, 18 of the 36 starts
 * from Ramadan 1436 to Dhu al-Hijjah 1447, including 2 Dhu al-Hijjah starts.
 *
 * Provenance: the 18 rows of the final table of
 * docs/research/2026-12-11-round6-fixtures/ghana.md, the gregorian column,
 * copied in the same order. See docs/research/2026-12-11-round7-countries.md.
 *
 * The entry is MABIMS 2021 at Accra, and Ghana decides by sighting. The rule
 * gives the announced day on 17 of the 18 starts and starts 1 a day early,
 * on 2015-07-18.
 *
 * Mutation record, run on 2026-12-12:
 * The registry row's predicate changed to HIJRI_PREDICATE_YALLOP_A_OR_B.
 * Observed:
 *      FAIL exact/ghana_supported_matches_entry actual=12 expected=18
 *      FAIL exact/ghana_early_count actual=0 expected=1
 *      FAIL synthetic/ghana_computed_2015_07_18 expected=true
 *      FAIL exact/authority_ghana_predicate actual=9 expected=1
 *      FAIL exact/authority_ghana_supported_matches_fixture actual=12 expected=18
 *      Hijri tests: 4031 checks, 5 failures
 * Changing it back restores 4031 checks with 0 failures. */
static const int GHANA_STARTS[][3] = {
    {2015, 7, 18}, {2017, 5, 27}, {2019, 5, 6}, {2019, 6, 5}, {2020, 4, 24},
    {2020, 5, 24}, {2021, 4, 13}, {2022, 4, 3}, {2023, 3, 23}, {2023, 4, 21},
    {2024, 3, 12}, {2024, 4, 10}, {2025, 3, 1}, {2025, 3, 31}, {2025, 5, 28},
    {2026, 2, 19}, {2026, 3, 20}, {2026, 5, 18}};

static void test_ghana_official_calendar(void) {
  const HijriAuthorityEntry *e =
      hijri_authority_get(HIJRI_AUTHORITY_GHANA_CHIEF_IMAM);
  const size_t total = sizeof(GHANA_STARTS) / sizeof(GHANA_STARTS[0]);
  HijriAnnouncedStart announced[1] = {{{2015, 7, 18}, 1436, 10}};
  HijriDate got;
  int support, early;

  check_true("ghana_entry_present", e != 0);
  if (e == 0) {
    return;
  }
  count_start_support(GHANA_STARTS, total, &e->reference, e->predicate,
                      &support, &early);
  check_int("ghana_supported_matches_entry", support, e->validated_supported);
  check_int("ghana_total_matches_entry", (int)total, e->validated_total);
  check_int("ghana_early_count", early, 1);

  /* Real Accra evenings. The Office began Shawwal 1436 on 2015-07-18.
   * The evenings of 2015-07-16 and 2015-07-17 pass MABIMS 2021, which is
   * why the rule is a day early, and 2015-07-15 fails. */
  check_int("ghana_entry_passes_2015_07_17",
            hijri_evaluate_evening(2015, 7, 17, &e->reference, e->predicate)
                .month_starts_next_day,
            1);
  check_int("ghana_entry_fails_2015_07_15",
            hijri_evaluate_evening(2015, 7, 15, &e->reference, e->predicate)
                .month_starts_next_day,
            0);

  /* An announcement the rule misses moves the date. The Office began Shawwal
   * 1436 on 2015-07-18, a day after the rule, so the computed date is day 2. */
  check_int("ghana_computed_status_2015_07_18",
            (int)hijri_authority_from_gregorian(
                HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, 2015, 7, 18, &got),
            (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
  check_true("ghana_computed_2015_07_18",
             got.year == 1436 && got.month == 10 && got.day == 2);
  check_int("ghana_announced_status_2015_07_18",
            (int)hijri_authority_from_gregorian_announced(
                HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, announced, 1, 2015, 7, 18,
                &got),
            (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
  check_true("ghana_announced_2015_07_18",
             got.year == 1436 && got.month == 10 && got.day == 1);
}

/* Singapore: the MUIS calendar, every month start of 2024 and 2025, plus the
 * two announced starts of 2026.
 *
 * Provenance: MUIS "Key Islamic Dates" sheets for 2024 and 2025, PDFs at
 * muis.gov.sg/-/media/Files/Corporate-Site/Key-Islamic-Dates-<year>.ashx,
 * which list 1 of every Hijri month with its weekday, every weekday
 * matching. No 2026 sheet is online, so 2026 is the Mufti's Ramadan and
 * Syawal 1447 H announcements admitted in
 * docs/research/2026-09-25-mabims-takwim-sources.md. Extraction and
 * measurement: docs/research/2026-10-16-mabims-full-calendars.md.
 *
 * What is claimed: HIJRI_PREDICATE_MABIMS_2021 at Singapore supports all 27
 * starts and is never one day early. Through the registry that is every day
 * of the MUIS calendar from 2024-01-13 to 2025-12-31 reproduced. Each date
 * is still the Mufti's ruling, not a raw predicate output.
 *
 * Asserted as equalities. The measured score is perfect, and a floor would
 * let a regression in one month pass.
 *
 * Mutation-tested on 2026-10-17. Moving 1 Rabiulakhir 1446 from 2024-10-04
 * to 2024-10-05 fails, verbatim:
 *   FAIL exact/muis_never_early actual=1 expected=0
 * Reverting it restores the count. */
static const int MUIS_STARTS[][3] = {
    {2024, 1, 13}, {2024, 2, 11}, {2024, 3, 12}, {2024, 4, 10},
    {2024, 5, 10}, {2024, 6, 8}, {2024, 7, 7}, {2024, 8, 6},
    {2024, 9, 5}, {2024, 10, 4}, {2024, 11, 3}, {2024, 12, 3},
    {2025, 1, 1}, {2025, 1, 31}, {2025, 3, 2}, {2025, 3, 31},
    {2025, 4, 29}, {2025, 5, 29}, {2025, 6, 27}, {2025, 7, 26},
    {2025, 8, 25}, {2025, 9, 23}, {2025, 10, 23}, {2025, 11, 22},
    {2025, 12, 22}, {2026, 2, 19}, {2026, 3, 21}};
static void test_muis_official_calendar(void) {
  const HijriLocation singapore = {1.3521, 103.8198, 15.0, "Singapore"};
  int support, early;
  count_start_support(MUIS_STARTS,
                      sizeof(MUIS_STARTS) / sizeof(MUIS_STARTS[0]),
                      &singapore, HIJRI_PREDICATE_MABIMS_2021, &support,
                      &early);
  check_int("muis_official_starts_supported", support, 27);
  check_int("muis_never_early", early, 0);
}

/* Malaysia: the JAKIM calendar, every month start from Rajab 1445 to Rajab
 * 1448.
 *
 * Provenance: JAKIM's e-solat service, which returns the Hijri date for
 * every day of a year, zone WLY01, requested for 2024, 2025 and 2026. The
 * 1096 days run with no gap and every month is 29 or 30 days. The seven
 * declarations admitted in docs/research/2026-09-25-mabims-takwim-sources.md
 * all appear in it. Extraction and measurement:
 * docs/research/2026-10-16-mabims-full-calendars.md.
 *
 * What is claimed: HIJRI_PREDICATE_MABIMS_2021 at Kuala Lumpur supports all
 * 37 starts and is never one day early. Through the registry that is every
 * day of the JAKIM calendar from 2024-01-13 to 2026-12-10 reproduced.
 * Malaysia decides from hisab and from rukyah at 29 observation sites and
 * this fixture evaluates one point. The two starts after 2026-10-17 were
 * still JAKIM's prediction when retrieved.
 *
 * Asserted as equalities, for the reason given on the Singapore fixture.
 *
 * Mutation-tested on 2026-10-17. Moving 1 Rabiulakhir 1446 from 2024-10-04
 * to 2024-10-05 fails, verbatim:
 *   FAIL exact/malaysia_never_early actual=1 expected=0
 * Reverting it restores the count. */
static const int MALAYSIA_STARTS[][3] = {
    {2024, 1, 13}, {2024, 2, 11}, {2024, 3, 12}, {2024, 4, 10},
    {2024, 5, 10}, {2024, 6, 8}, {2024, 7, 7}, {2024, 8, 6},
    {2024, 9, 5}, {2024, 10, 4}, {2024, 11, 3}, {2024, 12, 3},
    {2025, 1, 1}, {2025, 1, 31}, {2025, 3, 2}, {2025, 3, 31},
    {2025, 4, 29}, {2025, 5, 29}, {2025, 6, 27}, {2025, 7, 26},
    {2025, 8, 25}, {2025, 9, 23}, {2025, 10, 23}, {2025, 11, 22},
    {2025, 12, 22}, {2026, 1, 20}, {2026, 2, 19}, {2026, 3, 21},
    {2026, 4, 19}, {2026, 5, 18}, {2026, 6, 17}, {2026, 7, 16},
    {2026, 8, 14}, {2026, 9, 13}, {2026, 10, 12}, {2026, 11, 11},
    {2026, 12, 11}};
static void test_malaysia_official_calendar(void) {
  const HijriLocation kuala_lumpur = {3.1390, 101.6869, 56.0,
                                      "Kuala Lumpur"};
  int support, early;
  count_start_support(MALAYSIA_STARTS,
                      sizeof(MALAYSIA_STARTS) / sizeof(MALAYSIA_STARTS[0]),
                      &kuala_lumpur, HIJRI_PREDICATE_MABIMS_2021, &support,
                      &early);
  check_int("malaysia_official_starts_supported", support, 37);
  check_int("malaysia_never_early", early, 0);
}

/* Brunei: the Taqwim, every month start of 2025 and 2026, plus the two
 * announced starts of 2024.
 *
 * Provenance: the Taqwim published by Pusat Da'wah Islamiah at
 * mora.gov.bn/Muat Turun Library/PDI/, for 2025 and 2026, read from each
 * monthly page's Gregorian, weekday and Hijri day columns. Every weekday
 * matches, every month is 29 or 30 days, and 60 of the 61 dated lines the
 * two Taqwim print agree with the extracted calendar. The one exception is
 * an eclipse dated after Maghrib, when the Hijri day has already turned.
 * The 2024 Taqwim is no longer online, so 2024 is the Ramadan and Syawal
 * 1445 H starts admitted in docs/research/2026-09-25-mabims-takwim-sources.md.
 * Extraction and measurement: docs/research/2026-10-16-mabims-full-calendars.md.
 *
 * Evaluated at KUALA LUMPUR, not Bandar Seri Begawan, because that is the
 * registry entry's reference point. The Taqwim states it follows the
 * regional MABIMS calendar and does not say where that is computed. At
 * Bandar Seri Begawan the predicate misses one of these 27 starts,
 * 2025-09-23, on elongation, and one more month of the calendar the three
 * states share, 2024-10-04. Kuala Lumpur misses none.
 *
 * What is claimed: HIJRI_PREDICATE_MABIMS_2021 at Kuala Lumpur supports all
 * 27 starts and is never one day early. Each Taqwim date is printed as
 * subject to the announced sighting, and the final date is a royal
 * proclamation.
 *
 * Asserted as equalities, for the reason given on the Singapore fixture.
 *
 * Mutation-tested on 2026-10-17. Moving 1 Rabiulakhir 1447 from 2025-09-23
 * to 2025-09-24 fails, verbatim:
 *   FAIL exact/brunei_never_early actual=1 expected=0
 * Reverting it restores the count. */
static const int BRUNEI_STARTS[][3] = {
    {2024, 3, 12}, {2024, 4, 10}, {2025, 1, 1}, {2025, 1, 31},
    {2025, 3, 2}, {2025, 3, 31}, {2025, 4, 29}, {2025, 5, 29},
    {2025, 6, 27}, {2025, 7, 26}, {2025, 8, 25}, {2025, 9, 23},
    {2025, 10, 23}, {2025, 11, 22}, {2025, 12, 22}, {2026, 1, 20},
    {2026, 2, 19}, {2026, 3, 21}, {2026, 4, 19}, {2026, 5, 18},
    {2026, 6, 17}, {2026, 7, 16}, {2026, 8, 14}, {2026, 9, 13},
    {2026, 10, 12}, {2026, 11, 11}, {2026, 12, 11}};
static void test_brunei_official_calendar(void) {
  const HijriLocation kuala_lumpur = {3.1390, 101.6869, 56.0,
                                      "Kuala Lumpur"};
  int support, early;
  count_start_support(BRUNEI_STARTS,
                      sizeof(BRUNEI_STARTS) / sizeof(BRUNEI_STARTS[0]),
                      &kuala_lumpur, HIJRI_PREDICATE_MABIMS_2021, &support,
                      &early);
  check_int("brunei_official_starts_supported", support, 27);
  check_int("brunei_never_early", early, 0);
}

/* Diyanet: its published calendar, every month start from 1 Cemaziyelahir
 * 1442 to 1 Zilkade 1457, as two separate source lists, each row the
 * Gregorian date of day 1 with the Hijri year and month it begins.
 *
 * DIYANET_MOBILE_STARTS is mobil.diyanet.gov.tr/mobile/dinigunler/
 * dinigunler.html, 2021 to 2028, retrieved 2026-10-17. The page prints no
 * Hijri years, so they are counted forward from 1 Cemaziyelahir 1442.
 * DIYANET_VH_STARTS is the 2027 to 2035 lists on
 * vakithesaplama.diyanet.gov.tr, retrieved 2026-10-17, years as printed.
 * The two agree on every start they share. Their union is the record the
 * global rule is scored against. Parsing is in
 * docs/research/2026-10-17-diyanet-calendar.md. */
static const int DIYANET_MOBILE_STARTS[][5] = {
    {2021, 1, 14, 1442, 6}, {2021, 2, 13, 1442, 7}, {2021, 3, 14, 1442, 8},
    {2021, 4, 13, 1442, 9}, {2021, 5, 13, 1442, 10}, {2021, 6, 11, 1442, 11},
    {2021, 7, 11, 1442, 12}, {2021, 8, 9, 1443, 1}, {2021, 9, 8, 1443, 2},
    {2021, 10, 7, 1443, 3}, {2021, 11, 6, 1443, 4}, {2021, 12, 5, 1443, 5},
    {2022, 1, 4, 1443, 6}, {2022, 2, 2, 1443, 7}, {2022, 3, 4, 1443, 8},
    {2022, 4, 2, 1443, 9}, {2022, 5, 2, 1443, 10}, {2022, 5, 31, 1443, 11},
    {2022, 6, 30, 1443, 12}, {2022, 7, 30, 1444, 1}, {2022, 8, 28, 1444, 2},
    {2022, 9, 27, 1444, 3}, {2022, 10, 27, 1444, 4}, {2022, 11, 25, 1444, 5},
    {2022, 12, 24, 1444, 6}, {2023, 1, 23, 1444, 7}, {2023, 2, 21, 1444, 8},
    {2023, 3, 23, 1444, 9}, {2023, 4, 21, 1444, 10}, {2023, 5, 21, 1444, 11},
    {2023, 6, 19, 1444, 12}, {2023, 7, 19, 1445, 1}, {2023, 8, 17, 1445, 2},
    {2023, 9, 16, 1445, 3}, {2023, 10, 16, 1445, 4}, {2023, 11, 14, 1445, 5},
    {2023, 12, 14, 1445, 6}, {2024, 1, 12, 1445, 7}, {2024, 2, 11, 1445, 8},
    {2024, 3, 11, 1445, 9}, {2024, 4, 10, 1445, 10}, {2024, 5, 9, 1445, 11},
    {2024, 6, 7, 1445, 12}, {2024, 7, 7, 1446, 1}, {2024, 8, 5, 1446, 2},
    {2024, 9, 4, 1446, 3}, {2024, 10, 4, 1446, 4}, {2024, 11, 3, 1446, 5},
    {2024, 12, 2, 1446, 6}, {2025, 1, 1, 1446, 7}, {2025, 1, 31, 1446, 8},
    {2025, 3, 1, 1446, 9}, {2025, 3, 30, 1446, 10}, {2025, 4, 29, 1446, 11},
    {2025, 5, 28, 1446, 12}, {2025, 6, 26, 1447, 1}, {2025, 7, 26, 1447, 2},
    {2025, 8, 24, 1447, 3}, {2025, 9, 23, 1447, 4}, {2025, 10, 23, 1447, 5},
    {2025, 11, 21, 1447, 6}, {2025, 12, 21, 1447, 7}, {2026, 1, 20, 1447, 8},
    {2026, 2, 19, 1447, 9}, {2026, 3, 20, 1447, 10}, {2026, 4, 18, 1447, 11},
    {2026, 5, 18, 1447, 12}, {2026, 6, 16, 1448, 1}, {2026, 7, 15, 1448, 2},
    {2026, 8, 14, 1448, 3}, {2026, 9, 12, 1448, 4}, {2026, 10, 12, 1448, 5},
    {2026, 11, 10, 1448, 6}, {2026, 12, 10, 1448, 7}, {2027, 1, 9, 1448, 8},
    {2027, 2, 8, 1448, 9}, {2027, 3, 9, 1448, 10}, {2027, 4, 8, 1448, 11},
    {2027, 5, 7, 1448, 12}, {2027, 6, 6, 1449, 1}, {2027, 7, 5, 1449, 2},
    {2027, 8, 3, 1449, 3}, {2027, 9, 2, 1449, 4}, {2027, 10, 1, 1449, 5},
    {2027, 10, 31, 1449, 6}, {2027, 11, 29, 1449, 7}, {2027, 12, 29, 1449, 8},
    {2028, 1, 28, 1449, 9}, {2028, 2, 26, 1449, 10}, {2028, 3, 27, 1449, 11},
    {2028, 4, 26, 1449, 12}, {2028, 5, 25, 1450, 1}, {2028, 6, 24, 1450, 2},
    {2028, 7, 23, 1450, 3}, {2028, 8, 21, 1450, 4}, {2028, 9, 20, 1450, 5},
    {2028, 10, 19, 1450, 6}, {2028, 11, 18, 1450, 7}, {2028, 12, 17, 1450, 8}};

static const int DIYANET_VH_STARTS[][5] = {
    {2027, 1, 9, 1448, 8}, {2027, 2, 8, 1448, 9}, {2027, 3, 9, 1448, 10},
    {2027, 4, 8, 1448, 11}, {2027, 5, 7, 1448, 12}, {2027, 6, 6, 1449, 1},
    {2027, 7, 5, 1449, 2}, {2027, 8, 3, 1449, 3}, {2027, 9, 2, 1449, 4},
    {2027, 10, 1, 1449, 5}, {2027, 10, 31, 1449, 6}, {2027, 11, 29, 1449, 7},
    {2027, 12, 29, 1449, 8}, {2028, 1, 28, 1449, 9}, {2028, 2, 26, 1449, 10},
    {2028, 3, 27, 1449, 11}, {2028, 4, 26, 1449, 12}, {2028, 5, 25, 1450, 1},
    {2028, 6, 24, 1450, 2}, {2028, 7, 23, 1450, 3}, {2028, 8, 21, 1450, 4},
    {2028, 9, 20, 1450, 5}, {2028, 10, 19, 1450, 6}, {2028, 11, 18, 1450, 7},
    {2028, 12, 17, 1450, 8}, {2029, 1, 16, 1450, 9}, {2029, 2, 14, 1450, 10},
    {2029, 3, 16, 1450, 11}, {2029, 4, 15, 1450, 12}, {2029, 5, 14, 1451, 1},
    {2029, 6, 13, 1451, 2}, {2029, 7, 13, 1451, 3}, {2029, 8, 11, 1451, 4},
    {2029, 9, 9, 1451, 5}, {2029, 10, 9, 1451, 6}, {2029, 11, 7, 1451, 7},
    {2029, 12, 7, 1451, 8}, {2030, 1, 5, 1451, 9}, {2030, 2, 4, 1451, 10},
    {2030, 3, 5, 1451, 11}, {2030, 4, 4, 1451, 12}, {2030, 5, 3, 1452, 1},
    {2030, 6, 2, 1452, 2}, {2030, 7, 2, 1452, 3}, {2030, 8, 1, 1452, 4},
    {2030, 8, 30, 1452, 5}, {2030, 9, 28, 1452, 6}, {2030, 10, 28, 1452, 7},
    {2030, 11, 26, 1452, 8}, {2030, 12, 26, 1452, 9}, {2031, 1, 24, 1452, 10},
    {2031, 2, 22, 1452, 11}, {2031, 3, 24, 1452, 12}, {2031, 4, 23, 1453, 1},
    {2031, 5, 22, 1453, 2}, {2031, 6, 21, 1453, 3}, {2031, 7, 21, 1453, 4},
    {2031, 8, 19, 1453, 5}, {2031, 9, 18, 1453, 6}, {2031, 10, 17, 1453, 7},
    {2031, 11, 16, 1453, 8}, {2031, 12, 15, 1453, 9}, {2032, 1, 14, 1453, 10},
    {2032, 2, 12, 1453, 11}, {2032, 3, 13, 1453, 12}, {2032, 4, 11, 1454, 1},
    {2032, 5, 11, 1454, 2}, {2032, 6, 9, 1454, 3}, {2032, 7, 9, 1454, 4},
    {2032, 8, 7, 1454, 5}, {2032, 9, 6, 1454, 6}, {2032, 10, 6, 1454, 7},
    {2032, 11, 4, 1454, 8}, {2032, 12, 4, 1454, 9}, {2033, 1, 2, 1454, 10},
    {2033, 2, 1, 1454, 11}, {2033, 3, 2, 1454, 12}, {2033, 4, 1, 1455, 1},
    {2033, 4, 30, 1455, 2}, {2033, 5, 30, 1455, 3}, {2033, 6, 28, 1455, 4},
    {2033, 7, 27, 1455, 5}, {2033, 8, 26, 1455, 6}, {2033, 9, 25, 1455, 7},
    {2033, 10, 24, 1455, 8}, {2033, 11, 23, 1455, 9}, {2033, 12, 23, 1455, 10},
    {2034, 1, 21, 1455, 11}, {2034, 2, 20, 1455, 12}, {2034, 3, 21, 1456, 1},
    {2034, 4, 20, 1456, 2}, {2034, 5, 19, 1456, 3}, {2034, 6, 17, 1456, 4},
    {2034, 7, 17, 1456, 5}, {2034, 8, 15, 1456, 6}, {2034, 9, 14, 1456, 7},
    {2034, 10, 13, 1456, 8}, {2034, 11, 12, 1456, 9}, {2034, 12, 12, 1456, 10},
    {2035, 1, 11, 1456, 11}, {2035, 2, 9, 1456, 12}, {2035, 3, 11, 1457, 1},
    {2035, 4, 9, 1457, 2}, {2035, 5, 9, 1457, 3}, {2035, 6, 7, 1457, 4},
    {2035, 7, 6, 1457, 5}, {2035, 8, 5, 1457, 6}, {2035, 9, 3, 1457, 7},
    {2035, 10, 3, 1457, 8}, {2035, 11, 1, 1457, 9}, {2035, 12, 1, 1457, 10},
    {2035, 12, 31, 1457, 11}};

/* Every month of KHGT's published calendar for 1447 to 1492 H: Gregorian year,
 * month, day, Hijri year, month. Parsed from Muhammadiyah's yearly PDFs, as
 * docs/research/2026-11-03-khgt-calendar.md records. The last row is printed
 * with the year 1970 and corrected there. */
static const int KHGT_STARTS[][5] = {
    {2025, 6, 26, 1447, 1}, {2025, 7, 26, 1447, 2}, {2025, 8, 24, 1447, 3},
    {2025, 9, 23, 1447, 4}, {2025, 10, 23, 1447, 5}, {2025, 11, 21, 1447, 6},
    {2025, 12, 21, 1447, 7}, {2026, 1, 20, 1447, 8}, {2026, 2, 18, 1447, 9},
    {2026, 3, 20, 1447, 10}, {2026, 4, 18, 1447, 11}, {2026, 5, 18, 1447, 12},
    {2026, 6, 16, 1448, 1}, {2026, 7, 15, 1448, 2}, {2026, 8, 14, 1448, 3},
    {2026, 9, 12, 1448, 4}, {2026, 10, 12, 1448, 5}, {2026, 11, 10, 1448, 6},
    {2026, 12, 10, 1448, 7}, {2027, 1, 9, 1448, 8}, {2027, 2, 8, 1448, 9},
    {2027, 3, 9, 1448, 10}, {2027, 4, 8, 1448, 11}, {2027, 5, 7, 1448, 12},
    {2027, 6, 6, 1449, 1}, {2027, 7, 5, 1449, 2}, {2027, 8, 3, 1449, 3},
    {2027, 9, 2, 1449, 4}, {2027, 10, 1, 1449, 5}, {2027, 10, 31, 1449, 6},
    {2027, 11, 29, 1449, 7}, {2027, 12, 29, 1449, 8}, {2028, 1, 28, 1449, 9},
    {2028, 2, 26, 1449, 10}, {2028, 3, 27, 1449, 11}, {2028, 4, 26, 1449, 12},
    {2028, 5, 25, 1450, 1}, {2028, 6, 24, 1450, 2}, {2028, 7, 23, 1450, 3},
    {2028, 8, 21, 1450, 4}, {2028, 9, 20, 1450, 5}, {2028, 10, 19, 1450, 6},
    {2028, 11, 17, 1450, 7}, {2028, 12, 17, 1450, 8}, {2029, 1, 16, 1450, 9},
    {2029, 2, 14, 1450, 10}, {2029, 3, 16, 1450, 11}, {2029, 4, 15, 1450, 12},
    {2029, 5, 15, 1451, 1}, {2029, 6, 13, 1451, 2}, {2029, 7, 13, 1451, 3},
    {2029, 8, 11, 1451, 4}, {2029, 9, 9, 1451, 5}, {2029, 10, 9, 1451, 6},
    {2029, 11, 7, 1451, 7}, {2029, 12, 6, 1451, 8}, {2030, 1, 5, 1451, 9},
    {2030, 2, 4, 1451, 10}, {2030, 3, 5, 1451, 11}, {2030, 4, 4, 1451, 12},
    {2030, 5, 4, 1452, 1}, {2030, 6, 2, 1452, 2}, {2030, 7, 2, 1452, 3},
    {2030, 7, 31, 1452, 4}, {2030, 8, 30, 1452, 5}, {2030, 9, 28, 1452, 6},
    {2030, 10, 28, 1452, 7}, {2030, 11, 26, 1452, 8}, {2030, 12, 26, 1452, 9},
    {2031, 1, 24, 1452, 10}, {2031, 2, 22, 1452, 11}, {2031, 3, 24, 1452, 12},
    {2031, 4, 23, 1453, 1}, {2031, 5, 22, 1453, 2}, {2031, 6, 21, 1453, 3},
    {2031, 7, 21, 1453, 4}, {2031, 8, 19, 1453, 5}, {2031, 9, 18, 1453, 6},
    {2031, 10, 17, 1453, 7}, {2031, 11, 16, 1453, 8}, {2031, 12, 15, 1453, 9},
    {2032, 1, 14, 1453, 10}, {2032, 2, 12, 1453, 11}, {2032, 3, 13, 1453, 12},
    {2032, 4, 11, 1454, 1}, {2032, 5, 10, 1454, 2}, {2032, 6, 9, 1454, 3},
    {2032, 7, 9, 1454, 4}, {2032, 8, 7, 1454, 5}, {2032, 9, 6, 1454, 6},
    {2032, 10, 6, 1454, 7}, {2032, 11, 4, 1454, 8}, {2032, 12, 4, 1454, 9},
    {2033, 1, 2, 1454, 10}, {2033, 2, 1, 1454, 11}, {2033, 3, 2, 1454, 12},
    {2033, 4, 1, 1455, 1}, {2033, 4, 30, 1455, 2}, {2033, 5, 29, 1455, 3},
    {2033, 6, 28, 1455, 4}, {2033, 7, 27, 1455, 5}, {2033, 8, 26, 1455, 6},
    {2033, 9, 25, 1455, 7}, {2033, 10, 24, 1455, 8}, {2033, 11, 23, 1455, 9},
    {2033, 12, 23, 1455, 10}, {2034, 1, 21, 1455, 11},
    {2034, 2, 20, 1455, 12}, {2034, 3, 21, 1456, 1}, {2034, 4, 20, 1456, 2},
    {2034, 5, 19, 1456, 3}, {2034, 6, 17, 1456, 4}, {2034, 7, 17, 1456, 5},
    {2034, 8, 15, 1456, 6}, {2034, 9, 14, 1456, 7}, {2034, 10, 13, 1456, 8},
    {2034, 11, 12, 1456, 9}, {2034, 12, 12, 1456, 10},
    {2035, 1, 11, 1456, 11}, {2035, 2, 9, 1456, 12}, {2035, 3, 11, 1457, 1},
    {2035, 4, 9, 1457, 2}, {2035, 5, 9, 1457, 3}, {2035, 6, 7, 1457, 4},
    {2035, 7, 6, 1457, 5}, {2035, 8, 5, 1457, 6}, {2035, 9, 3, 1457, 7},
    {2035, 10, 2, 1457, 8}, {2035, 11, 1, 1457, 9}, {2035, 12, 1, 1457, 10},
    {2035, 12, 31, 1457, 11}, {2036, 1, 29, 1457, 12}, {2036, 2, 28, 1458, 1},
    {2036, 3, 29, 1458, 2}, {2036, 4, 27, 1458, 3}, {2036, 5, 27, 1458, 4},
    {2036, 6, 25, 1458, 5}, {2036, 7, 24, 1458, 6}, {2036, 8, 23, 1458, 7},
    {2036, 9, 21, 1458, 8}, {2036, 10, 20, 1458, 9}, {2036, 11, 19, 1458, 10},
    {2036, 12, 19, 1458, 11}, {2037, 1, 17, 1458, 12}, {2037, 2, 16, 1459, 1},
    {2037, 3, 18, 1459, 2}, {2037, 4, 16, 1459, 3}, {2037, 5, 16, 1459, 4},
    {2037, 6, 15, 1459, 5}, {2037, 7, 14, 1459, 6}, {2037, 8, 12, 1459, 7},
    {2037, 9, 11, 1459, 8}, {2037, 10, 10, 1459, 9}, {2037, 11, 8, 1459, 10},
    {2037, 12, 8, 1459, 11}, {2038, 1, 6, 1459, 12}, {2038, 2, 5, 1460, 1},
    {2038, 3, 7, 1460, 2}, {2038, 4, 6, 1460, 3}, {2038, 5, 5, 1460, 4},
    {2038, 6, 4, 1460, 5}, {2038, 7, 3, 1460, 6}, {2038, 8, 2, 1460, 7},
    {2038, 8, 31, 1460, 8}, {2038, 9, 30, 1460, 9}, {2038, 10, 29, 1460, 10},
    {2038, 11, 27, 1460, 11}, {2038, 12, 27, 1460, 12},
    {2039, 1, 25, 1461, 1}, {2039, 2, 24, 1461, 2}, {2039, 3, 26, 1461, 3},
    {2039, 4, 24, 1461, 4}, {2039, 5, 24, 1461, 5}, {2039, 6, 23, 1461, 6},
    {2039, 7, 22, 1461, 7}, {2039, 8, 21, 1461, 8}, {2039, 9, 19, 1461, 9},
    {2039, 10, 19, 1461, 10}, {2039, 11, 17, 1461, 11},
    {2039, 12, 16, 1461, 12}, {2040, 1, 15, 1462, 1}, {2040, 2, 13, 1462, 2},
    {2040, 3, 14, 1462, 3}, {2040, 4, 12, 1462, 4}, {2040, 5, 12, 1462, 5},
    {2040, 6, 11, 1462, 6}, {2040, 7, 10, 1462, 7}, {2040, 8, 9, 1462, 8},
    {2040, 9, 7, 1462, 9}, {2040, 10, 7, 1462, 10}, {2040, 11, 6, 1462, 11},
    {2040, 12, 5, 1462, 12}, {2041, 1, 4, 1463, 1}, {2041, 2, 2, 1463, 2},
    {2041, 3, 3, 1463, 3}, {2041, 4, 2, 1463, 4}, {2041, 5, 1, 1463, 5},
    {2041, 5, 31, 1463, 6}, {2041, 6, 29, 1463, 7}, {2041, 7, 29, 1463, 8},
    {2041, 8, 28, 1463, 9}, {2041, 9, 26, 1463, 10}, {2041, 10, 26, 1463, 11},
    {2041, 11, 25, 1463, 12}, {2041, 12, 24, 1464, 1}, {2042, 1, 23, 1464, 2},
    {2042, 2, 21, 1464, 3}, {2042, 3, 23, 1464, 4}, {2042, 4, 21, 1464, 5},
    {2042, 5, 20, 1464, 6}, {2042, 6, 19, 1464, 7}, {2042, 7, 18, 1464, 8},
    {2042, 8, 17, 1464, 9}, {2042, 9, 15, 1464, 10}, {2042, 10, 15, 1464, 11},
    {2042, 11, 14, 1464, 12}, {2042, 12, 13, 1465, 1}, {2043, 1, 12, 1465, 2},
    {2043, 2, 11, 1465, 3}, {2043, 3, 12, 1465, 4}, {2043, 4, 11, 1465, 5},
    {2043, 5, 10, 1465, 6}, {2043, 6, 8, 1465, 7}, {2043, 7, 7, 1465, 8},
    {2043, 8, 6, 1465, 9}, {2043, 9, 4, 1465, 10}, {2043, 10, 4, 1465, 11},
    {2043, 11, 3, 1465, 12}, {2043, 12, 3, 1466, 1}, {2044, 1, 1, 1466, 2},
    {2044, 1, 31, 1466, 3}, {2044, 3, 1, 1466, 4}, {2044, 3, 30, 1466, 5},
    {2044, 4, 29, 1466, 6}, {2044, 5, 28, 1466, 7}, {2044, 6, 26, 1466, 8},
    {2044, 7, 26, 1466, 9}, {2044, 8, 24, 1466, 10}, {2044, 9, 22, 1466, 11},
    {2044, 10, 22, 1466, 12}, {2044, 11, 21, 1467, 1},
    {2044, 12, 20, 1467, 2}, {2045, 1, 19, 1467, 3}, {2045, 2, 18, 1467, 4},
    {2045, 3, 20, 1467, 5}, {2045, 4, 18, 1467, 6}, {2045, 5, 18, 1467, 7},
    {2045, 6, 16, 1467, 8}, {2045, 7, 15, 1467, 9}, {2045, 8, 14, 1467, 10},
    {2045, 9, 12, 1467, 11}, {2045, 10, 11, 1467, 12},
    {2045, 11, 10, 1468, 1}, {2045, 12, 9, 1468, 2}, {2046, 1, 8, 1468, 3},
    {2046, 2, 7, 1468, 4}, {2046, 3, 9, 1468, 5}, {2046, 4, 7, 1468, 6},
    {2046, 5, 7, 1468, 7}, {2046, 6, 5, 1468, 8}, {2046, 7, 5, 1468, 9},
    {2046, 8, 3, 1468, 10}, {2046, 9, 2, 1468, 11}, {2046, 10, 1, 1468, 12},
    {2046, 10, 30, 1469, 1}, {2046, 11, 29, 1469, 2}, {2046, 12, 28, 1469, 3},
    {2047, 1, 27, 1469, 4}, {2047, 2, 26, 1469, 5}, {2047, 3, 27, 1469, 6},
    {2047, 4, 26, 1469, 7}, {2047, 5, 26, 1469, 8}, {2047, 6, 24, 1469, 9},
    {2047, 7, 24, 1469, 10}, {2047, 8, 22, 1469, 11}, {2047, 9, 21, 1469, 12},
    {2047, 10, 20, 1470, 1}, {2047, 11, 18, 1470, 2}, {2047, 12, 18, 1470, 3},
    {2048, 1, 16, 1470, 4}, {2048, 2, 15, 1470, 5}, {2048, 3, 15, 1470, 6},
    {2048, 4, 14, 1470, 7}, {2048, 5, 14, 1470, 8}, {2048, 6, 13, 1470, 9},
    {2048, 7, 12, 1470, 10}, {2048, 8, 11, 1470, 11}, {2048, 9, 9, 1470, 12},
    {2048, 10, 9, 1471, 1}, {2048, 11, 7, 1471, 2}, {2048, 12, 6, 1471, 3},
    {2049, 1, 5, 1471, 4}, {2049, 2, 3, 1471, 5}, {2049, 3, 5, 1471, 6},
    {2049, 4, 3, 1471, 7}, {2049, 5, 3, 1471, 8}, {2049, 6, 2, 1471, 9},
    {2049, 7, 1, 1471, 10}, {2049, 7, 31, 1471, 11}, {2049, 8, 30, 1471, 12},
    {2049, 9, 28, 1472, 1}, {2049, 10, 28, 1472, 2}, {2049, 11, 26, 1472, 3},
    {2049, 12, 26, 1472, 4}, {2050, 1, 24, 1472, 5}, {2050, 2, 22, 1472, 6},
    {2050, 3, 24, 1472, 7}, {2050, 4, 22, 1472, 8}, {2050, 5, 22, 1472, 9},
    {2050, 6, 20, 1472, 10}, {2050, 7, 20, 1472, 11}, {2050, 8, 19, 1472, 12},
    {2050, 9, 17, 1473, 1}, {2050, 10, 17, 1473, 2}, {2050, 11, 16, 1473, 3},
    {2050, 12, 15, 1473, 4}, {2051, 1, 14, 1473, 5}, {2051, 2, 12, 1473, 6},
    {2051, 3, 14, 1473, 7}, {2051, 4, 12, 1473, 8}, {2051, 5, 11, 1473, 9},
    {2051, 6, 10, 1473, 10}, {2051, 7, 9, 1473, 11}, {2051, 8, 8, 1473, 12},
    {2051, 9, 6, 1474, 1}, {2051, 10, 6, 1474, 2}, {2051, 11, 5, 1474, 3},
    {2051, 12, 4, 1474, 4}, {2052, 1, 3, 1474, 5}, {2052, 2, 2, 1474, 6},
    {2052, 3, 2, 1474, 7}, {2052, 4, 1, 1474, 8}, {2052, 4, 30, 1474, 9},
    {2052, 5, 29, 1474, 10}, {2052, 6, 27, 1474, 11}, {2052, 7, 27, 1474, 12},
    {2052, 8, 25, 1475, 1}, {2052, 9, 24, 1475, 2}, {2052, 10, 24, 1475, 3},
    {2052, 11, 22, 1475, 4}, {2052, 12, 22, 1475, 5}, {2053, 1, 21, 1475, 6},
    {2053, 2, 20, 1475, 7}, {2053, 3, 21, 1475, 8}, {2053, 4, 20, 1475, 9},
    {2053, 5, 19, 1475, 10}, {2053, 6, 17, 1475, 11}, {2053, 7, 17, 1475, 12},
    {2053, 8, 15, 1476, 1}, {2053, 9, 13, 1476, 2}, {2053, 10, 13, 1476, 3},
    {2053, 11, 11, 1476, 4}, {2053, 12, 11, 1476, 5}, {2054, 1, 10, 1476, 6},
    {2054, 2, 9, 1476, 7}, {2054, 3, 10, 1476, 8}, {2054, 4, 9, 1476, 9},
    {2054, 5, 8, 1476, 10}, {2054, 6, 7, 1476, 11}, {2054, 7, 6, 1476, 12},
    {2054, 8, 5, 1477, 1}, {2054, 9, 3, 1477, 2}, {2054, 10, 2, 1477, 3},
    {2054, 11, 1, 1477, 4}, {2054, 11, 30, 1477, 5}, {2054, 12, 30, 1477, 6},
    {2055, 1, 29, 1477, 7}, {2055, 2, 27, 1477, 8}, {2055, 3, 29, 1477, 9},
    {2055, 4, 28, 1477, 10}, {2055, 5, 27, 1477, 11}, {2055, 6, 26, 1477, 12},
    {2055, 7, 25, 1478, 1}, {2055, 8, 24, 1478, 2}, {2055, 9, 22, 1478, 3},
    {2055, 10, 21, 1478, 4}, {2055, 11, 20, 1478, 5}, {2055, 12, 19, 1478, 6},
    {2056, 1, 18, 1478, 7}, {2056, 2, 16, 1478, 8}, {2056, 3, 17, 1478, 9},
    {2056, 4, 16, 1478, 10}, {2056, 5, 16, 1478, 11}, {2056, 6, 14, 1478, 12},
    {2056, 7, 14, 1479, 1}, {2056, 8, 12, 1479, 2}, {2056, 9, 10, 1479, 3},
    {2056, 10, 10, 1479, 4}, {2056, 11, 8, 1479, 5}, {2056, 12, 8, 1479, 6},
    {2057, 1, 6, 1479, 7}, {2057, 2, 5, 1479, 8}, {2057, 3, 6, 1479, 9},
    {2057, 4, 5, 1479, 10}, {2057, 5, 5, 1479, 11}, {2057, 6, 3, 1479, 12},
    {2057, 7, 3, 1480, 1}, {2057, 8, 1, 1480, 2}, {2057, 8, 31, 1480, 3},
    {2057, 9, 29, 1480, 4}, {2057, 10, 29, 1480, 5}, {2057, 11, 27, 1480, 6},
    {2057, 12, 27, 1480, 7}, {2058, 1, 25, 1480, 8}, {2058, 2, 24, 1480, 9},
    {2058, 3, 25, 1480, 10}, {2058, 4, 24, 1480, 11}, {2058, 5, 23, 1480, 12},
    {2058, 6, 22, 1481, 1}, {2058, 7, 22, 1481, 2}, {2058, 8, 20, 1481, 3},
    {2058, 9, 19, 1481, 4}, {2058, 10, 18, 1481, 5}, {2058, 11, 17, 1481, 6},
    {2058, 12, 17, 1481, 7}, {2059, 1, 15, 1481, 8}, {2059, 2, 13, 1481, 9},
    {2059, 3, 15, 1481, 10}, {2059, 4, 13, 1481, 11}, {2059, 5, 13, 1481, 12},
    {2059, 6, 11, 1482, 1}, {2059, 7, 11, 1482, 2}, {2059, 8, 9, 1482, 3},
    {2059, 9, 8, 1482, 4}, {2059, 10, 8, 1482, 5}, {2059, 11, 6, 1482, 6},
    {2059, 12, 6, 1482, 7}, {2060, 1, 4, 1482, 8}, {2060, 2, 3, 1482, 9},
    {2060, 3, 3, 1482, 10}, {2060, 4, 2, 1482, 11}, {2060, 5, 1, 1482, 12},
    {2060, 5, 31, 1483, 1}, {2060, 6, 29, 1483, 2}, {2060, 7, 28, 1483, 3},
    {2060, 8, 27, 1483, 4}, {2060, 9, 26, 1483, 5}, {2060, 10, 25, 1483, 6},
    {2060, 11, 24, 1483, 7}, {2060, 12, 24, 1483, 8}, {2061, 1, 22, 1483, 9},
    {2061, 2, 21, 1483, 10}, {2061, 3, 23, 1483, 11}, {2061, 4, 21, 1483, 12},
    {2061, 5, 20, 1484, 1}, {2061, 6, 19, 1484, 2}, {2061, 7, 18, 1484, 3},
    {2061, 8, 16, 1484, 4}, {2061, 9, 15, 1484, 5}, {2061, 10, 14, 1484, 6},
    {2061, 11, 13, 1484, 7}, {2061, 12, 13, 1484, 8}, {2062, 1, 12, 1484, 9},
    {2062, 2, 10, 1484, 10}, {2062, 3, 12, 1484, 11}, {2062, 4, 11, 1484, 12},
    {2062, 5, 10, 1485, 1}, {2062, 6, 8, 1485, 2}, {2062, 7, 7, 1485, 3},
    {2062, 8, 6, 1485, 4}, {2062, 9, 4, 1485, 5}, {2062, 10, 4, 1485, 6},
    {2062, 11, 2, 1485, 7}, {2062, 12, 2, 1485, 8}, {2063, 1, 1, 1485, 9},
    {2063, 1, 30, 1485, 10}, {2063, 3, 1, 1485, 11}, {2063, 3, 31, 1485, 12},
    {2063, 4, 29, 1486, 1}, {2063, 5, 29, 1486, 2}, {2063, 6, 27, 1486, 3},
    {2063, 7, 27, 1486, 4}, {2063, 8, 25, 1486, 5}, {2063, 9, 23, 1486, 6},
    {2063, 10, 23, 1486, 7}, {2063, 11, 21, 1486, 8}, {2063, 12, 21, 1486, 9},
    {2064, 1, 19, 1486, 10}, {2064, 2, 18, 1486, 11}, {2064, 3, 19, 1486, 12},
    {2064, 4, 18, 1487, 1}, {2064, 5, 17, 1487, 2}, {2064, 6, 16, 1487, 3},
    {2064, 7, 15, 1487, 4}, {2064, 8, 14, 1487, 5}, {2064, 9, 12, 1487, 6},
    {2064, 10, 11, 1487, 7}, {2064, 11, 10, 1487, 8}, {2064, 12, 9, 1487, 9},
    {2065, 1, 8, 1487, 10}, {2065, 2, 6, 1487, 11}, {2065, 3, 8, 1487, 12},
    {2065, 4, 7, 1488, 1}, {2065, 5, 6, 1488, 2}, {2065, 6, 5, 1488, 3},
    {2065, 7, 5, 1488, 4}, {2065, 8, 3, 1488, 5}, {2065, 9, 2, 1488, 6},
    {2065, 10, 1, 1488, 7}, {2065, 10, 30, 1488, 8}, {2065, 11, 29, 1488, 9},
    {2065, 12, 28, 1488, 10}, {2066, 1, 27, 1488, 11},
    {2066, 2, 25, 1488, 12}, {2066, 3, 27, 1489, 1}, {2066, 4, 25, 1489, 2},
    {2066, 5, 25, 1489, 3}, {2066, 6, 24, 1489, 4}, {2066, 7, 23, 1489, 5},
    {2066, 8, 22, 1489, 6}, {2066, 9, 21, 1489, 7}, {2066, 10, 20, 1489, 8},
    {2066, 11, 18, 1489, 9}, {2066, 12, 18, 1489, 10},
    {2067, 1, 16, 1489, 11}, {2067, 2, 15, 1489, 12}, {2067, 3, 16, 1490, 1},
    {2067, 4, 15, 1490, 2}, {2067, 5, 14, 1490, 3}, {2067, 6, 13, 1490, 4},
    {2067, 7, 12, 1490, 5}, {2067, 8, 11, 1490, 6}, {2067, 9, 10, 1490, 7},
    {2067, 10, 9, 1490, 8}, {2067, 11, 8, 1490, 9}, {2067, 12, 7, 1490, 10},
    {2068, 1, 6, 1490, 11}, {2068, 2, 4, 1490, 12}, {2068, 3, 5, 1491, 1},
    {2068, 4, 3, 1491, 2}, {2068, 5, 3, 1491, 3}, {2068, 6, 1, 1491, 4},
    {2068, 6, 30, 1491, 5}, {2068, 7, 30, 1491, 6}, {2068, 8, 29, 1491, 7},
    {2068, 9, 28, 1491, 8}, {2068, 10, 27, 1491, 9}, {2068, 11, 26, 1491, 10},
    {2068, 12, 25, 1491, 11}, {2069, 1, 24, 1491, 12}, {2069, 2, 22, 1492, 1},
    {2069, 3, 24, 1492, 2}, {2069, 4, 22, 1492, 3}, {2069, 5, 22, 1492, 4},
    {2069, 6, 20, 1492, 5}, {2069, 7, 19, 1492, 6}, {2069, 8, 18, 1492, 7},
    {2069, 9, 16, 1492, 8}, {2069, 10, 16, 1492, 9}, {2069, 11, 15, 1492, 10},
    {2069, 12, 15, 1492, 11}, {2070, 1, 13, 1492, 12},
};
/* The day after the table's last day. The last month has 30 days. */
static const int KHGT_FIRST_AFTER_TABLE[3] = {2070, 2, 12};
/* KHGT_STARTS rows the stated rule alone reproduces. */
#define KHGT_RULE_SUPPORTED 496

/* What is claimed: hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET)
 * computes Diyanet's 2016 Istanbul global rule, and the rule agrees with
 * Diyanet's published calendar on the score its registry row records. The
 * score itself is recomputed in test_authority_registry. This test pins
 * that the two source lists agree with each other and form a calendar,
 * the bulletin's worked example, the first day of the record, a date past
 * the last published start, the Wellington dawn the Americas clause reads,
 * and announcements over the rule. */
static void test_diyanet_published_calendar(void) {
  const size_t mobile_total =
      sizeof(DIYANET_MOBILE_STARTS) / sizeof(DIYANET_MOBILE_STARTS[0]);
  const size_t vh_total =
      sizeof(DIYANET_VH_STARTS) / sizeof(DIYANET_VH_STARTS[0]);
  const int *last_mobile = DIYANET_MOBILE_STARTS[mobile_total - 1];
  const double last_mobile_jd = floor(
      hijri_jd_from_gregorian(last_mobile[0], last_mobile[1], last_mobile[2]));
  int shared = 0, disagree = 0, bad_gaps = 0, month;
  double previous_jd = NAN;
  size_t a, b;

  for (a = 0; a < mobile_total; a++) {
    for (b = 0; b < vh_total; b++) {
      const int *m = DIYANET_MOBILE_STARTS[a];
      const int *v = DIYANET_VH_STARTS[b];
      if (m[0] == v[0] && m[1] == v[1] && m[2] == v[2]) {
        shared++;
        disagree += (m[3] != v[3] || m[4] != v[4]);
      }
    }
  }
  check_int("diyanet_sources_shared", shared, 25);
  check_int("diyanet_sources_disagree", disagree, 0);

  /* The union in date order: every mobile start, then every later one. */
  for (a = 0; a < mobile_total + vh_total; a++) {
    const int *row = a < mobile_total ? DIYANET_MOBILE_STARTS[a]
                                      : DIYANET_VH_STARTS[a - mobile_total];
    const double jd = floor(hijri_jd_from_gregorian(row[0], row[1], row[2]));
    if (a >= mobile_total && jd <= last_mobile_jd) {
      continue;
    }
    if (!isnan(previous_jd)) {
      bad_gaps += (jd - previous_jd != 29.0 && jd - previous_jd != 30.0);
    }
    previous_jd = jd;
  }
  check_int("diyanet_union_gaps_29_or_30", bad_gaps, 0);

  {
    HijriDate got = {-1, -1, -1};
    check_int("diyanet_bulletin_start",
              (int)hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET,
                                                  2026, 2, 19, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("diyanet_bulletin_start_date", got, 1447, 9, 1);
    got.year = -1;
    check_int("diyanet_bulletin_day_before",
              (int)hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET,
                                                  2026, 2, 18, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_true("diyanet_bulletin_day_before_month_8",
               got.year == 1447 && got.month == 8);
    check_int("diyanet_first_day",
              (int)hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET,
                                                  2021, 1, 14, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("diyanet_first_day_date", got, 1442, 6, 1);
  }

  /* Wellington dawn, on the 15th of every month of 2026: found, between
   * local mean midnight and noon, and the Sun's centre at -18 degrees. */
  for (month = 1; month <= 12; month++) {
    const double day_ut = hijri_jd_from_gregorian(2026, month, 15.0);
    const double midnight = day_ut - hijri__wellington.longitude_deg / 360.0;
    double dawn = NAN;
    char name[64];
    snprintf(name, sizeof name, "diyanet_wellington_dawn_%02d_found", month);
    check_true(name, hijri__wellington_dawn(day_ut, &dawn) &&
                         dawn > midnight && dawn < midnight + 0.5);
    snprintf(name, sizeof name, "diyanet_wellington_dawn_%02d_altitude",
             month);
    check_close(name, hijri_sun_altitude(dawn, &hijri__wellington), -18.0,
                1e-6);
  }

  /* Announcements over the rule. 1 Ramazan 1447 a day before Diyanet's
   * applies. Two months past the last announcement the rule answers. */
  {
    static const HijriAnnouncedStart early[] = {{{2026, 2, 18}, 1447, 9}};
    static const HijriAnnouncedStart last[] = {{{2035, 11, 1}, 1457, 9}};
    HijriDate got = {-1, -1, -1};
    check_int("diyanet_announced_inside",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_DIYANET, early, 1, 2026, 2, 18, &got),
              (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
    check_date("diyanet_announced_inside_date", got, 1447, 9, 1);
    got.year = -1;
    got.month = -1;
    got.day = -1;
    check_int("diyanet_announced_after_last",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_DIYANET, last, 1, 2036, 1, 1, &got),
              (int)HIJRI_ANNOUNCED_COMPUTED_IN_RULE_PERIOD);
    check_date("diyanet_announced_after_last_date", got, 1457, 11, 2);
  }
}

/* The day before floor(JD) jd, as a Gregorian date. */
static void khgt_day_before(double jd, int *gy, int *gm, int *gd) {
  double gd_frac;
  hijri_gregorian_from_jd(jd - 1.0 + 0.5, gy, gm, &gd_frac);
  *gd = (int)floor(gd_frac);
}

/* What is claimed: inside its table HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT returns
 * the calendar Muhammadiyah publishes, every start on day 1 and the day before
 * it the end of the previous month. Outside the table it computes the stated
 * rule, whose agreement with the table is pinned as observed. It differs from
 * Diyanet where the sources say so, and matches the two dates announced
 * separately from the table.
 *
 * Mutation record, run on 2026-11-03. Each change was made alone to hijri.h and
 * reverted afterwards.
 *
 * The first row of hijri__khgt_month_length changed from 0x0B6A to 0x0B6B:
 *   FAIL exact/khgt_starts_are_day_1 actual=540 expected=0
 *   FAIL exact/khgt_days_before_end_previous_month actual=539 expected=0
 *   FAIL exact/khgt_last_day_date actual=1492-12-29 expected=1492-12-30
 *   FAIL exact/authority_muhammadiyah_khgt_supported_matches_fixture actual=12 expected=552
 *
 * The entry's predicate changed to HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8:
 *   FAIL exact/khgt_rule_supported actual=490 expected=496
 *   FAIL exact/authority_muhammadiyah_khgt_predicate actual=4 expected=6 */
static void test_khgt_published_calendar(void) {
  const size_t total = sizeof(KHGT_STARTS) / sizeof(KHGT_STARTS[0]);
  const HijriAuthorityEntry *entry =
      hijri_authority_get(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT);
  int bad_gaps = 0, not_consecutive = 0, bad_starts = 0, bad_days_before = 0;
  int rule_supported = 0;
  double previous_jd = NAN;
  size_t index;

  check_int("khgt_first_row_year", KHGT_STARTS[0][3], 1447);
  check_int("khgt_first_row_month", KHGT_STARTS[0][4], 1);
  check_int("khgt_last_row_year", KHGT_STARTS[total - 1][3], 1492);
  check_int("khgt_last_row_month", KHGT_STARTS[total - 1][4], 12);

  for (index = 0; index < total; index++) {
    const int *row = KHGT_STARTS[index];
    const double jd = floor(hijri_jd_from_gregorian(row[0], row[1], row[2]));
    HijriDate got = {-1, -1, -1};
    int gy, gm, gd;
    if (index > 0) {
      const int *prev = KHGT_STARTS[index - 1];
      HijriDate before = {-1, -1, -1};
      bad_gaps += (jd - previous_jd != 29.0 && jd - previous_jd != 30.0);
      not_consecutive += ((row[3] * 12 + row[4]) - (prev[3] * 12 + prev[4]) != 1);
      khgt_day_before(jd, &gy, &gm, &gd);
      bad_days_before +=
          !(hijri_authority_from_gregorian(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
                                           gy, gm, gd, &before) ==
                HIJRI_AUTHORITY_IN_RULE_PERIOD &&
            before.year == prev[3] && before.month == prev[4] &&
            before.day == (int)(jd - previous_jd));
    }
    previous_jd = jd;
    bad_starts +=
        !(hijri_authority_from_gregorian(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
                                         row[0], row[1], row[2], &got) ==
              HIJRI_AUTHORITY_IN_RULE_PERIOD &&
          got.year == row[3] && got.month == row[4] && got.day == 1);

    /* The rule alone, through the converter the entry uses outside the table. */
    {
      HijriDate rule = {-1, -1, -1}, rule_before = {-1, -1, -1};
      khgt_day_before(jd, &gy, &gm, &gd);
      if (hijri__kind_global_rule(entry, row[0], row[1], row[2], &rule) &&
          rule.year == row[3] && rule.month == row[4] && rule.day == 1 &&
          hijri__kind_global_rule(entry, gy, gm, gd, &rule_before) &&
          (rule_before.year != row[3] || rule_before.month != row[4])) {
        rule_supported++;
      }
    }
  }
  check_int("khgt_gaps_29_or_30", bad_gaps, 0);
  check_int("khgt_months_consecutive", not_consecutive, 0);
  check_int("khgt_starts_are_day_1", bad_starts, 0);
  check_int("khgt_days_before_end_previous_month", bad_days_before, 0);
  check_int("khgt_rule_supported", rule_supported, KHGT_RULE_SUPPORTED);

  /* The bounds of the table, and the rule on each side of it. */
  {
    HijriDate got = {-1, -1, -1};
    check_int("khgt_day_before_table",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2025, 6, 25, &got),
              (int)HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD);
    check_true("khgt_day_before_table_filled", got.year != -1);
    got.year = -1;
    check_int("khgt_first_day",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2025, 6, 26, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("khgt_first_day_date", got, 1447, 1, 1);
    got.year = -1;
    check_int("khgt_day_after_table",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, KHGT_FIRST_AFTER_TABLE[0],
                  KHGT_FIRST_AFTER_TABLE[1], KHGT_FIRST_AFTER_TABLE[2], &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_true("khgt_day_after_table_filled", got.year != -1);
    /* The table's last day. */
    check_int("khgt_last_day",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2070, 2, 11, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("khgt_last_day_date", got, 1492, 12, 30);
  }

  /* The two frames, and the dates announced separately. */
  {
    HijriDate got = {-1, -1, -1};
    check_int("khgt_ramadan_1447_status",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2026, 2, 18, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("khgt_ramadan_1447", got, 1447, 9, 1);
    got.year = -1;
    check_int("khgt_ramadan_1447_diyanet_status",
              (int)hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET, 2026,
                                                  2, 18, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_true("khgt_ramadan_1447_diyanet_month_8",
               got.year == 1447 && got.month == 8);
    got.year = -1;
    check_int("khgt_syawal_1447_status",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2026, 3, 20, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("khgt_syawal_1447", got, 1447, 10, 1);
    got.year = -1;
    check_int("khgt_zulhijah_1447_status",
              (int)hijri_authority_from_gregorian(
                  HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2026, 5, 18, &got),
              (int)HIJRI_AUTHORITY_IN_RULE_PERIOD);
    check_date("khgt_zulhijah_1447", got, 1447, 12, 1);
  }
}

/* The authority registry: hijri_authority_get and
 * hijri_authority_from_gregorian.
 *
 * Four things are pinned. Every field of every entry, against literals, so
 * a row edited or reordered in hijri.h fails here. The three status values,
 * on both sides of each period bound to the day. Delegation: the conversion
 * returns exactly what the function it wraps returns, so it adds no
 * astronomy of its own. And the validation counts: each is recomputed from
 * the same fixture table the per-authority test uses, at the entry's own
 * predicate and reference point, and must equal the entry's fields, so a
 * count in hijri.h cannot drift from the tests.
 *
 * The period bounds asserted here are the sourced ones recorded in
 * docs/research/2026-10-10-authority-rule-periods.md. Brunei's is its first
 * validated start, because no source for its adoption date was found.
 *
 * Mutation-tested on 2026-10-10: raising the Kemenag validated_supported
 * field in hijri.h from 33 to 34 fails these checks:
 *
 *   FAIL exact/authority_kemenag_validated_supported actual=34 expected=33
 *   FAIL exact/authority_kemenag_supported_matches_fixture actual=33 expected=34
 *
 * Moving the Muhammadiyah rule_until from 2025-06-25 to 2025-06-24 in
 * hijri.h fails these checks:
 *
 *   FAIL synthetic/authority_muhammadiyah_rule_until expected=true
 *   FAIL exact/authority_status_muhammadiyah_last_day actual=2 expected=1
 *
 * Reverting either restores 2676 checks, 0 failures. */
static void test_authority_registry(void) {
  static const struct {
    HijriAuthority authority;
    const char *key;
    HijriAuthorityBasis basis;
    HijriLocalPredicate predicate;
    double lat, lon, elev;
    int from[3], until[3];
    HijriAuthorityValidation validation;
    int supported, total;
  } EXPECTED[] = {
      {HIJRI_AUTHORITY_KEMENAG, "kemenag", HIJRI_BASIS_LOCAL_PREDICATE,
       HIJRI_PREDICATE_MABIMS_2021, 5.8926, 95.3238, 10.0,
       {2022, 4, 3}, {0, 0, 0},
       HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 33, 37},
      {HIJRI_AUTHORITY_JAKIM, "jakim", HIJRI_BASIS_LOCAL_PREDICATE,
       HIJRI_PREDICATE_MABIMS_2021, 3.1390, 101.6869, 56.0,
       {2021, 11, 25}, {0, 0, 0},
       HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 37, 37},
      {HIJRI_AUTHORITY_MUIS, "muis", HIJRI_BASIS_LOCAL_PREDICATE,
       HIJRI_PREDICATE_MABIMS_2021, 1.3521, 103.8198, 15.0,
       {2022, 5, 2}, {0, 0, 0},
       HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 27, 27},
      {HIJRI_AUTHORITY_BRUNEI_KHEU, "brunei", HIJRI_BASIS_LOCAL_PREDICATE,
       HIJRI_PREDICATE_MABIMS_2021, 3.1390, 101.6869, 56.0,
       {2024, 3, 12}, {0, 0, 0},
       HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 27, 27},
      {HIJRI_AUTHORITY_UMM_AL_QURA, "umm_al_qura",
       HIJRI_BASIS_PUBLISHED_TABLE, HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
       21.4225, 39.8262, 240.0, {1882, 11, 12}, {2174, 11, 25},
       HIJRI_VALIDATION_PUBLISHED_TABLE, 198, 198},
      {HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL, "muhammadiyah",
       HIJRI_BASIS_LOCAL_PREDICATE, HIJRI_PREDICATE_WUJUDUL_HILAL,
       -(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0, 90.0,
       {0, 0, 0}, {2025, 6, 25},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 12, 12},
      {HIJRI_AUTHORITY_DIYANET, "diyanet", HIJRI_BASIS_GLOBAL_RULE,
       HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8, 39.9334, 32.8597, 938.0,
       {2021, 1, 14}, {0, 0, 0},
       HIJRI_VALIDATION_OFFICIAL_CALENDAR_MONTHS, 184, 186},
      {HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, "muhammadiyah_khgt",
       HIJRI_BASIS_PUBLISHED_TABLE,
       HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8,
       -(7.0 + 48.0 / 60.0), 110.0 + 21.0 / 60.0, 90.0,
       {2025, 6, 26}, {0, 0, 0},
       HIJRI_VALIDATION_PUBLISHED_TABLE, 552, 552},
      {HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, "egypt", HIJRI_BASIS_LOCAL_PREDICATE,
       HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET, 30.0444, 31.2357, 23.0,
       {2015, 6, 18}, {0, 0, 0},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 93, 94},
      {HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, "pakistan",
       HIJRI_BASIS_LOCAL_PREDICATE, HIJRI_PREDICATE_YALLOP_A_OR_B, 33.6844,
       73.0479, 540.0, {2015, 6, 19}, {0, 0, 0},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 33, 36},
      {HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING, "bangladesh",
       HIJRI_BASIS_LOCAL_PREDICATE, HIJRI_PREDICATE_YALLOP_A, 23.8103,
       90.4125, 4.0, {2015, 6, 19}, {0, 0, 0},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 36, 36},
      {HIJRI_AUTHORITY_MOROCCO_HABOUS, "morocco",
       HIJRI_BASIS_LOCAL_PREDICATE, HIJRI_PREDICATE_YALLOP_A_OR_B, 30.4278,
       -9.5981, 74.0, {2015, 6, 18}, {0, 0, 0},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 35, 36},
      {HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, "ghana",
       HIJRI_BASIS_LOCAL_PREDICATE, HIJRI_PREDICATE_MABIMS_2021, 5.6037,
       -0.1870, 61.0, {2015, 7, 18}, {0, 0, 0},
       HIJRI_VALIDATION_ANNOUNCED_MONTH_STARTS, 18, 18}};
  /* The fixture table behind each local-predicate entry. */
  static const struct {
    HijriAuthority authority;
    const char *key;
    const int (*starts)[3];
    size_t total;
  } FIXTURES[] = {
      {HIJRI_AUTHORITY_KEMENAG, "kemenag", KEMENAG_STARTS,
       sizeof(KEMENAG_STARTS) / sizeof(KEMENAG_STARTS[0])},
      {HIJRI_AUTHORITY_JAKIM, "jakim", MALAYSIA_STARTS,
       sizeof(MALAYSIA_STARTS) / sizeof(MALAYSIA_STARTS[0])},
      {HIJRI_AUTHORITY_MUIS, "muis", MUIS_STARTS,
       sizeof(MUIS_STARTS) / sizeof(MUIS_STARTS[0])},
      {HIJRI_AUTHORITY_BRUNEI_KHEU, "brunei", BRUNEI_STARTS,
       sizeof(BRUNEI_STARTS) / sizeof(BRUNEI_STARTS[0])},
      {HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL, "muhammadiyah",
       MUH_STARTS, sizeof(MUH_STARTS) / sizeof(MUH_STARTS[0])},
      {HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, "egypt", EGYPT_STARTS,
       sizeof(EGYPT_STARTS) / sizeof(EGYPT_STARTS[0])},
      {HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, "pakistan", PAKISTAN_STARTS,
       sizeof(PAKISTAN_STARTS) / sizeof(PAKISTAN_STARTS[0])},
      {HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING, "bangladesh",
       BANGLADESH_STARTS,
       sizeof(BANGLADESH_STARTS) / sizeof(BANGLADESH_STARTS[0])},
      {HIJRI_AUTHORITY_MOROCCO_HABOUS, "morocco", MOROCCO_STARTS,
       sizeof(MOROCCO_STARTS) / sizeof(MOROCCO_STARTS[0])},
      {HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, "ghana", GHANA_STARTS,
       sizeof(GHANA_STARTS) / sizeof(GHANA_STARTS[0])}};
  /* A date, the authority asked, and the status it must return. Each bound
   * is tested on its own day and on the day outside it. */
  static const struct {
    const char *name;
    HijriAuthority authority;
    int y, m, d;
    HijriAuthorityStatus status;
  } STATUS[] = {
      {"kemenag_first_day", HIJRI_AUTHORITY_KEMENAG, 2022, 4, 3,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"kemenag_day_before", HIJRI_AUTHORITY_KEMENAG, 2022, 4, 2,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"jakim_first_day", HIJRI_AUTHORITY_JAKIM, 2021, 11, 25,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"jakim_day_before", HIJRI_AUTHORITY_JAKIM, 2021, 11, 24,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"muis_first_day", HIJRI_AUTHORITY_MUIS, 2022, 5, 2,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"muis_day_before", HIJRI_AUTHORITY_MUIS, 2022, 5, 1,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"brunei_first_day", HIJRI_AUTHORITY_BRUNEI_KHEU, 2024, 3, 12,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"brunei_day_before", HIJRI_AUTHORITY_BRUNEI_KHEU, 2024, 3, 11,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"umm_first_day", HIJRI_AUTHORITY_UMM_AL_QURA, 1882, 11, 12,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"umm_day_before", HIJRI_AUTHORITY_UMM_AL_QURA, 1882, 11, 11,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"umm_last_day", HIJRI_AUTHORITY_UMM_AL_QURA, 2174, 11, 25,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"umm_day_after", HIJRI_AUTHORITY_UMM_AL_QURA, 2174, 11, 26,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"muhammadiyah_last_day", HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL,
       2025, 6, 25, HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"muhammadiyah_day_after", HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL,
       2025, 6, 26, HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"muhammadiyah_open_start", HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL,
       2000, 1, 1, HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"diyanet_first_day", HIJRI_AUTHORITY_DIYANET, 2021, 1, 14,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"diyanet_day_before", HIJRI_AUTHORITY_DIYANET, 2021, 1, 13,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"diyanet_open_end", HIJRI_AUTHORITY_DIYANET, 2036, 1, 1,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"khgt_first_day", HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2025, 6, 26,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"khgt_day_before", HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2025, 6, 25,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"khgt_open_end", HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT, 2071, 1, 1,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"egypt_first_day", HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, 2015, 6, 18,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"egypt_day_before", HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA, 2015, 6, 17,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"pakistan_first_day", HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, 2015, 6, 19,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"pakistan_day_before", HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL, 2015, 6,
       18, HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"bangladesh_first_day", HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING, 2015,
       6, 19, HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"bangladesh_day_before", HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING, 2015,
       6, 18, HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"morocco_first_day", HIJRI_AUTHORITY_MOROCCO_HABOUS, 2015, 6, 18,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"morocco_day_before", HIJRI_AUTHORITY_MOROCCO_HABOUS, 2015, 6, 17,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD},
      {"ghana_first_day", HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, 2015, 7, 18,
       HIJRI_AUTHORITY_IN_RULE_PERIOD},
      {"ghana_day_before", HIJRI_AUTHORITY_GHANA_CHIEF_IMAM, 2015, 7, 17,
       HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD}};
  char name[96];
  size_t index;

  check_int("authority_count", (int)HIJRI_AUTHORITY_COUNT, 13);
  check_int("authority_expected_rows",
            (int)(sizeof(EXPECTED) / sizeof(EXPECTED[0])),
            (int)HIJRI_AUTHORITY_COUNT);
  check_true("authority_get_count_is_null",
             hijri_authority_get(HIJRI_AUTHORITY_COUNT) == 0);
  check_true("authority_get_negative_is_null",
             hijri_authority_get((HijriAuthority)-1) == 0);

  for (index = 0; index < sizeof(EXPECTED) / sizeof(EXPECTED[0]); index++) {
    const HijriAuthorityEntry *e = hijri_authority_get(EXPECTED[index].authority);
    const char *key = EXPECTED[index].key;
    snprintf(name, sizeof name, "authority_%s_present", key);
    check_true(name, e != 0 && e->name != 0 && e->name[0] != '\0');
    if (e == 0) {
      continue;
    }
    snprintf(name, sizeof name, "authority_%s_basis", key);
    check_int(name, (int)e->basis, (int)EXPECTED[index].basis);
    snprintf(name, sizeof name, "authority_%s_predicate", key);
    check_int(name, (int)e->predicate, (int)EXPECTED[index].predicate);
    snprintf(name, sizeof name, "authority_%s_latitude", key);
    check_close(name, e->reference.latitude_deg, EXPECTED[index].lat, 1e-12);
    snprintf(name, sizeof name, "authority_%s_longitude", key);
    check_close(name, e->reference.longitude_deg, EXPECTED[index].lon, 1e-12);
    snprintf(name, sizeof name, "authority_%s_elevation", key);
    check_close(name, e->reference.elevation_m, EXPECTED[index].elev, 1e-12);
    snprintf(name, sizeof name, "authority_%s_rule_from", key);
    check_true(name, e->rule_from.year == EXPECTED[index].from[0] &&
                         e->rule_from.month == EXPECTED[index].from[1] &&
                         e->rule_from.day == EXPECTED[index].from[2]);
    snprintf(name, sizeof name, "authority_%s_rule_until", key);
    check_true(name, e->rule_until.year == EXPECTED[index].until[0] &&
                         e->rule_until.month == EXPECTED[index].until[1] &&
                         e->rule_until.day == EXPECTED[index].until[2]);
    snprintf(name, sizeof name, "authority_%s_validation", key);
    check_int(name, (int)e->validation, (int)EXPECTED[index].validation);
    snprintf(name, sizeof name, "authority_%s_validated_supported", key);
    check_int(name, e->validated_supported, EXPECTED[index].supported);
    snprintf(name, sizeof name, "authority_%s_validated_total", key);
    check_int(name, e->validated_total, EXPECTED[index].total);
  }

  /* Counts recomputed from the fixtures, at the entry's own predicate and
   * reference point. */
  for (index = 0; index < sizeof(FIXTURES) / sizeof(FIXTURES[0]); index++) {
    const HijriAuthorityEntry *e = hijri_authority_get(FIXTURES[index].authority);
    int support, early;
    count_start_support(FIXTURES[index].starts, FIXTURES[index].total,
                        &e->reference, e->predicate, &support, &early);
    snprintf(name, sizeof name, "authority_%s_supported_matches_fixture",
             FIXTURES[index].key);
    check_int(name, support, e->validated_supported);
    snprintf(name, sizeof name, "authority_%s_total_matches_fixture",
             FIXTURES[index].key);
    check_int(name, (int)FIXTURES[index].total, e->validated_total);
  }
  {
    const HijriAuthorityEntry *e = hijri_authority_get(HIJRI_AUTHORITY_UMM_AL_QURA);
    const size_t total = sizeof(HIJRI_UMM_OFFICIAL) / sizeof(HIJRI_UMM_OFFICIAL[0]);
    int exact = 0;
    for (index = 0; index < total; index++) {
      const int *row = HIJRI_UMM_OFFICIAL[index];
      HijriDate got;
      if (hijri_authority_from_gregorian(HIJRI_AUTHORITY_UMM_AL_QURA, row[0],
                                         row[1], row[2], &got) ==
              HIJRI_AUTHORITY_IN_RULE_PERIOD &&
          got.day == 1 && got.year == row[3] && got.month == row[4]) {
        exact++;
      }
    }
    check_int("authority_umm_al_qura_supported_matches_fixture", exact,
              e->validated_supported);
    check_int("authority_umm_al_qura_total_matches_fixture", (int)total,
              e->validated_total);
  }
  /* Diyanet: the distinct starts of its two source lists, and how many of
   * them the rule reproduces, the start on day 1 of its month and the day
   * before it in a different month.
   *
   * Mutation record, run on 2026-10-26: the Americas clause in
   * hijri__global_rule_starts disabled by prefixing its condition with
   * `0 &&`, then the test run. Observed FAIL lines, verbatim:
   * FAIL exact/authority_diyanet_supported_matches_fixture actual=167 expected=184
   * Reverted after recording. */
  {
    const HijriAuthorityEntry *e = hijri_authority_get(HIJRI_AUTHORITY_DIYANET);
    const size_t mobile_total =
        sizeof(DIYANET_MOBILE_STARTS) / sizeof(DIYANET_MOBILE_STARTS[0]);
    const size_t vh_total =
        sizeof(DIYANET_VH_STARTS) / sizeof(DIYANET_VH_STARTS[0]);
    int distinct = 0, exact = 0;
    size_t all;
    for (all = 0; all < mobile_total + vh_total; all++) {
      const int *row = all < mobile_total
                           ? DIYANET_MOBILE_STARTS[all]
                           : DIYANET_VH_STARTS[all - mobile_total];
      const double jd = floor(hijri_jd_from_gregorian(row[0], row[1], row[2]));
      size_t earlier;
      int seen = 0, gy, gm;
      double gd_frac;
      HijriDate got = {-1, -1, -1}, before = {-1, -1, -1};
      for (earlier = 0; earlier < all && !seen; earlier++) {
        const int *other = earlier < mobile_total
                               ? DIYANET_MOBILE_STARTS[earlier]
                               : DIYANET_VH_STARTS[earlier - mobile_total];
        seen = other[0] == row[0] && other[1] == row[1] && other[2] == row[2];
      }
      if (seen) {
        continue;
      }
      distinct++;
      hijri_gregorian_from_jd(jd - 1.0 + 0.5, &gy, &gm, &gd_frac);
      if (hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET, row[0],
                                         row[1], row[2], &got) ==
              HIJRI_AUTHORITY_IN_RULE_PERIOD &&
          got.day == 1 && got.year == row[3] && got.month == row[4] &&
          hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET, gy, gm,
                                         (int)floor(gd_frac), &before) !=
              HIJRI_AUTHORITY_UNRESOLVED &&
          (before.year != row[3] || before.month != row[4])) {
        exact++;
      }
    }
    check_int("authority_diyanet_supported_matches_fixture", exact,
              e->validated_supported);
    check_int("authority_diyanet_total_matches_fixture", distinct,
              e->validated_total);
  }

  /* KHGT: the fixture's months the entry returns on day 1. */
  {
    const HijriAuthorityEntry *e =
        hijri_authority_get(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT);
    const size_t total = sizeof(KHGT_STARTS) / sizeof(KHGT_STARTS[0]);
    int exact = 0;
    for (index = 0; index < total; index++) {
      const int *row = KHGT_STARTS[index];
      HijriDate got;
      if (hijri_authority_from_gregorian(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
                                         row[0], row[1], row[2], &got) ==
              HIJRI_AUTHORITY_IN_RULE_PERIOD &&
          got.day == 1 && got.year == row[3] && got.month == row[4]) {
        exact++;
      }
    }
    check_int("authority_muhammadiyah_khgt_supported_matches_fixture", exact,
              e->validated_supported);
    check_int("authority_muhammadiyah_khgt_total_matches_fixture", (int)total,
              e->validated_total);
  }

  for (index = 0; index < sizeof(STATUS) / sizeof(STATUS[0]); index++) {
    HijriDate got = {-1, -1, -1};
    snprintf(name, sizeof name, "authority_status_%s", STATUS[index].name);
    check_int(name,
              (int)hijri_authority_from_gregorian(STATUS[index].authority,
                                                  STATUS[index].y,
                                                  STATUS[index].m,
                                                  STATUS[index].d, &got),
              (int)STATUS[index].status);
    snprintf(name, sizeof name, "authority_status_%s_filled",
             STATUS[index].name);
    check_true(name, got.year != -1);
  }
  {
    HijriDate untouched = {-1, -1, -1};
    check_int("authority_status_out_of_range_unresolved",
              (int)hijri_authority_from_gregorian(HIJRI_AUTHORITY_COUNT, 2025,
                                                  3, 15, &untouched),
              (int)HIJRI_AUTHORITY_UNRESOLVED);
    check_date("authority_status_out_of_range_untouched", untouched, -1, -1,
               -1);
  }

  /* Delegation. Every 97 days from 2019-01-01, 30 dates, which crosses every
   * period bound between 2021 and 2025. The conversion must fill the same
   * date the wrapped function fills, and resolve exactly when it does. */
  for (index = 0; index < sizeof(EXPECTED) / sizeof(EXPECTED[0]); index++) {
    const HijriAuthorityEntry *e = hijri_authority_get(EXPECTED[index].authority);
    const double first_jd = floor(hijri_jd_from_gregorian(2019, 1, 1.0));
    int step, mismatches = 0, resolved = 0;
    /* No public function wraps the global rule or KHGT's table, so there is
     * nothing to delegate to. Their tests check them directly. */
    if (EXPECTED[index].authority == HIJRI_AUTHORITY_DIYANET ||
        EXPECTED[index].authority == HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT) {
      continue;
    }
    for (step = 0; step < 30; step++) {
      int gy, gm;
      double gd_frac;
      HijriDate via_registry = {0, 0, 0}, direct = {0, 0, 0};
      HijriAuthorityStatus status;
      int ok;
      hijri_gregorian_from_jd(first_jd + 97.0 * (double)step + 0.5, &gy, &gm,
                              &gd_frac);
      status = hijri_authority_from_gregorian(EXPECTED[index].authority, gy,
                                              gm, (int)floor(gd_frac),
                                              &via_registry);
      if (e->basis == HIJRI_BASIS_PUBLISHED_TABLE) {
        ok = hijri_umm_al_qura_from_gregorian(gy, gm, (int)floor(gd_frac),
                                              &direct);
      } else {
        ok = hijri_from_gregorian_with_local_predicate(
            gy, gm, (int)floor(gd_frac), &e->reference, e->predicate,
            &direct);
      }
      if ((status != HIJRI_AUTHORITY_UNRESOLVED) != (ok != 0) ||
          via_registry.year != direct.year ||
          via_registry.month != direct.month ||
          via_registry.day != direct.day) {
        mismatches++;
      }
      resolved += (status != HIJRI_AUTHORITY_UNRESOLVED);
    }
    snprintf(name, sizeof name, "authority_%s_delegation_mismatches",
             EXPECTED[index].key);
    check_int(name, mismatches, 0);
    snprintf(name, sizeof name, "authority_%s_delegation_resolved",
             EXPECTED[index].key);
    check_int(name, resolved, 30);
  }

  /* Kinds. Each authority's row in hijri__authority_kind names the converter
   * for its kind. A missing row is null and a shifted row names the wrong
   * converter, and both fail here, not inside a conversion.
   *
   * Mutation record: JAKIM's row in hijri__authority_kind changed to
   * hijri__kind_umm_al_qura, then `make test`. Observed FAIL lines,
   * verbatim:
   * FAIL exact/authority_jakim_delegation_mismatches actual=11 expected=0
   * FAIL synthetic/authority_jakim_kind expected=true
   * Reverted after recording. */
  {
    static const struct {
      const char *key;
      HijriAuthority authority;
      hijri__authority_convert_fn kind;
    } KINDS[] = {
        {"kemenag", HIJRI_AUTHORITY_KEMENAG, hijri__kind_local_predicate},
        {"jakim", HIJRI_AUTHORITY_JAKIM, hijri__kind_local_predicate},
        {"muis", HIJRI_AUTHORITY_MUIS, hijri__kind_local_predicate},
        {"brunei", HIJRI_AUTHORITY_BRUNEI_KHEU, hijri__kind_local_predicate},
        {"umm_al_qura", HIJRI_AUTHORITY_UMM_AL_QURA, hijri__kind_umm_al_qura},
        {"muhammadiyah", HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL,
         hijri__kind_local_predicate},
        {"diyanet", HIJRI_AUTHORITY_DIYANET, hijri__kind_global_rule},
        {"muhammadiyah_khgt", HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
         hijri__kind_khgt},
        {"egypt", HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA,
         hijri__kind_local_predicate},
        {"pakistan", HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL,
         hijri__kind_local_predicate},
        {"bangladesh", HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING,
         hijri__kind_local_predicate},
        {"morocco", HIJRI_AUTHORITY_MOROCCO_HABOUS,
         hijri__kind_local_predicate},
        {"ghana", HIJRI_AUTHORITY_GHANA_CHIEF_IMAM,
         hijri__kind_local_predicate}};
    check_int("authority_kind_rows", (int)(sizeof KINDS / sizeof KINDS[0]),
              (int)HIJRI_AUTHORITY_COUNT);
    for (index = 0; index < sizeof KINDS / sizeof KINDS[0]; index++) {
      snprintf(name, sizeof name, "authority_%s_kind", KINDS[index].key);
      check_true(name,
                 hijri__authority_kind[KINDS[index].authority] ==
                     KINDS[index].kind);
    }
  }
}

/* hijri_authority_from_gregorian_announced: the registry corrected by a
 * caller's announced month starts.
 *
 * The fixture is the official Kemenag calendar, KEMENAG_STARTS, Rajab 1445
 * through Rajab 1448, and as announcements the seven of its starts that
 * docs/research/2026-08-01-kemenag-reference.md lists as independently
 * announced by the government. Over every day of that window the test
 * counts days that differ from the official calendar, once for the registry
 * alone and once with the announcements. Both counts are pinned as
 * observed, the second must be lower, and every day still wrong must lie in
 * a month that neither an announcement nor the month before it reached.
 *
 * It also pins that every month the corrected calendar produces in the
 * window is 29 or 30 days long, that an empty list returns exactly the
 * registry's answer, each of the five status values, and that each kind of
 * inconsistent list is rejected with the output untouched.
 *
 * Mutation record, run on 2026-10-16. Each change was made alone to
 * hijri.h and reverted afterwards.
 *
 * Loosening the 30-day cap to 31 days (next_start > cur_start + 31.0)
 * produced:
 *   FAIL exact/announced_cap_2025_03_01_is_1_ramadan actual=1446-08-31 expected=1446-09-01
 *
 * Loosening the list gap check to 31 days a month (gap > 31.0 * months)
 * produced:
 *   FAIL exact/announced_invalid_gap_31_days actual=3 expected=-1
 *   FAIL synthetic/announced_invalid_gap_31_days_untouched expected=true
 *
 * Disabling the rejoin of the computed calendar (if (0 && !from_list &&
 * !clamped)) produced:
 *   FAIL exact/announced_status_rejoined_computed actual=3 expected=1
 *   FAIL exact/announced_cap_rejoin_status actual=3 expected=1
 *
 * Making the month-label check never reject produced:
 *   FAIL exact/announced_label_three_days_early actual=3 expected=-1
 *   FAIL exact/announced_label_three_days_late actual=3 expected=-1
 *   FAIL exact/announced_label_month_label_one_late actual=3 expected=-1
 *
 * Reverting any of them restores 2713 checks with 0 failures.
 *
 * Mutation record, run on 2026-11-03, for the window the next entry sets.
 * Disabling both tests in hijri__announced_window (if (0 && start < lo) and
 * if (0 && start > hi)) produced:
 *   FAIL exact/announced_window_umm_late_status actual=1 expected=3
 *   FAIL exact/announced_window_umm_late_2026_02_18 actual=1447-09-01 expected=1447-08-30
 *   FAIL exact/announced_window_jakim_late_2026_02_19 actual=1447-09-01 expected=1447-08-30
 *   FAIL exact/announced_window_umm_rejoin_2026_02_18 actual=1447-09-01 expected=1447-08-30
 *   FAIL exact/announced_window_umm_walk_2025_07_27 actual=1447-01-31 expected=1447-01-30
 *   FAIL exact/announced_window_umm_walk_2025_06_27 actual=1447-01-01 expected=1446-12-30
 *   FAIL exact/announced_window_day_sequence_violations actual=8 expected=0
 *
 * Reverting it restores 3156 checks with 0 failures. */
static void test_authority_announced(void) {
  /* Indices into KEMENAG_STARTS of the seven announced starts, with the
   * Hijri month each began. KEMENAG_STARTS[0] is 1 Rajab 1445. */
  static const int ANNOUNCED_INDEX[] = {2, 3, 14, 15, 26, 29, 30};
  const int announced_count =
      (int)(sizeof(ANNOUNCED_INDEX) / sizeof(ANNOUNCED_INDEX[0]));
  const int official_count =
      (int)(sizeof(KEMENAG_STARTS) / sizeof(KEMENAG_STARTS[0]));
  HijriAnnouncedStart announced[sizeof(ANNOUNCED_INDEX) /
                                sizeof(ANNOUNCED_INDEX[0])];
  int is_announced[sizeof(KEMENAG_STARTS) / sizeof(KEMENAG_STARTS[0])];
  double official_jd[sizeof(KEMENAG_STARTS) / sizeof(KEMENAG_STARTS[0])];
  int index;

  for (index = 0; index < official_count; index++) {
    official_jd[index] = floor(hijri_jd_from_gregorian(
        KEMENAG_STARTS[index][0], KEMENAG_STARTS[index][1],
        (double)KEMENAG_STARTS[index][2]));
    is_announced[index] = 0;
  }
  for (index = 0; index < announced_count; index++) {
    int i = ANNOUNCED_INDEX[index];
    announced[index].start.year = KEMENAG_STARTS[i][0];
    announced[index].start.month = KEMENAG_STARTS[i][1];
    announced[index].start.day = KEMENAG_STARTS[i][2];
    announced[index].hijri_year = 1445 + (6 + i) / 12;
    announced[index].hijri_month = (6 + i) % 12 + 1;
    is_announced[i] = 1;
  }

  /* The Kemenag window, day by day. */
  {
    int registry_wrong = 0, announced_wrong = 0, unexplained = 0;
    int run_length = 0, bad_lengths = 0, runs = 0;
    HijriDate previous = {0, 0, 0};
    double jd;
    for (jd = official_jd[0]; jd < official_jd[official_count - 1]; jd++) {
      int i = 0, gy, gm, official_year, official_month, official_day;
      double gd_frac;
      HijriDate plain = {0, 0, 0}, corrected = {0, 0, 0};
      while (i + 1 < official_count && official_jd[i + 1] <= jd) i++;
      official_year = 1445 + (6 + i) / 12;
      official_month = (6 + i) % 12 + 1;
      official_day = (int)(jd - official_jd[i]) + 1;
      hijri_gregorian_from_jd(jd + 0.5, &gy, &gm, &gd_frac);
      hijri_authority_from_gregorian(HIJRI_AUTHORITY_KEMENAG, gy, gm,
                                     (int)floor(gd_frac), &plain);
      hijri_authority_from_gregorian_announced(
          HIJRI_AUTHORITY_KEMENAG, announced, announced_count, gy, gm,
          (int)floor(gd_frac), &corrected);
      if (plain.year != official_year || plain.month != official_month ||
          plain.day != official_day) {
        registry_wrong++;
      }
      if (corrected.year != official_year ||
          corrected.month != official_month ||
          corrected.day != official_day) {
        announced_wrong++;
        if (is_announced[i] || (i > 0 && is_announced[i - 1])) {
          unexplained++;
        }
      }
      /* Month lengths. A run is closed when the month changes, and only
       * runs that both start and end inside the window are judged. */
      if (corrected.year == previous.year &&
          corrected.month == previous.month) {
        run_length++;
      } else {
        if (runs > 0 && (run_length < 29 || run_length > 30)) {
          bad_lengths++;
        }
        if (previous.year != 0) runs++;
        run_length = 1;
      }
      previous = corrected;
    }
    check_int("announced_kemenag_registry_wrong_days", registry_wrong,
              90);
    check_int("announced_kemenag_corrected_wrong_days", announced_wrong,
              30);
    check_true("announced_kemenag_correction_helps",
               announced_wrong < registry_wrong);
    check_int("announced_kemenag_wrong_days_in_announced_reach", unexplained,
              0);
    check_int("announced_kemenag_month_lengths_outside_29_30", bad_lengths, 0);
  }

  /* Each status value. */
  {
    HijriDate got = {-1, -1, -1};
    check_int("announced_status_from_announcement",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, announced, announced_count, 2025,
                  3, 1, &got),
              (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
    check_date("announced_2025_03_01_is_1_ramadan_1446", got, 1446, 9, 1);
    check_int("announced_status_before_first_in_period",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, announced, announced_count, 2024,
                  1, 20, &got),
              (int)HIJRI_ANNOUNCED_COMPUTED_IN_RULE_PERIOD);
    check_int("announced_status_before_first_outside_period",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, announced, announced_count, 2020,
                  1, 1, &got),
              (int)HIJRI_ANNOUNCED_COMPUTED_OUTSIDE_RULE_PERIOD);
    check_int("announced_status_rejoined_computed",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, announced, announced_count, 2026,
                  10, 1, &got),
              (int)HIJRI_ANNOUNCED_COMPUTED_IN_RULE_PERIOD);
    got.year = -1;
    check_int("announced_status_out_of_range_authority",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_COUNT, announced, announced_count, 2025, 3,
                  1, &got),
              (int)HIJRI_ANNOUNCED_UNRESOLVED);
    check_true("announced_status_out_of_range_untouched", got.year == -1);
  }

  /* The 30-day cap. The computed Sha'ban 1446 starts 2025-01-31 and runs
   * 30 days. Announcing it one day early, 2025-01-30, would leave it 31
   * days if the computed Ramadan start were kept, so Ramadan must start on
   * 2025-03-01. The walk rejoins the computed calendar at Syawal. */
  {
    static const HijriAnnouncedStart EARLY[] = {{{2025, 1, 30}, 1446, 8}};
    HijriDate got = {-1, -1, -1};
    check_int("announced_cap_status",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, EARLY, 1, 2025, 3, 1, &got),
              (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
    check_date("announced_cap_2025_03_01_is_1_ramadan", got, 1446, 9, 1);
    check_int("announced_cap_rejoin_status",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, EARLY, 1, 2025, 3, 31, &got),
              (int)HIJRI_ANNOUNCED_COMPUTED_IN_RULE_PERIOD);
    check_date("announced_cap_2025_03_31_is_1_syawal", got, 1446, 10, 1);
  }

  /* A month label the calculation does not place within two days of the
   * entry's date. The computed Ramadan 1446 starts 2025-03-02. Two days
   * either side is accepted, three is rejected, and so is a label one month
   * off on the right day. */
  {
    static const struct {
      const char *name;
      HijriAnnouncedStart a;
      int y, m, d;
      HijriAnnouncedStatus status;
    } LABEL[] = {
        {"two_days_early", {{2025, 2, 28}, 1446, 9}, 2025, 3, 5,
         HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT},
        {"two_days_late", {{2025, 3, 4}, 1446, 9}, 2025, 3, 5,
         HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT},
        {"three_days_early", {{2025, 2, 27}, 1446, 9}, 2025, 3, 5,
         HIJRI_ANNOUNCED_INVALID_LIST},
        {"three_days_late", {{2025, 3, 5}, 1446, 9}, 2025, 3, 5,
         HIJRI_ANNOUNCED_INVALID_LIST},
        {"month_label_one_late", {{2025, 3, 2}, 1446, 10}, 2035, 3, 1,
         HIJRI_ANNOUNCED_INVALID_LIST}};
    char name[96];
    size_t l;
    for (l = 0; l < sizeof(LABEL) / sizeof(LABEL[0]); l++) {
      HijriDate got = {-1, -1, -1};
      HijriAnnouncedStatus status = hijri_authority_from_gregorian_announced(
          HIJRI_AUTHORITY_KEMENAG, &LABEL[l].a, 1, LABEL[l].y, LABEL[l].m,
          LABEL[l].d, &got);
      snprintf(name, sizeof name, "announced_label_%s", LABEL[l].name);
      check_int(name, (int)status, (int)LABEL[l].status);
      if (status == HIJRI_ANNOUNCED_INVALID_LIST) {
        snprintf(name, sizeof name, "announced_label_%s_untouched",
                 LABEL[l].name);
        check_true(name, got.year == -1);
      }
    }
  }

  /* Inconsistent lists. */
  {
    static const struct {
      const char *name;
      HijriAnnouncedStart a, b;
    } BAD[] = {
        {"out_of_order", {{2025, 3, 31}, 1446, 10}, {{2025, 3, 1}, 1446, 9}},
        {"month_13", {{2025, 3, 1}, 1446, 13}, {{2025, 3, 31}, 1446, 10}},
        {"gap_31_days", {{2025, 3, 1}, 1446, 9}, {{2025, 4, 1}, 1446, 10}},
        {"gap_28_days", {{2025, 3, 1}, 1446, 9}, {{2025, 3, 29}, 1446, 10}},
        {"label_skips_a_month",
         {{2025, 3, 1}, 1446, 9}, {{2025, 3, 31}, 1446, 11}},
        {"invalid_gregorian", {{2025, 2, 30}, 1446, 9},
         {{2025, 3, 31}, 1446, 10}}};
    char name[96];
    size_t b;
    for (b = 0; b < sizeof(BAD) / sizeof(BAD[0]); b++) {
      HijriAnnouncedStart list[2];
      HijriDate got = {-1, -1, -1};
      list[0] = BAD[b].a;
      list[1] = BAD[b].b;
      snprintf(name, sizeof name, "announced_invalid_%s", BAD[b].name);
      check_int(name,
                (int)hijri_authority_from_gregorian_announced(
                    HIJRI_AUTHORITY_KEMENAG, list, 2, 2025, 3, 15, &got),
                (int)HIJRI_ANNOUNCED_INVALID_LIST);
      snprintf(name, sizeof name, "announced_invalid_%s_untouched",
               BAD[b].name);
      check_true(name, got.year == -1);
    }
  }

  /* A later entry holds the months before it to 29 or 30 days. In each
   * case the next entry disagrees with the registry, and the registry's own
   * answer would number the day before it as day 1 too, or run a month to
   * 31 days. */
  {
    static const HijriAnnouncedStart UMM_LATE[] = {{{2026, 2, 19}, 1447, 9}};
    static const HijriAnnouncedStart JAKIM_LATE[] = {{{2026, 2, 20}, 1447, 9}};
    static const HijriAnnouncedStart UMM_REJOIN[] = {{{2025, 6, 26}, 1447, 1},
                                                    {{2026, 2, 19}, 1447, 9}};
    static const HijriAnnouncedStart UMM_WALK[] = {{{2025, 5, 29}, 1446, 12},
                                                  {{2025, 7, 28}, 1447, 2}};
    static const HijriAnnouncedStart WRONG_LABEL[] = {
        {{2025, 3, 2}, 1446, 10}};
    HijriDate got = {-1, -1, -1};
    int day, day_31 = 0;
    check_int("announced_window_umm_late_status",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_UMM_AL_QURA, UMM_LATE, 1, 2026, 2, 18, &got),
              (int)HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT);
    check_date("announced_window_umm_late_2026_02_18", got, 1447, 8, 30);
    hijri_authority_from_gregorian_announced(HIJRI_AUTHORITY_JAKIM, JAKIM_LATE,
                                             1, 2026, 2, 19, &got);
    check_date("announced_window_jakim_late_2026_02_19", got, 1447, 8, 30);
    for (day = 0; day < 50; day++) {
      int gy, gm;
      double gd_frac;
      hijri_gregorian_from_jd(
          floor(hijri_jd_from_gregorian(2026, 1, 1.0)) + (double)day + 0.5,
          &gy, &gm, &gd_frac);
      hijri_authority_from_gregorian_announced(HIJRI_AUTHORITY_JAKIM,
                                               JAKIM_LATE, 1, gy, gm,
                                               (int)floor(gd_frac), &got);
      if (got.day == 31) day_31++;
    }
    check_int("announced_window_jakim_late_no_day_31", day_31, 0);
    hijri_authority_from_gregorian_announced(HIJRI_AUTHORITY_UMM_AL_QURA,
                                             UMM_REJOIN, 2, 2026, 2, 18, &got);
    check_date("announced_window_umm_rejoin_2026_02_18", got, 1447, 8, 30);
    hijri_authority_from_gregorian_announced(HIJRI_AUTHORITY_UMM_AL_QURA,
                                             UMM_WALK, 2, 2025, 7, 27, &got);
    check_date("announced_window_umm_walk_2025_07_27", got, 1447, 1, 30);
    hijri_authority_from_gregorian_announced(HIJRI_AUTHORITY_UMM_AL_QURA,
                                             UMM_WALK, 2, 2025, 6, 27, &got);
    check_date("announced_window_umm_walk_2025_06_27", got, 1446, 12, 30);
    got.year = -1;
    check_int("announced_window_wrong_label_before_entry",
              (int)hijri_authority_from_gregorian_announced(
                  HIJRI_AUTHORITY_KEMENAG, WRONG_LABEL, 1, 2025, 2, 1, &got),
              (int)HIJRI_ANNOUNCED_INVALID_LIST);
    check_true("announced_window_wrong_label_untouched", got.year == -1);
  }

  /* Every list above, day by day from 60 days before its first entry to 60
   * days after its last: consecutive days count up by one inside a month, a
   * new month starts on day 1, and every month that starts and ends inside
   * the range runs 29 or 30 days. */
  {
    static const HijriAnnouncedStart EARLY[] = {{{2025, 1, 30}, 1446, 8}};
    static const HijriAnnouncedStart TWO_EARLY[] = {{{2025, 2, 28}, 1446, 9}};
    static const HijriAnnouncedStart TWO_LATE[] = {{{2025, 3, 4}, 1446, 9}};
    static const HijriAnnouncedStart UMM_LATE[] = {{{2026, 2, 19}, 1447, 9}};
    static const HijriAnnouncedStart JAKIM_LATE[] = {{{2026, 2, 20}, 1447, 9}};
    static const HijriAnnouncedStart UMM_REJOIN[] = {{{2025, 6, 26}, 1447, 1},
                                                    {{2026, 2, 19}, 1447, 9}};
    static const HijriAnnouncedStart UMM_WALK[] = {{{2025, 5, 29}, 1446, 12},
                                                  {{2025, 7, 28}, 1447, 2}};
    const struct {
      HijriAuthority authority;
      const HijriAnnouncedStart *starts;
      int count;
    } LISTS[] = {{HIJRI_AUTHORITY_KEMENAG, announced, announced_count},
                 {HIJRI_AUTHORITY_KEMENAG, EARLY, 1},
                 {HIJRI_AUTHORITY_KEMENAG, TWO_EARLY, 1},
                 {HIJRI_AUTHORITY_KEMENAG, TWO_LATE, 1},
                 {HIJRI_AUTHORITY_UMM_AL_QURA, UMM_LATE, 1},
                 {HIJRI_AUTHORITY_JAKIM, JAKIM_LATE, 1},
                 {HIJRI_AUTHORITY_UMM_AL_QURA, UMM_REJOIN, 2},
                 {HIJRI_AUTHORITY_UMM_AL_QURA, UMM_WALK, 2}};
    int bad = 0;
    size_t l;
    for (l = 0; l < sizeof(LISTS) / sizeof(LISTS[0]); l++) {
      const HijriAnnouncedStart *s = LISTS[l].starts;
      double first = floor(hijri_jd_from_gregorian(
          s[0].start.year, s[0].start.month, (double)s[0].start.day));
      double last = floor(hijri_jd_from_gregorian(
          s[LISTS[l].count - 1].start.year, s[LISTS[l].count - 1].start.month,
          (double)s[LISTS[l].count - 1].start.day));
      HijriDate prev = {0, 0, 0};
      int run = 0, closed = 0;
      double jd;
      for (jd = first - 60.0; jd < last + 60.0; jd++) {
        int gy, gm;
        double gd_frac;
        HijriDate got = {0, 0, 0};
        hijri_gregorian_from_jd(jd + 0.5, &gy, &gm, &gd_frac);
        hijri_authority_from_gregorian_announced(
            LISTS[l].authority, s, LISTS[l].count, gy, gm,
            (int)floor(gd_frac), &got);
        if (jd > first - 60.0 && got.year == prev.year &&
            got.month == prev.month) {
          if (got.day != prev.day + 1) bad++;
          run++;
        } else {
          if (jd > first - 60.0 && got.day != 1) bad++;
          if (closed && (run < 29 || run > 30)) bad++;
          if (jd > first - 60.0) closed = 1;
          run = 1;
        }
        prev = got;
      }
    }
    check_int("announced_window_day_sequence_violations", bad, 0);
  }

  /* An empty list returns exactly the registry's answer. */
  {
    int authority, mismatches = 0;
    for (authority = 0; authority < (int)HIJRI_AUTHORITY_COUNT; authority++) {
      const double first_jd = floor(hijri_jd_from_gregorian(2019, 1, 1.0));
      int step;
      for (step = 0; step < 30; step++) {
        int gy, gm;
        double gd_frac;
        HijriDate registry = {0, 0, 0}, empty = {0, 0, 0};
        HijriAuthorityStatus a;
        HijriAnnouncedStatus b;
        hijri_gregorian_from_jd(first_jd + 97.0 * (double)step + 0.5, &gy,
                                &gm, &gd_frac);
        a = hijri_authority_from_gregorian((HijriAuthority)authority, gy, gm,
                                           (int)floor(gd_frac), &registry);
        b = hijri_authority_from_gregorian_announced(
            (HijriAuthority)authority, 0, 0, gy, gm, (int)floor(gd_frac),
            &empty);
        if ((int)a != (int)b || registry.year != empty.year ||
            registry.month != empty.month || registry.day != empty.day) {
          mismatches++;
        }
      }
    }
    check_int("announced_empty_list_matches_registry", mismatches, 0);
  }
}

/* Status-return contract for the conjunction finders (the roadmap's
 * pre-v1.0 gate). Non-finite input reports HIJRI_EVENT_NOT_FOUND with the
 * result untouched; valid input reports OK with a Julian Day bit-identical
 * to the pre-conversion implementation (values captured before the
 * signature change; tolerance 1e-9 day = 86 microseconds, far below the
 * bisection bracket of ~4e-13 day, so any solver change trips it).
 *
 * Mutation-tested on 2026-08-01: stripping the non-finite guard and
 * found-check from hijri_find_previous_conjunction fails
 * conj_status_nan_input (actual=0) and both result-untouched checks;
 * halving the search bisection to 20 iterations fails
 * conj_bitident_next_2024_06_01 (diff 4.7e-8 vs tol 1e-9). Reverting
 * either restores 498 checks, 0 failures. The infinity guard in the
 * search helper is deliberately NOT mutation-tested: removing it makes
 * the scan non-terminating (inf + 0.5 <= inf), a hang rather than a
 * failure. */
static void test_conjunction_status_returns(void) {
  double untouched = 12345.0;
  double jd;

  check_int("conj_status_nan_input",
            hijri_find_previous_conjunction(NAN, &untouched),
            HIJRI_EVENT_NOT_FOUND);
  check_close("conj_status_nan_result_untouched", untouched, 12345.0, 0.0);
  check_int("conj_status_inf_input",
            hijri_find_next_conjunction(INFINITY, &untouched),
            HIJRI_EVENT_NOT_FOUND);
  check_close("conj_status_inf_result_untouched", untouched, 12345.0, 0.0);

  check_int("conj_status_prev_ok",
            hijri_find_previous_conjunction(
                hijri_jd_from_gregorian(2025, 3, 1.0), &jd),
            HIJRI_EVENT_OK);
  check_close("conj_bitident_prev_2025_03_01", jd, 2460734.531549764, 1e-9);
  check_int("conj_status_next_ok",
            hijri_find_next_conjunction(
                hijri_jd_from_gregorian(2024, 6, 1.0), &jd),
            HIJRI_EVENT_OK);
  check_close("conj_bitident_next_2024_06_01", jd, 2460468.026246262, 1e-9);
  check_int("conj_status_relevant_ok",
            hijri_find_relevant_conjunction(
                hijri_jd_from_gregorian(2022, 4, 1.5), &jd),
            HIJRI_EVENT_OK);
  check_close("conj_bitident_relevant_2022_04_01", jd, 2459670.766591638,
              1e-9);
}

/* Each predicate's boolean structure, written a SECOND time, by hand, from
 * the criterion rather than from hijri_predicate_margins. The duplication is
 * the entire mechanism of test_decision_margins below. Recombining the
 * reported per-term results with an INDEPENDENT expression of the same logic
 * is what detects the margin table drifting from the predicate switch. Do not
 * factor this into a shared table, and do not call
 * hijri_local_predicate_evaluate here: either collapses the two expressions
 * into one and deletes the safeguard while leaving a test that always passes.
 *
 * The `moonset_status == HIJRI_EVENT_OK` guard the two moonset predicates
 * carry is absent on purpose. It is availability, not a term, and a failed
 * moonset leaves lag_time_minutes NAN, so the lag term already reports a NAN
 * margin and does not pass. */
static int recombine_margins(HijriLocalPredicate predicate,
                             const HijriDecisionMargins *m) {
  switch (predicate) {
  case HIJRI_PREDICATE_MABIMS_1992:
    return m->terms[0].passes && m->terms[1].passes && m->terms[2].passes;
  case HIJRI_PREDICATE_MABIMS_2021:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_WUJUDUL_HILAL:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES:
    return m->terms[0].passes;
  case HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA:
    return m->terms[0].passes && m->terms[1].passes;
  case HIJRI_PREDICATE_YALLOP_A:
  case HIJRI_PREDICATE_YALLOP_A_OR_B:
    return m->terms[0].passes;
  default:
    return 0;
  }
}

/* Mutation record for test_decision_margins. Each entry was produced by making
 * the edit, running `make test`, copying the FAIL lines out of the real
 * output, and editing the value back.
 *
 * 1. HIJRI_PREDICATE_WUJUDUL_HILAL's upper-limb term had `strict` flipped
 *    from 1 to 0 in hijri_predicate_margins. Observed:
 *      FAIL exact/margins_wujudul_hilal_term1_strict actual=0 expected=1
 *      Hijri tests: 2403 checks, 1 failures
 *    Only the operator table caught it. The grid invariant could not, since
 *    the two operators differ only at a margin of exactly zero and no
 *    computed evening lands there. This is why step 8 fabricates the
 *    boundary case rather than looking for one in the ephemeris.
 *
 * 2. HIJRI_PREDICATE_MABIMS_2021's altitude term reported
 *    HIJRI_MABIMS_1992_ALTITUDE_DEG instead of HIJRI_MABIMS_2021_ALTITUDE_DEG
 *    in hijri_predicate_margins only, leaving the predicate switch untouched.
 *    Observed:
 *      FAIL exact/margins_mabims_2021_term0_threshold actual=2.000000000000 expected=3.000000000000 diff=1.000000000000 tol=0.000000000000
 *      FAIL exact/margins_boundary_mabims_2021_term0_zero actual=1.000000000000 expected=0.000000000000 diff=1.000000000000 tol=0.000000000000
 *      Hijri tests: 2403 checks, 2 failures
 *    The grid invariant did not catch this one either. A 2 deg versus 3 deg
 *    altitude changes the answer only when the altitude falls between them
 *    AND the topocentric elongation clears 6.4 deg, which no grid row hit.
 *    The threshold table is what constrains this, not the invariant.
 *
 * 3. HIJRI_PREDICATE_MABIMS_1992's moon-age term was dropped from
 *    hijri_predicate_margins, leaving count at 2. Observed:
 *      FAIL exact/margins_mabims_1992_count actual=2 expected=3
 *      FAIL exact/margins_mabims_1992_term2_identity actual=0 expected=4
 *      FAIL exact/margins_mabims_1992_term2_unit actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202608 actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202609 actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202610 actual=0 expected=1
 *      Hijri tests: 2303 checks, 6 failures
 *    Here the invariant does fire, on the rows where the age term alone
 *    carried the decision.
 *
 * 4. The predicate switch's HIJRI_PREDICATE_MABIMS_1992 case was reverted to
 *    the old disjunctive form, `(alt AND elong) OR age`, while
 *    recombine_margins below was left conjunctive. Observed:
 *      FAIL exact/mabims_1992_altitude_below_others_pass actual=1 expected=0
 *      FAIL exact/mabims_1992_elongation_below_others_pass actual=1 expected=0
 *      FAIL exact/mabims_1992_age_below_others_pass actual=1 expected=0
 *      FAIL exact/mabims_1992_age_only_old_form_fails actual=1 expected=0
 *      FAIL exact/margins_invariant_jakarta_mabims_1992_202606 actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202608 actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202609 actual=0 expected=1
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202610 actual=0 expected=1
 *      Hijri tests: 2499 checks, 8 failures
 *    Reverted after recording.
 *
 * 5. recombine_margins's MABIMS 1992 case alone was reverted to
 *    `(m->terms[0].passes && m->terms[1].passes) || m->terms[2].passes`,
 *    while the predicate switch stayed conjunctive. Observed:
 *      FAIL exact/margins_invariant_jakarta_mabims_1992_202606 actual=1 expected=0
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202608 actual=1 expected=0
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202609 actual=1 expected=0
 *      FAIL exact/margins_invariant_lat60_mabims_1992_202610 actual=1 expected=0
 *      Hijri tests: 2499 checks, 4 failures
 *    Reverted after recording.
 */
/* A circumpolar status is a claim about the whole window, so it has to be
 * checkable against the window. Before issue #82 both finders classified a
 * failed search from one sample at jd + 0.5, treating it as the extremum.
 * That is local noon for the Sun and an arbitrary lunar phase for the Moon,
 * which inverted 820 of 3162 moonset failures across latitude -89 to 89.
 *
 * This walks a small high-latitude grid and, whenever a finder claims
 * NEVER_RISES or NEVER_SETS, verifies the claim against a one-minute scan of
 * the same window. The grid is deliberately small so make test stays quick;
 * the full sweep lives in docs/research. */
static void test_setting_status_matches_the_window(void) {
  static const int lats[] = {-85, -81, -67, 63, 71, 78};
  static const int days[] = {18, 60, 102, 188, 252, 281, 318};
  size_t li, di;
  int checked_never_rises = 0, checked_never_sets = 0, checked_not_found = 0;

  for (li = 0; li < sizeof(lats) / sizeof(lats[0]); li++) {
    for (di = 0; di < sizeof(days) / sizeof(days[0]); di++) {
      HijriLocation loc = {(double)lats[li], 0.0, 0.0, "status_grid"};
      double jd0 = hijri_jd_from_gregorian(2026, 1, 1.0) + days[di];
      int moon;

      for (moon = 0; moon < 2; moon++) {
        double result = 0.0;
        HijriEventStatus st =
            moon ? hijri_find_moonset(jd0, &loc,
                                      &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL,
                                      &result)
                 : hijri_find_sunset(jd0, &loc,
                                     &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL,
                                     &result);
        double lowest = 1.0e9, highest = -1.0e9;
        int i;
        char name[96];

        if (st == HIJRI_EVENT_OK)
          continue;

        for (i = 0; i <= 1440; i++) {
          double jd = jd0 + (double)i / 1440.0;
          double alt =
              moon ? hijri__moon_upper_limb_altitude(
                         jd, &loc, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL)
                   : hijri__sun_upper_limb_altitude(
                         jd, &loc, &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
          if (alt < lowest)
            lowest = alt;
          if (alt > highest)
            highest = alt;
        }

        snprintf(name, sizeof(name), "status_window_%s_lat%+d_doy%d",
                 moon ? "moon" : "sun", lats[li], days[di]);

        if (st == HIJRI_EVENT_NEVER_RISES) {
          check_true(name, highest <= 0.0);
          checked_never_rises++;
        } else if (st == HIJRI_EVENT_NEVER_SETS) {
          check_true(name, lowest > 0.0);
          checked_never_sets++;
        } else {
          /* NOT_FOUND claims only that no setting was bracketed, so the
           * check is that it is not hiding a case one of the two above
           * would have described correctly. */
          check_true(name, !(highest <= 0.0) && !(lowest > 0.0));
          checked_not_found++;
        }
      }
    }
  }

  /* Without these the loop above could silently stop exercising the branches
   * it exists to cover, and pass by checking nothing. The counts are the
   * ones this grid produces today. */
  check_true("status_window_saw_never_rises", checked_never_rises > 0);
  check_true("status_window_saw_never_sets", checked_never_sets > 0);
  check_true("status_window_saw_not_found", checked_not_found > 0);
}

/* MABIMS 2021 is one criterion serving four states, and only Indonesia has an
   official published calendar behind it. The obvious hope is that a fixture at
   Jakarta therefore covers Malaysia, Brunei and Singapore, since it is the same
   predicate through the same code path and all four sit inside the latitude
   band #84 measured as flat.

   It does not, because the predicate is not location-invariant. This pins the
   divergence so the hope cannot quietly return, and so a change to the
   criterion or to the sunset and moonset solvers moves a committed number
   instead of passing unnoticed.

   A differing verdict is a differing month start, so these counts are
   disagreeing month starts rather than an abstract residual.

   The window is 2022 to 2026 for two reasons. It lies wholly after the
   February 2022 Kemenag circular that made 3 and 6.4 govern, so no evening
   here is the criterion being applied to a period it did not rule. And the
   calendar path costs enough per day that comparing full Hijri dates over ten
   years took about 70 seconds, against roughly 8 for this. Comparing the
   verdict measures the same phenomenon at the point the decision is made.

   These numbers are a relationship between four coordinates, not a defect
   rate. They show an Indonesian fixture cannot transfer. They do not show the
   library is wrong at the other three. test_muis_official_calendar,
   test_malaysia_official_calendar and test_brunei_official_calendar bear on
   that, for the published calendar each one covers.

   Elevations are chosen rather than sourced. hijri.h documents elevation as
   deliberately nearly inert, with the measurements behind that in
   docs/research/2026-08-01 and 2026-08-05, so these counts should not be
   sensitive to them.

   All four sites run under HIJRI_SUNSET_CONVENTION_KEMENAG, and whether
   Malaysia, Brunei and Singapore each use it was not researched. That
   assumption was measured rather than left hanging, because if those states
   set their horizon differently the counts above would understate the real
   disagreement.

   The library offers one alternative. KEMENAG and MUHAMMADIYAH are
   numerically identical, both {0.575, 959.63}, so the only distinguishable
   choice is ASTRONOMICAL at 0.5667 deg of refraction, a difference of 0.0083
   deg. Running all four capitals both ways, every evening from 2000 to 2049
   with a moonset after sunset, 70572 evenings:

       sunset moves          at most 2.19 s
       altitude moves        at most 0.008950 deg
       elongation moves      at most 0.000470 deg
       verdicts that flip    1, all four sites combined

   The altitude figure exceeds the 0.0070 deg DE440 error bar, so the
   convention is not inert the way elevation is. It is nearly inert in effect.
   The single flip is Jakarta on 2043-02-23, altitude 3.004561 under Kemenag
   against 2.996663 under astronomical, straddling the 3 deg threshold by less
   than the error bar in both directions, so that evening is undecidable
   regardless of convention. Its elongation is 174.19 deg, a full Moon, so it
   is mid-month and not a month-start decision at all.

   Zero month starts moved in fifty years across four capitals. Against three
   to seven month starts in five years from location alone, the convention
   assumption is two orders of magnitude below the effect being measured, and
   the counts above stand whichever convention those three states use.

   Mutation record, two mutations, each applied alone and then reverted.

   Swapping topocentric_elongation_deg for geocentric_elongation_deg in the
   MABIMS 2021 case, which is the incoherent pairing hijri.h warns about
   directly above that comparison, moved every count:
     FAIL exact/mabims_divergence_singapore_differ actual=4 expected=3
     FAIL exact/mabims_divergence_kuala_lumpur_differ actual=6 expected=5
     FAIL exact/mabims_divergence_bandar_seri_begawan_differ actual=5 expected=7

   Changing HIJRI_MABIMS_2021_ALTITUDE_DEG from 3.0 to 3.1 moved nothing here.
   That is recorded because it says what this test does not catch: a uniform
   shift of the threshold moves all four capitals together and leaves the
   divergence between them untouched. This test guards location sensitivity,
   not the threshold values, which the exact/mabims_2021_* checks above
   already pin. */
static void test_mabims_states_diverge(void) {
  static const int month_len[12] = {31, 28, 31, 30, 31, 30,
                                    31, 31, 30, 31, 30, 31};
  const HijriLocation jakarta = {-6.2088, 106.8456, 8.0, "Jakarta"};
  static const struct {
    const char *name;
    HijriLocation loc;
    int expected_comparable;
    int expected_differ;
  } sites[] = {
      {"singapore", {1.3521, 103.8198, 15.0, "Singapore"}, 1758, 3},
      {"kuala_lumpur", {3.1390, 101.6869, 56.0, "Kuala Lumpur"}, 1757, 5},
      {"bandar_seri_begawan", {4.9031, 114.9398, 10.0, "Bandar Seri"}, 1757, 7},
  };

  for (unsigned s = 0; s < sizeof sites / sizeof *sites; s++) {
    int comparable = 0, differing = 0;
    for (int y = 2022; y <= 2026; y++) {
      int feb = ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) ? 29 : 28;
      for (int m = 1; m <= 12; m++) {
        int len = (m == 2) ? feb : month_len[m - 1];
        for (int d = 1; d <= len; d++) {
          HijriEveningParameters pj = hijri_compute_evening_parameters(
              y, m, d, &jakarta, &HIJRI_SUNSET_CONVENTION_KEMENAG);
          HijriEveningParameters po = hijri_compute_evening_parameters(
              y, m, d, &sites[s].loc, &HIJRI_SUNSET_CONVENTION_KEMENAG);
          if (!pj.moonset_after_sunset || !po.moonset_after_sunset) continue;
          comparable++;
          if (hijri_local_predicate_evaluate(HIJRI_PREDICATE_MABIMS_2021,
                                             &pj) !=
              hijri_local_predicate_evaluate(HIJRI_PREDICATE_MABIMS_2021, &po))
            differing++;
        }
      }
    }
    char name[96];
    snprintf(name, sizeof name, "mabims_divergence_%s_comparable",
             sites[s].name);
    check_int(name, comparable, sites[s].expected_comparable);
    snprintf(name, sizeof name, "mabims_divergence_%s_differ", sites[s].name);
    check_int(name, differing, sites[s].expected_differ);
  }
}

static void test_decision_margins(void) {
  static const struct {
    HijriLocalPredicate predicate;
    const char *name;
    int count;
    HijriDecisionTerm terms[HIJRI_MAX_DECISION_TERMS];
    HijriUnit units[HIJRI_MAX_DECISION_TERMS];
    double thresholds[HIJRI_MAX_DECISION_TERMS];
    int strict[HIJRI_MAX_DECISION_TERMS];
  } table[] = {
      {HIJRI_PREDICATE_MABIMS_1992,
       "mabims_1992",
       3,
       {HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_TERM_GEOCENTRIC_ELONGATION,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_DEGREES, HIJRI_UNIT_DEGREES, HIJRI_UNIT_HOURS},
       {HIJRI_MABIMS_1992_ALTITUDE_DEG, HIJRI_MABIMS_1992_ELONGATION_DEG,
        HIJRI_MABIMS_1992_AGE_HOURS},
       {0, 0, 0}},
      {HIJRI_PREDICATE_MABIMS_2021,
       "mabims_2021",
       2,
       {HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_TERM_TOPOCENTRIC_ELONGATION,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_DEGREES, HIJRI_UNIT_DEGREES, HIJRI_UNIT_HOURS},
       {HIJRI_MABIMS_2021_ALTITUDE_DEG, HIJRI_MABIMS_2021_ELONGATION_DEG,
        0.0},
       {0, 0, 0}},
      {HIJRI_PREDICATE_WUJUDUL_HILAL,
       "wujudul_hilal",
       2,
       {HIJRI_TERM_MOON_AGE, HIJRI_TERM_MOON_UPPER_LIMB_ALTITUDE,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_HOURS, HIJRI_UNIT_DEGREES, HIJRI_UNIT_HOURS},
       {0.0, HIJRI_WUJUDUL_HILAL_LIMB_DEG, 0.0},
       {1, 1, 0}},
      {HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
       "lag_at_least_5_minutes",
       1,
       {HIJRI_TERM_LAG_TIME, HIJRI_TERM_MOON_AGE, HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_MINUTES, HIJRI_UNIT_HOURS, HIJRI_UNIT_HOURS},
       {HIJRI_LAG_THRESHOLD_MINUTES, 0.0, 0.0},
       {0, 0, 0}},
      {HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8,
       "altitude_5_elongation_8",
       2,
       {HIJRI_TERM_MOON_CENTER_ALTITUDE, HIJRI_TERM_GEOCENTRIC_ELONGATION,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_DEGREES, HIJRI_UNIT_DEGREES, HIJRI_UNIT_HOURS},
       {HIJRI_RESEARCH_ALTITUDE_DEG, HIJRI_RESEARCH_ELONGATION_DEG, 0.0},
       {0, 0, 0}},
      {HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
       "conjunction_and_moonset",
       2,
       {HIJRI_TERM_MOON_AGE, HIJRI_TERM_LAG_TIME, HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_HOURS, HIJRI_UNIT_MINUTES, HIJRI_UNIT_HOURS},
       {0.0, 0.0, 0.0},
       {1, 1, 0}},
      {HIJRI_PREDICATE_GEOCENTRIC_ALTITUDE_5_ELONGATION_8,
       "geocentric_altitude_5_elongation_8",
       2,
       {HIJRI_TERM_MOON_GEOCENTRIC_ALTITUDE, HIJRI_TERM_GEOCENTRIC_ELONGATION,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_DEGREES, HIJRI_UNIT_DEGREES, HIJRI_UNIT_HOURS},
       {HIJRI_RESEARCH_ALTITUDE_DEG, HIJRI_RESEARCH_ELONGATION_DEG, 0.0},
       {0, 0, 0}},
      {HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA,
       "egypt_dar_al_ifta",
       2,
       {HIJRI_TERM_LAG_TIME, HIJRI_TERM_MOON_AGE_AT_MOONSET,
        HIJRI_TERM_MOON_AGE},
       {HIJRI_UNIT_MINUTES, HIJRI_UNIT_HOURS, HIJRI_UNIT_HOURS},
       {HIJRI_EGYPT_LAG_MINUTES, HIJRI_EGYPT_AGE_AT_MOONSET_HOURS, 0.0},
       {1, 0, 0}},
      {HIJRI_PREDICATE_YALLOP_A,
       "yallop_a",
       1,
       {HIJRI_TERM_YALLOP_Q},
       {HIJRI_UNIT_NONE},
       {HIJRI_YALLOP_ZONE_A_Q},
       {1}},
      {HIJRI_PREDICATE_YALLOP_A_OR_B,
       "yallop_a_or_b",
       1,
       {HIJRI_TERM_YALLOP_Q},
       {HIJRI_UNIT_NONE},
       {HIJRI_YALLOP_ZONE_B_Q},
       {1}},
  };
  static const HijriLocation sites[] = {
      {-6.2088, 106.8456, 8.0, "jakarta"},
      {21.4225, 39.8262, 240.0, "mecca"},
      {45.0, 0.0, 0.0, "lat45"},
      {60.0, 0.0, 0.0, "lat60"},
  };
  /* One fabricated evening per predicate, with every quantity that predicate
   * tests placed EXACTLY on its own threshold. Fabricating rather than
   * computing is what makes the boundary exact instead of subject to whatever
   * the ephemeris happens to produce. */
  const HijriEveningParameters boundary[] = {
      parameters(HIJRI_MABIMS_1992_ALTITUDE_DEG, 0.0,
                 HIJRI_MABIMS_1992_ELONGATION_DEG, 0.0,
                 HIJRI_MABIMS_1992_AGE_HOURS, 0.0, 1, 1),
      parameters(HIJRI_MABIMS_2021_ALTITUDE_DEG, 0.0, 0.0,
                 HIJRI_MABIMS_2021_ELONGATION_DEG, 0.0, 0.0, 1, 1),
      parameters(0.0, HIJRI_WUJUDUL_HILAL_LIMB_DEG, 0.0, 0.0, 0.0, 0.0, 1, 1),
      parameters(0.0, 0.0, 0.0, 0.0, 0.0, HIJRI_LAG_THRESHOLD_MINUTES, 1, 1),
      parameters(HIJRI_RESEARCH_ALTITUDE_DEG, 0.0,
                 HIJRI_RESEARCH_ELONGATION_DEG, 0.0, 0.0, 0.0, 1, 1),
      parameters(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1, 1),
      parameters(HIJRI_RESEARCH_ALTITUDE_DEG, 0.0,
                 HIJRI_RESEARCH_ELONGATION_DEG, 0.0, 0.0, 0.0, 1, 1),
      parameters(0.0, 0.0, 0.0, 0.0, HIJRI_EGYPT_AGE_AT_MOONSET_HOURS,
                 HIJRI_EGYPT_LAG_MINUTES, 1, 1),
      with_q(HIJRI_YALLOP_ZONE_A_Q),
      with_q(HIJRI_YALLOP_ZONE_B_Q),
  };
  size_t predicate_index;
  size_t site_index;
  int year;
  int month;
  int term_index;
  char name[128];

  /* The reported threshold must be the public constant the predicate reads,
   * so the table cannot report one number while the criterion tests another.
   * The unit, term identity and count are asserted here too, since a dropped
   * or misfiled term is the other way the table can stop describing the
   * criterion. */
  for (predicate_index = 0;
       predicate_index < sizeof(table) / sizeof(table[0]);
       predicate_index++) {
    HijriEveningParameters any =
        parameters(1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1, 1);
    HijriDecisionMargins m =
        hijri_predicate_margins(table[predicate_index].predicate, &any);
    snprintf(name, sizeof(name), "margins_%s_count",
             table[predicate_index].name);
    check_int(name, m.count, table[predicate_index].count);
    for (term_index = 0; term_index < table[predicate_index].count;
         term_index++) {
      snprintf(name, sizeof(name), "margins_%s_term%d_identity",
               table[predicate_index].name, term_index);
      check_int(name, (int)m.terms[term_index].term,
                (int)table[predicate_index].terms[term_index]);
      snprintf(name, sizeof(name), "margins_%s_term%d_unit",
               table[predicate_index].name, term_index);
      check_int(name, (int)m.terms[term_index].unit,
                (int)table[predicate_index].units[term_index]);
      snprintf(name, sizeof(name), "margins_%s_term%d_threshold",
               table[predicate_index].name, term_index);
      check_close(name, m.terms[term_index].threshold,
                  table[predicate_index].thresholds[term_index], 0.0);
      snprintf(name, sizeof(name), "margins_%s_term%d_strict",
               table[predicate_index].name, term_index);
      check_int(name, m.terms[term_index].strict,
                table[predicate_index].strict[term_index]);
    }
  }

  /* The anti-drift invariant, over four sites and twenty four consecutive
   * months. Recombining the reported per-term results with the criterion's
   * own boolean structure must give the predicate back, term for term. */
  for (site_index = 0; site_index < sizeof(sites) / sizeof(sites[0]);
       site_index++) {
    for (year = 2025; year <= 2026; year++) {
      for (month = 1; month <= 12; month++) {
        HijriEveningParameters p = hijri_compute_evening_parameters(
            year, month, 15, &sites[site_index],
            &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
        for (predicate_index = 0;
             predicate_index < sizeof(table) / sizeof(table[0]);
             predicate_index++) {
          HijriDecisionMargins m =
              hijri_predicate_margins(table[predicate_index].predicate, &p);
          snprintf(name, sizeof(name), "margins_invariant_%s_%s_%04d%02d",
                   sites[site_index].name, table[predicate_index].name, year,
                   month);
          check_int(name,
                    recombine_margins(table[predicate_index].predicate, &m),
                    hijri_local_predicate_evaluate(
                        table[predicate_index].predicate, &p) != 0);
          for (term_index = 0; term_index < m.count; term_index++) {
            if (isnan(m.terms[term_index].value))
              continue;
            snprintf(name, sizeof(name),
                     "margins_arith_%s_%s_%04d%02d_term%d",
                     sites[site_index].name, table[predicate_index].name,
                     year, month, term_index);
            check_true(name, m.terms[term_index].margin ==
                                 m.terms[term_index].value -
                                     m.terms[term_index].threshold);
          }
        }
      }
    }
  }

  /* Strictness of the conjunctive MABIMS 1992 form against the disjunctive
   * form it replaced. The old expression is written here a SECOND time, by
   * hand, as a local copy kept only to prove the direction of the change: it
   * must never be reintroduced into hijri.h. Over the same grid the
   * anti-drift invariant above uses, no evening may pass the new conjunctive
   * predicate while failing this old disjunctive one, since the new form is
   * strictly narrower. */
  for (site_index = 0; site_index < sizeof(sites) / sizeof(sites[0]);
       site_index++) {
    for (year = 2025; year <= 2026; year++) {
      for (month = 1; month <= 12; month++) {
        HijriEveningParameters p = hijri_compute_evening_parameters(
            year, month, 15, &sites[site_index],
            &HIJRI_SUNSET_CONVENTION_ASTRONOMICAL);
        int new_form =
            hijri_local_predicate_evaluate(HIJRI_PREDICATE_MABIMS_1992, &p);
        int old_form =
            (p.moon_center_geometric_altitude_deg >=
                 HIJRI_MABIMS_1992_ALTITUDE_DEG &&
             p.geocentric_elongation_deg >= HIJRI_MABIMS_1992_ELONGATION_DEG) ||
            (p.moon_age_hours >= HIJRI_MABIMS_1992_AGE_HOURS);
        snprintf(name, sizeof(name), "mabims_1992_strictness_%s_%04d%02d",
                 sites[site_index].name, year, month);
        check_true(name, !new_form || old_form);
      }
    }
  }

  /* Exactly on the threshold, the operator alone decides. */
  for (predicate_index = 0;
       predicate_index < sizeof(table) / sizeof(table[0]);
       predicate_index++) {
    HijriDecisionMargins m = hijri_predicate_margins(
        table[predicate_index].predicate, &boundary[predicate_index]);
    for (term_index = 0; term_index < m.count; term_index++) {
      snprintf(name, sizeof(name), "margins_boundary_%s_term%d_zero",
               table[predicate_index].name, term_index);
      check_close(name, m.terms[term_index].margin, 0.0, 0.0);
      snprintf(name, sizeof(name), "margins_boundary_%s_term%d_passes",
               table[predicate_index].name, term_index);
      check_int(name, m.terms[term_index].passes,
                m.terms[term_index].strict ? 0 : 1);
    }
  }

  /* A hair above each Yallop bound passes, and the predicate agrees. */
  {
    HijriEveningParameters over_a = with_q(HIJRI_YALLOP_ZONE_A_Q + 1e-9);
    HijriEveningParameters over_b = with_q(HIJRI_YALLOP_ZONE_B_Q + 1e-9);
    check_int("yallop_a_above_bound",
              hijri_local_predicate_evaluate(HIJRI_PREDICATE_YALLOP_A,
                                             &over_a),
              1);
    check_int("yallop_a_or_b_above_bound",
              hijri_local_predicate_evaluate(HIJRI_PREDICATE_YALLOP_A_OR_B,
                                             &over_b),
              1);
  }
  {
    HijriEveningParameters on_a = with_q(HIJRI_YALLOP_ZONE_A_Q);
    HijriEveningParameters on_b = with_q(HIJRI_YALLOP_ZONE_B_Q);
    check_int("yallop_a_on_bound",
              hijri_local_predicate_evaluate(HIJRI_PREDICATE_YALLOP_A, &on_a),
              0);
    check_int("yallop_a_or_b_on_bound",
              hijri_local_predicate_evaluate(HIJRI_PREDICATE_YALLOP_A_OR_B,
                                             &on_b),
              0);
  }

  /* Sunset never found, so every quantity is NAN. Every term of every
   * predicate must report a NAN margin and must not pass. */
  {
    HijriEveningParameters dark =
        parameters(NAN, NAN, NAN, NAN, NAN, NAN, 0, 0);
    dark.sunset_status = HIJRI_EVENT_NOT_FOUND;
    dark.moonset_status = HIJRI_EVENT_NOT_FOUND;
    dark.yallop_q = NAN;
    for (predicate_index = 0;
         predicate_index < sizeof(table) / sizeof(table[0]);
         predicate_index++) {
      HijriDecisionMargins m =
          hijri_predicate_margins(table[predicate_index].predicate, &dark);
      for (term_index = 0; term_index < m.count; term_index++) {
        snprintf(name, sizeof(name), "margins_nosunset_%s_term%d_margin_nan",
                 table[predicate_index].name, term_index);
        check_int(name, isnan(m.terms[term_index].margin) != 0, 1);
        snprintf(name, sizeof(name), "margins_nosunset_%s_term%d_no_pass",
                 table[predicate_index].name, term_index);
        check_int(name, m.terms[term_index].passes, 0);
      }
    }
  }

  /* Sunset found, moonset not. The interesting case: the moon-age term must
   * still report a real margin while the lag term reports NAN, which is how
   * the NAN margin stands in for the availability guard the predicates spell
   * out as moonset_status == HIJRI_EVENT_OK. */
  {
    HijriEveningParameters no_moonset =
        parameters(4.0, 5.0, 9.0, 9.0, 30.0, NAN, 1, 0);
    HijriDecisionMargins conj;
    HijriDecisionMargins lag;
    no_moonset.moonset_status = HIJRI_EVENT_NOT_FOUND;

    conj = hijri_predicate_margins(HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET,
                                   &no_moonset);
    check_int("margins_nomoonset_age_margin_real",
              isnan(conj.terms[0].margin) != 0, 0);
    check_close("margins_nomoonset_age_margin", conj.terms[0].margin, 30.0,
                0.0);
    check_int("margins_nomoonset_age_passes", conj.terms[0].passes, 1);
    check_int("margins_nomoonset_lag_margin_nan",
              isnan(conj.terms[1].margin) != 0, 1);
    check_int("margins_nomoonset_lag_no_pass", conj.terms[1].passes, 0);
    check_int("margins_nomoonset_conjunction_predicate_false",
              hijri_local_predicate_evaluate(
                  HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET, &no_moonset),
              0);

    lag = hijri_predicate_margins(HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES,
                                  &no_moonset);
    check_int("margins_nomoonset_lag5_margin_nan",
              isnan(lag.terms[0].margin) != 0, 1);
    check_int("margins_nomoonset_lag5_no_pass", lag.terms[0].passes, 0);
    check_int("margins_nomoonset_lag5_predicate_false",
              hijri_local_predicate_evaluate(
                  HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES, &no_moonset),
              0);
  }
}

int main(void) {
  test_julian_day();
  test_tabular_calendar();
  test_binary_criteria();
  test_yallop();
  test_odeh();
  test_relevant_conjunction();
  test_orchestration();
  test_local_evening_date();
  test_umm_al_qura_policy();
  test_umm_al_qura_official_calendar();
  test_umm_al_qura_day_sequence_coherent();
  test_umm_al_qura_table_boundaries();
  test_moonset_crossing_convention();
  test_crescent_equivalence_property();
  test_solar_position_pin();
  test_evening_field_contracts();
  test_geocentric_altitude_predicate();
  test_pedoman_worked_example();
  test_kemenag_official_calendar();
  test_kemenag_published_quantities();
  test_muhammadiyah_official_calendar();
  test_egypt_official_calendar();
  test_pakistan_official_calendar();
  test_bangladesh_official_calendar();
  test_morocco_official_calendar();
  test_ghana_official_calendar();
  test_muis_official_calendar();
  test_malaysia_official_calendar();
  test_brunei_official_calendar();
  test_diyanet_published_calendar();
  test_khgt_published_calendar();
  test_authority_registry();
  test_authority_announced();
  test_conjunction_status_returns();
  test_setting_status_matches_the_window();
  test_decision_margins();
  test_mabims_states_diverge();
  check_true("all_predicate_enums_represented",
             HIJRI_PREDICATE_YALLOP_A_OR_B - HIJRI_PREDICATE_MABIMS_1992 + 1 ==
                 10);
  printf("Hijri tests: %d checks, %d failures\n", checks, failures);
  return failures == 0 ? 0 : 1;
}
