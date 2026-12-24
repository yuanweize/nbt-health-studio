// SPDX-License-Identifier: MPL-2.0
/* Unit tests of the data core (no SDK, no window): decoding, data quality,
 * health rules, fault codes, definition files, units, trips and the journal.
 * `make unit` builds and runs them; they also run under the sanitizers. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "core/analysis.hpp"
#include "core/cds.hpp"
#include "core/defs.hpp"
#include "core/demo.hpp"
#include "core/dtc.hpp"
#include "core/health.hpp"
#include "core/history.hpp"
#include "core/journal.hpp"
#include "core/obd.hpp"
#include "core/profile.hpp"
#include "core/regen.hpp"
#include "core/signals.hpp"
#include "core/store.hpp"
#include "core/trip.hpp"
#include "core/units.hpp"

using namespace hs;

static int g_failed = 0, g_checks = 0;

#define CHECK(cond)                                                    \
  do {                                                                 \
    ++g_checks;                                                        \
    if (!(cond)) {                                                     \
      ++g_failed;                                                      \
      fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
    }                                                                  \
  } while (0)
#define NEAR(a, b, eps) CHECK(fabs((a) - (b)) <= (eps))

static void test_catalog() {
  CHECK(signal_by_key("coolant") == kCoolant);
  CHECK(signal_by_key("nope") == -1);
  for (int i = 0; i < kSignalCount; ++i) {
    CHECK(signal_by_key(signal_def(i).key) == i);  // keys unique
    CHECK(signal_def(i).period_ms > 0);
  }
  CHECK(signal_is_custom(kCustom0) && !signal_is_custom(kRpm));
}

static void test_store_quality() {
  Store st;
  Snapshot s;
  st.snapshot(1000, &s);
  CHECK(s.r[kCoolant].quality == kQualNone);  // never "0 degrees"
  st.set(kCoolant, 90, kSrcCarData, 1000);
  st.snapshot(1500, &s);
  CHECK(s.r[kCoolant].quality == kQualLive);
  NEAR(s.r[kCoolant].value, 90, 0.01);
  st.snapshot(1000 + stale_after_ms(signal_def(kCoolant).period_ms) + 1, &s);
  CHECK(s.r[kCoolant].quality == kQualStale);
  CHECK(!fresh(s.r[kCoolant]) && has_value(s.r[kCoolant]));
  /* A better source wins; a worse one does not overwrite a fresh value. */
  st.set(kCoolant, 91, kSrcUdsStandard, 2000);
  st.set(kCoolant, 50, kSrcCarData, 2100);
  st.snapshot(2200, &s);
  NEAR(s.r[kCoolant].value, 91, 0.01);
  CHECK(s.r[kCoolant].source == kSrcUdsStandard);
  /* ...but fills in once the better one is stale. */
  st.set(kCoolant, 52, kSrcCarData, 20000);
  st.snapshot(20100, &s);
  NEAR(s.r[kCoolant].value, 52, 0.01);
  st.set(kRpm, NAN, kSrcCarData, 100);
  st.snapshot(200, &s);
  CHECK(s.r[kRpm].quality == kQualNone);  // NaN is no reading
  st.unsupported(kEgt, kSrcUdsStandard);
  st.snapshot(300, &s);
  CHECK(s.r[kEgt].quality == kQualUnsupported);
  st.set(kSpeed, 10, kSrcDemo, 100);
  st.snapshot(200, &s);
  CHECK(s.r[kSpeed].quality == kQualSimulated);
}

static void test_history() {
  Store st;
  for (uint64_t t = 1; t <= 30000; t += 500) {
    if (t < 15000) st.set(kRpm, 800, kSrcCarData, t);
    st.tick(t);
  }
  float h[kHistoryPoints];
  const int n = st.history(kRpm, h, kHistoryPoints);
  CHECK(n >= 11 && n <= 13);
  CHECK(h[0] == 800);
  CHECK(h[n - 1] != h[n - 1]);  // a gap (NaN) once the value went stale
  /* A long pause leaves no backlog of points. */
  st.tick(10000000);
  CHECK(st.history(kRpm, h, kHistoryPoints) <= n + 1);
}

static void test_obd() {
  PidSet set;
  set.clear();
  const uint8_t bitmap[4] = {0x98, 0x3B, 0x80, 0x13};  // 01 04 05 0B 0C 0D 0F 10 11 13 1C 20
  CHECK(obd_parse_support(0x00, bitmap, 4, &set));
  CHECK(set.has(0x01) && set.has(0x04) && set.has(0x05) && set.has(0x0C) && set.has(0x20));
  CHECK(!set.has(0x02) && !set.has(0x0E));
  Store st;
  ObdContext ctx = {0, 0};
  const uint8_t rpm[2] = {0x1A, 0xF8};  // 6904 / 4 = 1726 rpm
  CHECK(obd_decode(0x0C, rpm, 2, &ctx, &st, kSrcUdsStandard, 100) == 1);
  const uint8_t cool[1] = {130};
  obd_decode(0x05, cool, 1, &ctx, &st, kSrcUdsStandard, 100);
  const uint8_t volt[2] = {0x37, 0x6E};  // 14190 mV
  obd_decode(0x42, volt, 2, &ctx, &st, kSrcUdsStandard, 100);
  const uint8_t baro[1] = {98};
  obd_decode(0x33, baro, 1, &ctx, &st, kSrcUdsStandard, 100);
  const uint8_t map[1] = {198};
  obd_decode(0x0B, map, 1, &ctx, &st, kSrcUdsStandard, 100);
  const uint8_t dpf[5] = {0x03, 0x1B, 0x58, 0x1A, 0x90};  // 7000/10-40 = 660; 6800/10-40 = 640
  CHECK(obd_decode(0x7C, dpf, 5, &ctx, &st, kSrcUdsStandard, 100) == 2);
  const uint8_t mil[4] = {0x82, 0, 0, 0};
  obd_decode(0x01, mil, 4, &ctx, &st, kSrcUdsStandard, 100);
  const uint8_t short_data[1] = {1};
  CHECK(obd_decode(0x0C, short_data, 1, &ctx, &st, kSrcUdsStandard, 100) == 0);  // too short
  Snapshot s;
  st.snapshot(200, &s);
  NEAR(s.r[kRpm].value, 1726, 0.1);
  NEAR(s.r[kCoolant].value, 90, 0.1);
  NEAR(s.r[kModuleVoltage].value, 14.19, 0.001);
  NEAR(s.r[kBoost].value, 100, 0.1);
  CHECK(s.r[kBoost].quality == kQualLive);  // baro known: not estimated
  NEAR(s.r[kDpfInTemp].value, 660, 0.1);
  NEAR(s.r[kDpfOutTemp].value, 640, 0.1);
  CHECK(s.r[kMil].value == 1 && s.r[kObdDtcCount].value == 2);
  /* Torque needs the reference torque first. */
  const uint8_t pct[1] = {175};
  CHECK(obd_decode(0x62, pct, 1, &ctx, &st, kSrcUdsStandard, 100) == 0);
  const uint8_t ref[2] = {0x02, 0x30};  // 560 Nm
  obd_decode(0x63, ref, 2, &ctx, &st, kSrcUdsStandard, 100);
  CHECK(obd_decode(0x62, pct, 1, &ctx, &st, kSrcUdsStandard, 100) == 1);
  st.snapshot(200, &s);
  NEAR(s.r[kTorque].value, 280, 0.1);
}

static void test_cds() {
  double v = 0;
  CHECK(json_number("{\"temperature\":{\"engine\":90,\"oil\":96}}", "oil", &v) && v == 96);
  CHECK(json_number("{\"temperatureExterior\":-3.5}", "temperatureExterior", &v) && v == -3.5);
  CHECK(!json_number("{\"temperature\":{\"engine\":90}}", "temperature", &v));  // an object
  CHECK(!json_number("{\"a\":\"oil\",\"b\":1}", "oil", &v));  // a string equal to the key
  CHECK(!json_number("", "x", &v) && !json_number(NULL, "x", &v));
  Store st;
  CdsVehicleInfo info = {-1, -1, -1};
  CHECK(cds_decode(kCdsTemperature, "{\"temperature\":{\"engine\":88,\"oil\":-48}}", &st, 10, &info) == 1);
  CHECK(cds_decode(kCdsFuel, "{\"fuel\":{\"range\":612,\"reserve\":0,\"tanklevel\":47}}", &st, 10, &info) == 2);
  cds_decode(kCdsEngineInfo, "{\"info\":{\"numberOfGears\":8,\"numberOfCylinders\":6,\"fuelType\":2}}", &st, 10, &info);
  CHECK(info.cylinders == 6 && info.gears == 8 && info.fuel_type == 2);
  Snapshot s;
  st.snapshot(20, &s);
  CHECK(s.r[kOilTemp].quality == kQualNone);  // -48: no reading
  CHECK(s.r[kFuelLitres].value == 47 && s.r[kRange].value == 612);
  for (int i = 0; i < kCdsCount; ++i) CHECK(strchr(cds_name(i), '.') != NULL);
  for (int i = 0; i < kCdsCount; ++i) CHECK(strcmp(cds_name(i), "vehicle.VIN") != 0);  // privacy
}

static void test_dtc() {
  char t[8];
  dtc_obd_text(0x0401, t);
  CHECK(!strcmp(t, "P0401"));
  dtc_obd_text(0xC123, t);
  CHECK(!strcmp(t, "U0123"));
  dtc_obd_text(0x1234, t);
  CHECK(!strcmp(t, "P1234"));
  CHECK(dtc_obd_class(0x0401).generic && !dtc_obd_class(0x1234).generic);
  CHECK(dtc_obd_class(0x2463).generic && dtc_obd_class(0x3400).generic && !dtc_obd_class(0x3000).generic);
  Dtc d[8];
  const uint8_t with_count[] = {0x43, 0x02, 0x04, 0x01, 0x24, 0x63};
  CHECK(dtc_parse_obd(with_count, sizeof(with_count), kDtcObdStored, 0x12, d, 8) == 2);
  CHECK(d[0].code == 0x0401 && d[1].code == 0x2463);
  const uint8_t no_count[] = {0x43, 0x04, 0x01, 0x00, 0x00};
  CHECK(dtc_parse_obd(no_count, sizeof(no_count), kDtcObdStored, 0x12, d, 8) == 1);
  CHECK(dtc_parse_obd(no_count, 1, kDtcObdStored, 0x12, d, 8) == 0);
  const uint8_t bad[] = {0x7F, 0x03, 0x11};
  CHECK(dtc_parse_obd(bad, sizeof(bad), kDtcObdStored, 0x12, d, 8) == -1);
  const uint8_t uds[] = {0x48, 0x0A, 0x2B, 0x09, 0x93, 0x00, 0x11, 0x08, 0xFF};
  CHECK(dtc_parse_uds(uds, sizeof(uds), 0x29, d, 8) == 2);  // the trailing byte ignored
  CHECK(d[0].code == 0x480A2B && d[0].status == 0x09 && dtc_severity(d[0]) == 3);
  CHECK(dtc_severity(d[1]) == 2);
  dtc_unit_text(d[0].code, t);
  CHECK(!strcmp(t, "480A2B"));
  CHECK(dtc_parse_uds(uds, sizeof(uds), 0x29, d, 1) == 1);  // capacity respected
}

static void test_health() {
  Store st;
  HealthMemory m;
  health_init(&m);
  HealthReport h;
  Snapshot s;
  st.snapshot(1000, &s);
  HealthInput in = {&s, -1, NULL, NULL};
  health_evaluate(in, &m, &h);
  CHECK(h.overall == kLvlUnknown);  // nothing to judge is never OK
  CHECK(h.drive == kDriveUnknown);  // unknown speed is never "parked"
  for (int k = 0; k < kSysCount; ++k) CHECK(h.sys[k].level == kLvlUnknown);

  st.set(kCoolant, 90, kSrcCarData, 1000);
  st.set(kSpeed, 0, kSrcCarData, 1000);
  st.set(kRpm, 800, kSrcCarData, 1000);
  st.set(kModuleVoltage, 14.1f, kSrcUdsStandard, 1000);
  st.snapshot(1000, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysCooling].level == kLvlOk);
  CHECK(h.sys[kSysElectrical].level == kLvlOk);
  CHECK(h.drive != kDriveParked);  // standing still, but not yet for 2 s
  st.set(kSpeed, 0, kSrcCarData, 3500);
  st.set(kRpm, 800, kSrcCarData, 3500);
  st.set(kCoolant, 115, kSrcCarData, 3500);
  st.set(kModuleVoltage, 12.0f, kSrcUdsStandard, 3500);
  st.snapshot(3500, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.drive == kDriveParked);
  CHECK(h.sys[kSysCooling].level == kLvlWarn && h.sys[kSysCooling].signal == kCoolant);
  CHECK(h.sys[kSysElectrical].level == kLvlWarn && h.sys[kSysElectrical].reason == kRsnVoltLowRunning);
  CHECK(h.overall == kLvlWarn);
  /* Engine off: 12.4 V at rest is fine; 12.0 V is low. */
  st.set(kRpm, 0, kSrcCarData, 4000);
  st.set(kModuleVoltage, 12.4f, kSrcUdsStandard, 4000);
  st.snapshot(4000, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysElectrical].level == kLvlOk);
  st.set(kModuleVoltage, 12.0f, kSrcUdsStandard, 4100);
  st.snapshot(4100, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysElectrical].reason == kRsnVoltLowRest);
  st.set(kModuleVoltage, 11.2f, kSrcUdsStandard, 4200);
  st.snapshot(4200, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysElectrical].level == kLvlCrit);
  /* Moving. */
  st.set(kSpeed, 40, kSrcCarData, 5000);
  st.snapshot(5000, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.drive == kDriveMoving);
  /* Stale values are not judged. */
  st.snapshot(60000, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysCooling].level == kLvlUnknown && h.sys[kSysCooling].reason == kRsnStale);
  CHECK(h.drive == kDriveUnknown);
  /* A system whose every value the car said it lacks is "not reported". */
  Store st2;
  for (int i = 0; i < kSignalCount; ++i)
    if (signal_def(i).system == kSysClimate) st2.unsupported(i, kSrcUdsStandard);
  st2.snapshot(10, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysClimate].level == kLvlAbsent);
  /* Low fuel is a notice. */
  Store st3;
  st3.set(kFuelLevelPct, 8, kSrcUdsStandard, 10);
  st3.snapshot(20, &s);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysFuel].level == kLvlInfo);
}

static void test_defs() {
  DefinitionSet set;
  defs_clear(&set);
  defs_add_built_in(&set);
  const int built_in = set.count;
  CHECK(built_in == 5);
  const char csv[] =
      "id,label,unit,ecu,did,pos,type,mul,div,add,min,max,rate\n"
      "# a comment\n"
      "battery_soc,,,40,DD7C,1,u8,1,1,0,0,100\n"
      "ibs_current,IBS current,A,12,ABCD,3,s16,1,100,0,,,fast\n"
      "gearbox_temp,,,18,DA12,1,u16,1,1,-40,,\n"
      "broken,line\n"
      "x,,,ZZ,1,1,u8,1,1,0,,\n";
  const int added = defs_parse(&set, "test.csv", csv, sizeof(csv) - 1);
  CHECK(added == 3);
  CHECK(set.error_count == 2);
  CHECK(set.count == built_in + 2);  // the gearbox line replaced the built-in one
  const Definition* soc = NULL;
  const Definition* ibs = NULL;
  for (int i = 0; i < set.count; ++i) {
    if (set.defs[i].signal == kBatteryCharge) soc = &set.defs[i];
    if (set.defs[i].signal == kCustom0) ibs = &set.defs[i];
  }
  CHECK(soc && soc->ecu == 0x40 && soc->did == 0xDD7C && soc->parked_only);
  CHECK(ibs && ibs->fast && ibs->is_signed && !strcmp(ibs->label, "IBS current") && !strcmp(ibs->unit, "A"));
  const uint8_t rec[4] = {0x00, 0x00, 0xFF, 0x38};  // -200 / 100 = -2.00
  float v = 0;
  CHECK(ibs && defs_value(*ibs, rec, 4, &v));
  NEAR(v, -2.0, 0.001);
  CHECK(ibs && !defs_value(*ibs, rec, 3, &v));  // too short
  Definition dpf = set.defs[1];  // built-in DPF inlet temperature: raw/31.9683 - 50
  const uint8_t r2[2] = {0x4E, 0x20};  // 20000 -> 575.6
  CHECK(dpf.signal == kDpfInTemp && defs_value(dpf, r2, 2, &v));
  NEAR(v, 575.6, 0.1);
}

static void test_units() {
  Units metric = {false, kPressBar}, imp = {true, kPressPsi};
  NEAR(units_convert(kQTemp, 100, imp), 212, 0.01);
  NEAR(units_convert(kQPressure, 100, metric), 1.0, 0.001);
  NEAR(units_convert(kQPressure, 100, imp), 14.5, 0.01);
  NEAR(units_convert(kQConsumption, 7.0f, imp), 33.6, 0.1);
  CHECK(!strcmp(units_label(kQTemp, metric), "\xc2\xb0" "C"));
  char b[16];
  format_value(b, sizeof(b), -0.001f, 1);
  CHECK(!strcmp(b, "0.0"));
  format_value(b, sizeof(b), NAN, 1);
  CHECK(!strcmp(b, "-"));
  format_value(b, sizeof(b), 14.256f, 2);
  CHECK(!strcmp(b, "14.26"));
}

static void test_trip_and_demo() {
  Store st;
  TripMeter tm;
  Snapshot s;
  Trip ended;
  bool done = false;
  uint64_t t = 1;
  for (; t < 700000; t += 1000) {
    demo_step(&st, t, t, kDemoFull);
    st.snapshot(t, &s);
    done = tm.update(s, 1766580000, &ended) || done;
  }
  CHECK(tm.current().active);
  CHECK(tm.current().distance_km > 5 && !tm.current().distance_estimated);  // the odometer
  CHECK(tm.current().fuel_l > 0);
  CHECK(tm.current().regen_seen);
  /* Then nothing: the trip ends after two minutes. */
  for (; t < 900000; t += 1000) {
    st.snapshot(t, &s);
    done = tm.update(s, 1766580000, &ended) || done;
  }
  CHECK(done && !tm.current().active);
  Service sv = {186000, 0, 0};
  CHECK(service_used_percent(sv, 193500, 15000) == 50);
  sv.oil_done_km = -1;
  CHECK(service_used_percent(sv, 193500, 15000) == -1);
  /* Brake fluid: months since the mark; unknown without a mark or a clock. */
  CHECK(service_brake_months(sv, 1766580000) == -1);
  sv.brake_done_wall = 1766580000 - 13LL * 2629746 - 100;
  CHECK(service_brake_months(sv, 1766580000) == 13);
  CHECK(service_brake_months(sv, 1000) == -1);
  CHECK(service_brake_months(sv, sv.brake_done_wall - 10) == -1);
  /* Scenarios. */
  Store none;
  demo_step(&none, 1000, 1000, kDemoNoData);
  none.snapshot(1000, &s);
  CHECK(s.live == 0);
  Store cds;
  demo_step(&cds, 1000, 1000, kDemoCarData);
  cds.snapshot(1000, &s);
  CHECK(s.r[kCoolant].quality == kQualSimulated && s.r[kBoost].quality == kQualNone);
  Dtc d[8];
  CHECK(demo_faults(kDemoWarning, d, 8) == 3 && demo_faults(kDemoNoData, d, 8) == 0);
}

static void test_journal() {
  char dir[] = "/tmp/hs-journal-XXXXXX";
  CHECK(mkdtemp(dir) != NULL);
  Journal j;
  j.open(dir, true);
  CHECK(j.enabled());
  CHECK(j.load_developer_mode() == kDevUnchosen);
  CHECK(!j.save_developer_mode(kDevUnchosen));
  CHECK(j.save_developer_mode(kDevOn));
  { Journal restart; restart.open(dir, false); CHECK(restart.load_developer_mode() == kDevOn); }
  CHECK(j.save_developer_mode(kDevOff));
  { Journal restart; restart.open(dir, false); CHECK(restart.load_developer_mode() == kDevOff); }
  Store st;
  Snapshot s;
  for (uint64_t t = 1; t < 30000; t += 1000) {
    demo_step(&st, t, t, kDemoFull);
    st.snapshot(t, &s);
    j.log(s, 1766580000 + static_cast<int64_t>(t / 1000));
  }
  CHECK(j.session() == 1 && j.history_bytes() > 500);
  Service sv = {186000, 1766580000, 0}, back = {0, 0, 0};
  CHECK(j.save_service(sv) && j.load_service(&back) && back.oil_done_km == 186000 && back.brake_done_wall == 0);
  sv.brake_done_wall = 1760000000;
  CHECK(j.save_service(sv) && j.load_service(&back) && back.brake_done_wall == 1760000000 && back.oil_done_wall == 1766580000);
  Trip trip;
  memset(&trip, 0, sizeof(trip));
  trip.start_ms = 0;
  trip.last_ms = 600000;
  trip.distance_km = 12.5;
  trip.min_voltage = 13.9f;
  trip.fuel_l = 0.9;
  j.add_trip(trip);
  trip.distance_km = 3.0;
  j.add_trip(trip);
  TripRow rows[4];
  CHECK(j.recent_trips(rows, 4) == 2 && rows[0].distance_km == 3.0f && rows[1].duration_s == 600);
  HealthMemory m;
  health_init(&m);
  HealthReport h;
  HealthInput in = {&s, 0, NULL, NULL};
  health_evaluate(in, &m, &h);
  char text[256];
  Dtc d[4];
  const int nd = demo_faults(kDemoWarning, d, 4);
  CHECK(j.write_report(s, h, d, nd, true, trip, text, sizeof(text), 1766580000));
  CHECK(strlen(text) > 20 && strlen(text) < 213);  // fits the QR code
  char p[300];
  snprintf(p, sizeof(p), "%s/report.md", dir);
  CHECK(access(p, R_OK) == 0);
  j.close();
  Journal off;
  off.open("", true);  // a health check keeps nothing
  CHECK(!off.enabled() && !off.save_service(sv));
  char cmd[400];
  snprintf(cmd, sizeof(cmd), "rm -rf '%s'", dir);
  if (system(cmd) != 0) fprintf(stderr, "cleanup failed\n");
}


static int csv_lines(const char* path, char* first, size_t cap) {
  FILE* f = fopen(path, "rb");
  if (!f) return -1;
  int count = 0, c;
  if (!fgets(first, cap, f)) { fclose(f); return 0; }
  ++count;
  while ((c = fgetc(f)) != EOF) if (c == '\n') ++count;
  fclose(f);
  return count;
}

static void test_journal_retention() {
  char dir[] = "/tmp/hs-retention-XXXXXX";
  CHECK(mkdtemp(dir) != NULL);
  char paths[3][256], history[256];
  snprintf(history, sizeof(history), "%s/history", dir);
  CHECK(mkdir(history, 0700) == 0);
  snprintf(paths[0], sizeof(paths[0]), "%s/trips.csv", dir);
  snprintf(paths[1], sizeof(paths[1]), "%s/regen.csv", dir);
  snprintf(paths[2], sizeof(paths[2]), "%s/history/sessions.csv", dir);
  const char* headers[] = {
    "utc_start,duration_s,distance_km,estimated,fuel_l,max_coolant,max_oil,min_voltage,regen\n",
    "utc_start,duration_s,distance_km,max_temp,since_before_km,evidence,outcome\n",
    "session,utc_start,utc_end,rows,odo_start,odo_end,max_coolant,max_oil,max_egt,max_speed,max_dpf_in,min_voltage,min_soc,regen_hot\n"
  };
  const char* bad_tail[] = {
    "99999,60,1.0,0,-1.00,-999,-999,0.00,0",
    "99999,60,1.0,-999,-1,0,3",
    "99999,0,0,1,-1,-1,-999,-999,-999,-999,-999,999.00,999,0"
  };
  // Legacy files grow over the cap, with duplicate/unknown clocks, CRLF,
  // malformed enum/boolean/overflow/trailing fields and a final torn write.
  for (int k = 0; k < 3; ++k) {
    FILE* f = fopen(paths[k], "wb");
    CHECK(f != NULL);
    if (!f) return;
    fputs(headers[k], f);
    for (int i = 1; i <= 700; ++i) {
      if (k == 0) fprintf(f, "%d,60,%.1f,0,-1.00,-999,-999,0.00,0%s", i % 2, static_cast<double>(i), i % 2 ? "\n" : "\r\n");
      if (k == 1) fprintf(f, "%d,60,%.1f,-999,-1,0,3%s", i % 2, static_cast<double>(i), i % 2 ? "\n" : "\r\n");
      if (k == 2) fprintf(f, "%d,0,0,1,-1,-1,-999,-999,-999,-999,-999,999.00,999,0%s", i, i % 2 ? "\n" : "\r\n");
    }
    // A long bad line ends in a complete-looking record. Never parse suffixes.
    for (int i = 0; i < 8193; ++i) fputc('Z', f);
    fprintf(f, "%s\n", bad_tail[k]);
    fprintf(f, "%s,extra\n", bad_tail[k]);
    fprintf(f, "9999999999999999999999999,%s\n", bad_tail[k]);
    if (k == 0) fputs("99999,60,1.0,9,-1.00,-999,-999,0.00,0\n", f);
    if (k == 1) fputs("99999,60,1.0,-999,-1,256,3\n", f);
    if (k == 2) fputs("99999,0,0,0,-1,-1,-999,-999,-999,-999,-999,999.00,999,0\n", f);
    fputs(bad_tail[k], f);  // no terminating LF: not a completed record
    CHECK(fclose(f) == 0);
  }
  Journal j;
  j.open(dir, true);
  char header[320];
  for (int k = 0; k < 3; ++k) {
    CHECK(csv_lines(paths[k], header, sizeof(header)) == kSummaryRows + 1);
    CHECK(strcmp(header, headers[k]) == 0);
  }
  TripRow trips[16];
  RegenEvent regens[16];
  SessionSummary sessions[20];
  CHECK(j.recent_trips(trips, 16) == 16 && trips[0].distance_km == 700 && trips[15].distance_km == 685);
  CHECK(j.recent_regens(regens, 16) == 16 && regens[0].distance_km == 700 && regens[15].distance_km == 685);
  CHECK(j.recent_sessions(sessions, 20) == 20 && sessions[0].session == 700 && sessions[19].session == 681);
  // Add after migration. Keep the same physical cap, newest first in memory,
  // chronological in storage (verify the oldest surviving row too).
  Trip t = {};
  t.last_ms = 60000; t.distance_km = 701; t.min_voltage = 13;
  j.add_trip(t);
  RegenEvent e = {};
  e.distance_km = 701; e.max_temp = -999; e.since_before_km = -1;
  e.outcome = kRegenInterrupted;
  j.add_regen(e);
  char index[256];
  snprintf(index, sizeof(index), "%s/history/index", dir);
  FILE* f = fopen(index, "w");
  CHECK(f != NULL);
  if (!f) return;
  fputs("700\n", f);
  fclose(f);
  Store st;
  Snapshot s;
  demo_step(&st, 5000, 5000, kDemoFull);
  st.snapshot(5000, &s);
  j.log(s, 1766580000);
  CHECK(j.recent_sessions(sessions, 1) == 1 && sessions[0].session == 701);
  CHECK(j.recent_sessions(sessions, 20) == 20 && sessions[0].session == 701 && sessions[1].session == 700);
  j.close();
  CHECK(j.recent_sessions(sessions, 20) == 20 && sessions[0].session == 701);
  for (int k = 0; k < 3; ++k) {
    CHECK(csv_lines(paths[k], header, sizeof(header)) == kSummaryRows + 1);
    f = fopen(paths[k], "r");
    CHECK(f != NULL);
    if (!f) return;
    char oldest[320];
    CHECK(fgets(header, sizeof(header), f) && fgets(oldest, sizeof(oldest), f));
    // 700 - 256 + 2 = 446; all three summary logs retain records 446..701.
    if (k < 2) CHECK(strstr(oldest, ",446.0,") != NULL);
    else CHECK(strncmp(oldest, "446,", 4) == 0);
    fclose(f);
  }
  CHECK(j.recent_trips(trips, 16) == 16 && trips[0].distance_km == 701);
  CHECK(j.recent_regens(regens, 16) == 16 && regens[0].distance_km == 701);
  // Opening again is idempotent and a healthy bounded read finds current data.
  Journal reopened;
  reopened.open(dir, false);
  CHECK(reopened.recent_trips(trips, 16) == 16 && trips[0].distance_km == 701);
  CHECK(reopened.recent_regens(regens, 16) == 16 && regens[0].distance_km == 701);
  CHECK(reopened.recent_sessions(sessions, 20) == 20 && sessions[0].session == 701);
  reopened.close();
  // Refuse to overwrite an existing non-file temporary path. A failed
  // replacement leaves the original summary and its newest record intact.
  char blocked[300];
  snprintf(blocked, sizeof(blocked), "%s.new", paths[1]);
  CHECK(mkdir(blocked, 0700) == 0);
  e.distance_km = 702;
  j.add_regen(e);
  CHECK(j.recent_regens(regens, 16) == 16 && regens[0].distance_km == 701);
  CHECK(csv_lines(paths[1], header, sizeof(header)) == kSummaryRows + 1);
  CHECK(rmdir(blocked) == 0);
  j.add_regen(e);
  CHECK(j.recent_regens(regens, 16) == 16 && regens[0].distance_km == 702);
  CHECK(csv_lines(paths[1], header, sizeof(header)) == kSummaryRows + 1);
  // A pathological damaged legacy file beyond the 1 MiB scan budget is not
  // replaced: we cannot know what earlier valid rows it may contain.
  f = fopen(paths[0], "wb");
  CHECK(f != NULL);
  if (!f) return;
  fputs(headers[0], f);
  fputs("0,60,1.0,0,-1.00,-999,-999,0.00,0\n", f);
  for (int i = 0; i < 257; ++i) {
    char bad[4096]; memset(bad, 'Z', sizeof(bad));
    fwrite(bad, 1, sizeof(bad), f);
  }
  fputs("\n0,60,888.0,0,-1.00,-999,-999,0.00,0\n", f);
  const long legacy_size = ftell(f);
  CHECK(fclose(f) == 0);
  Journal damaged;
  damaged.open(dir, false);
  CHECK(damaged.recent_trips(trips, 16) == 1 && trips[0].distance_km == 888);
  damaged.add_trip(t);
  struct stat stbuf;
  CHECK(stat(paths[0], &stbuf) == 0 && stbuf.st_size == legacy_size);
  CHECK(damaged.recent_trips(trips, 16) == 1 && trips[0].distance_km == 888);
  damaged.close();
  char cmd[320];
  snprintf(cmd, sizeof(cmd), "rm -rf '%s'", dir);
  CHECK(system(cmd) == 0);
}

static void test_example_files() {
  /* The examples shipped in examples/definitions parse as documented. */
  const char* files[2] = {"examples/definitions/upstream-documented.csv", "examples/definitions/template.csv"};
  for (int f = 0; f < 2; ++f) {
    FILE* in = fopen(files[f], "rb");
    if (!in) {
      fprintf(stderr, "skipped %s (run from the repository root)\n", files[f]);
      continue;
    }
    char text[4096];
    const size_t n = fread(text, 1, sizeof(text), in);
    fclose(in);
    DefinitionSet set;
    defs_clear(&set);
    const int added = defs_parse(&set, files[f], text, n);
    if (f == 0) CHECK(added == 5 && set.error_count == 0);
    else CHECK(added == 0 && set.error_count == 2);  // XXXX placeholders are refused
  }
  /* 0.2.0's SCR/battery template: refused as shipped; once an owner fills in
   * identifiers every line maps onto a catalog value (no custom slot used). */
  FILE* in = fopen("examples/definitions/scr-ibs-template.csv", "rb");
  if (!in) {
    fprintf(stderr, "skipped scr-ibs-template.csv (run from the repository root)\n");
    return;
  }
  static char text[4096];
  const size_t n = fread(text, 1, sizeof(text) - 1, in);
  fclose(in);
  text[n] = 0;
  DefinitionSet set;
  defs_clear(&set);
  CHECK(defs_parse(&set, "scr-ibs-template.csv", text, n) == 0 && set.error_count >= 1);
  for (char* p = strstr(text, "XXXX"); p; p = strstr(p, "XXXX")) memcpy(p, "4A01", 4);  // synthetic identifiers
  defs_clear(&set);
  CHECK(defs_parse(&set, "filled.csv", text, n) == 13 && set.error_count == 0 && set.custom_used == 0);
  bool scr = false, ibs = false;
  for (int i = 0; i < set.count; ++i) {
    scr = scr || set.defs[i].signal == kAdblueTemp;
    ibs = ibs || set.defs[i].signal == kBatteryCurrent;
    CHECK(set.defs[i].ecu == 0x12);
  }
  CHECK(scr && ibs);
}


/* 0.2.0: profiles, capabilities and coverage (ADR 0008, 0009). */
static void test_profiles_and_coverage() {
  CHECK(profile_by_id("f11-n57-scr") == kProfileF11N57Scr);
  CHECK(profile_by_id("auto") == kProfileGeneric);
  CHECK(profile_by_id(NULL) == kProfileGeneric);
  const Profile& f11 = profile_get(kProfileF11N57Scr);
  CHECK(f11.system_presence[kSysScr] == kPresFitted && f11.system_evidence[kSysScr] == kEvWorkshopTool);
  /* The model line does not decide SCR: unknown until the car says. */
  CHECK(profile_get(kProfileF1xN57).system_presence[kSysScr] == kPresUnknown);
  bool scr_unit = false;
  for (int u = 0; u < f11.unit_count; ++u) {
    if (!strcmp(f11.units[u].name, "SCR")) {
      scr_unit = true;
      CHECK(f11.units[u].address == 0);  // not public: never guessed
    }
  }
  CHECK(scr_unit);
  /* No profile says "absent" by default, and discovery never does. */
  for (int p = 0; p < kProfileCount; ++p)
    for (int k = 0; k < kSysCount; ++k) CHECK(profile_get(p).system_presence[k] != kPresAbsent);

  /* The F11 with SCR, values as the classic NBT may give them (standard
   * values only, no definition files). */
  Store st;
  st.set(kSpeed, 0, kSrcCarData, 1000);
  st.set(kRpm, 800, kSrcUdsStandard, 1000);
  st.set(kLoad, 20, kSrcUdsStandard, 1000);
  st.set(kCoolant, 88, kSrcUdsStandard, 1000);
  st.set(kModuleVoltage, 14.1f, kSrcUdsStandard, 1000);
  st.unsupported(kAdblueLevel, kSrcUdsStandard);  // PIDs 85/9B not in the bitmap
  Snapshot s;
  st.snapshot(1000, &s);
  Discovery d;
  discovery_init(&d);
  Capabilities caps;
  capabilities_make(kProfileF11N57Scr, d, s, &caps);
  CHECK(caps.presence[kSysCooling] == kPresFitted && caps.evidence[kSysCooling] == kEvDiscovered);
  HealthMemory m;
  health_init(&m);
  HealthReport h;
  HealthInput in = {&s, -1, &caps, NULL};
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysCooling].status == kStOk);
  CHECK(h.sys[kSysScr].status == kStNotMonitored && h.sys[kSysScr].reason == kRsnNotMonitored);
  /* Voltage alone is not a checked electrical system (no IBS values). */
  CHECK(h.sys[kSysElectrical].status == kStPartial && h.sys[kSysElectrical].coverage == kCovPartial);
  CHECK(h.sys[kSysElectrical].key_live == 1 && h.sys[kSysElectrical].key_total == 4);
  CHECK(h.findings == 0 && h.checked < h.considered && h.unchecked > 0);
  CHECK(h.checked + h.partial + h.unchecked == h.considered);
  /* The generic profile: SCR presence unknown and unreadable: not reported,
   * left out of the count. */
  capabilities_make(kProfileGeneric, d, s, &caps);
  health_init(&m);
  health_evaluate(in, &m, &h);
  CHECK(h.sys[kSysScr].status == kStNotReported);
  /* A definition file for the AdBlue values: no data yet, then checked. */
  uint8_t defined[kSignalCount];
  memset(defined, 0, sizeof(defined));
  defined[kAdblueTemp] = defined[kAdbluePressure] = defined[kNoxDown] = 1;
  capabilities_make(kProfileF11N57Scr, d, s, &caps);
  HealthInput in2 = {&s, -1, &caps, defined};
  health_init(&m);
  health_evaluate(in2, &m, &h);
  CHECK(h.sys[kSysScr].status == kStNoData);
  st.set(kAdblueTemp, 20, kSrcDefinition, 1000);
  st.set(kAdbluePressure, 500, kSrcDefinition, 1000);
  st.set(kNoxDown, 15, kSrcDefinition, 1000);
  st.snapshot(1000, &s);
  health_evaluate(in2, &m, &h);
  CHECK(h.sys[kSysScr].status == kStOk && h.sys[kSysScr].coverage == kCovGood);
  /* A finding with partial coverage is a finding, and still partly checked. */
  st.set(kModuleVoltage, 12.0f, kSrcUdsStandard, 1000);
  st.snapshot(1000, &s);
  health_evaluate(in2, &m, &h);
  CHECK(h.sys[kSysElectrical].status == kStAttention && h.findings >= 1);
  /* Stale is its own state, never OK. */
  st.snapshot(90000, &s);
  health_evaluate(in2, &m, &h);
  CHECK(h.sys[kSysCooling].status == kStStale);
  CHECK(status_level(kStPartial) == kLvlUnknown && status_level(kStOk) == kLvlOk);
  /* A unit that answered is discovered. */
  d.units_answered = 1u << 1;
  capabilities_make(kProfileF1xN57, d, s, &caps);
  CHECK(caps.unit_presence[1] == kPresFitted && caps.unit_evidence[1] == kEvDiscovered);
}

static void feed(RegenTracker* t, Store* st, uint64_t* now, int seconds, float rpm, float dpf_in, float since,
                 int* ended_count, RegenEvent* last) {
  for (int i = 0; i < seconds; ++i) {
    *now += 1000;
    st->set(kRpm, rpm, kSrcUdsStandard, *now);
    st->set(kSpeed, rpm > 300 ? 100.0f : 0.0f, kSrcUdsStandard, *now);
    st->set(kDpfInTemp, dpf_in, kSrcUdsStandard, *now);
    if (since >= 0) st->set(kDpfSinceRegen, since, kSrcUdsBuiltIn, *now);
    Snapshot s;
    st->snapshot(*now, &s);
    RegenEvent e;
    if (t->update(s, 1700000000 + static_cast<int64_t>(*now / 1000), &e)) {
      ++*ended_count;
      *last = e;
    }
  }
}

static void test_regen() {
  {
    Store st;
    RegenTracker t;
    uint64_t now = 0;
    int ended = 0;
    RegenEvent e;
    feed(&t, &st, &now, 20, 1500, 300, 520, &ended, &e);
    CHECK(!t.active());
    feed(&t, &st, &now, 59, 1800, 610, 521, &ended, &e);
    CHECK(!t.active());  // not yet a minute hot
    feed(&t, &st, &now, 5, 1800, 610, 521, &ended, &e);
    CHECK(t.active() && t.estimated());
    feed(&t, &st, &now, 300, 1800, 620, 522, &ended, &e);
    feed(&t, &st, &now, 5, 1800, 600, 0.3f, &ended, &e);  // the counter goes back
    CHECK(t.active() && !t.estimated());
    feed(&t, &st, &now, 40, 1500, 300, 0.4f, &ended, &e);
    CHECK(!t.active() && ended == 1);
    CHECK(e.evidence == kRegenEvCounter && e.outcome == kRegenConfirmed);
    NEAR(e.since_before_km, 522, 0.6);
    CHECK(e.duration_s > 300 && e.max_temp >= 619);
    CHECK(e.distance_km > 8 && e.distance_km < 12);  // ~6 min at 100 km/h
  }
  {
    /* A counter reset seen alone: completed, duration unknown. */
    Store st;
    RegenTracker t;
    uint64_t now = 0;
    int ended = 0;
    RegenEvent e;
    feed(&t, &st, &now, 5, 1500, 300, 400, &ended, &e);
    feed(&t, &st, &now, 2, 1500, 300, 1, &ended, &e);
    CHECK(ended == 1 && e.evidence == kRegenEvCounter && e.duration_s == 0);
  }
  {
    /* Hot, then the engine stops: interrupted. Hot without a counter and
     * cooled down: unconfirmed, reported once the confirmation window ends. */
    Store st;
    RegenTracker t;
    uint64_t now = 0;
    int ended = 0;
    RegenEvent e;
    feed(&t, &st, &now, 70, 1800, 600, -1, &ended, &e);
    CHECK(t.active());
    feed(&t, &st, &now, 2, 0, 600, -1, &ended, &e);
    CHECK(ended == 1 && e.outcome == kRegenInterrupted);
    feed(&t, &st, &now, 70, 1800, 600, -1, &ended, &e);
    feed(&t, &st, &now, 40, 1800, 300, -1, &ended, &e);
    CHECK(!t.active() && ended == 1);
    feed(&t, &st, &now, 610, 1800, 300, -1, &ended, &e);
    CHECK(ended == 2 && e.outcome == kRegenUnconfirmed && e.evidence == kRegenEvTemperature);
  }
}

static void test_analysis() {
  Store st;
  st.set(kModuleVoltage, 14.2f, kSrcUdsStandard, 1000);
  st.set(kBatteryCurrent, 12, kSrcDefinition, 1000);
  Snapshot s;
  st.snapshot(1000, &s);
  ChargeView c = charge_view(s, true, true);
  CHECK(c.state == kChgCharging && c.measured);
  st.set(kBatteryCurrent, -5, kSrcDefinition, 1000);
  st.snapshot(1000, &s);
  CHECK(charge_view(s, true, true).state == kChgDischarging);
  Store st2;
  st2.set(kModuleVoltage, 12.6f, kSrcUdsStandard, 1000);
  st2.snapshot(1000, &s);
  c = charge_view(s, true, true);
  CHECK(c.state == kChgHolding && !c.measured);  // BMW's energy management, estimated
  CHECK(charge_view(s, true, false).state == kChgResting);
  CHECK(charge_view(s, false, false).state == kChgUnknown);
  float v[40], slope = 0;
  for (int i = 0; i < 40; ++i) v[i] = i % 7 == 3 ? NAN : static_cast<float>(i);
  CHECK(trend_slope(v, 40, 2500, &slope));
  NEAR(slope, 24.0, 0.01);
  CHECK(trend_direction(slope, 100) == 1 && trend_direction(-slope, 100) == -1 && trend_direction(0.5f, 100) == 0);
  CHECK(!trend_slope(v, 5, 2500, &slope));
}

static void test_history_reader() {
  const char text[] =
      "# Health Studio history\nutc,coolant,rpm,future_value,module_voltage,dpf_in\n"
      "1700000000,85,800,1,14.1,300\n1700000005,,820,,13.9,510\n\n1700000010,90,,2,,\n";
  HistoryReader r;
  CHECK(r.parse(text, sizeof(text) - 1));
  CHECK(r.mapped() == 4 && r.rows() == 3);
  float v[kSignalCount];
  int64_t w = 0;
  CHECK(r.next(&w, v) && w == 1700000000);
  NEAR(v[kCoolant], 85, 0.01);
  NEAR(v[kModuleVoltage], 14.1, 0.01);
  CHECK(v[kOilTemp] != v[kOilTemp]);  // not in the file: NaN
  SessionSummary m;
  session_summary_init(&m, 3);
  session_summary_add(&m, w, v);
  CHECK(r.next(&w, v) && v[kCoolant] != v[kCoolant]);
  session_summary_add(&m, w, v);
  CHECK(r.next(&w, v));
  session_summary_add(&m, w, v);
  CHECK(!r.next(&w, v));
  CHECK(m.rows == 3 && m.wall_start == 1700000000 && m.wall_end == 1700000010);
  NEAR(m.max_coolant, 90, 0.01);
  NEAR(m.min_voltage, 13.9, 0.01);
  CHECK(m.regen_hot);
  r.rewind();
  CHECK(r.next(&w, v));
  Store st;
  CHECK(replay_apply(v, &st, 5000) == 4);
  Snapshot s;
  st.snapshot(5000, &s);
  CHECK(s.r[kCoolant].quality == kQualReplayed && s.r[kCoolant].source == kSrcReplay && fresh(s.r[kCoolant]));
  HistoryReader bad;
  CHECK(!bad.parse("no header\n1,2\n", 14));
}

static void test_scr_pids_and_codes() {
  Store st;
  ObdContext ctx = {0, 0};
  const uint8_t def[4] = {0x01, 0x00, 0x00, 0x80};
  CHECK(obd_decode(0x9B, def, 4, &ctx, &st, kSrcObdMode01, 1000) == 1);
  const uint8_t nox[10] = {0, 0, 0, 0, 0, 0xFF, 0, 0, 0, 0};
  Snapshot s;
  st.snapshot(1000, &s);
  NEAR(s.r[kAdblueLevel].value, 50.2, 0.1);
  CHECK(obd_decode(0x85, nox, 10, &ctx, &st, kSrcObdMode01, 1000) == 1);
  st.snapshot(1000, &s);
  NEAR(s.r[kAdblueLevel].value, 100, 0.01);
  CHECK(obd_decode(0x9B, def, 3, &ctx, &st, kSrcObdMode01, 1000) == 0);  // too short
  int sigs[4];
  CHECK(obd_signals(0x85, sigs) == 1 && sigs[0] == kAdblueLevel);
  CHECK(dtc_obd_known(0x2463) == kObdDpfSoot && dtc_obd_known(0x20EE) == kObdScrEff);
  CHECK(dtc_obd_known(0x1234) == kObdUnknown);
  Dtc a = {kDtcObdStored, 0x12, 0x0401, 0};
  CHECK(dtc_system(a) == kSysAirBoost);
  Dtc b = {kDtcObdStored, 0x12, 0x0455, 0};
  CHECK(dtc_system(b) == kSysExhaust);  // P04xx: auxiliary emission controls
  Dtc c = {kDtcUnit, 0x18, 0x123456, kDtcConfirmed};
  CHECK(dtc_system(c) == kSysDrivetrain);
  CHECK(signal_def(kAdblueLevel).system == kSysScr);
  CHECK(signal_by_key("nox_down") == kNoxDown && signal_by_key("custom0") == kCustom0);
}

static void test_journal_sessions_and_regens() {
  char dir[] = "/tmp/hs-unit-XXXXXX";
  if (!mkdtemp(dir)) {
    CHECK(false);
    return;
  }
  {
    Journal j;
    j.open(dir, true);
    Store st;
    for (int i = 0; i < 4; ++i) {
      const uint64_t now = 10000 + static_cast<uint64_t>(i) * 6000;
      st.set(kCoolant, 80.0f + i, kSrcUdsStandard, now);
      st.set(kModuleVoltage, 14.0f - i * 0.1f, kSrcUdsStandard, now);
      st.set(kOdometer, 1000.0f + i, kSrcCarData, now);
      Snapshot s;
      st.snapshot(now, &s);
      j.log(s, 1700000000 + i * 6);
    }
    SessionSummary ss[4];
    CHECK(j.recent_sessions(ss, 4) == 1 && ss[0].rows == 4);  // the current one, in memory
    RegenEvent e;
    memset(&e, 0, sizeof(e));
    e.wall_start = 1700000100;
    e.duration_s = 540;
    e.distance_km = 9.5f;
    e.max_temp = 640;
    e.since_before_km = 480;
    e.evidence = kRegenEvCounter;
    e.outcome = kRegenConfirmed;
    j.add_regen(e);
    e.wall_start = 1700009000;
    j.add_regen(e);
    RegenEvent back[4];
    CHECK(j.recent_regens(back, 4) == 2 && back[0].wall_start == 1700009000 && back[1].duration_s == 540);
    j.close();
    CHECK(j.recent_sessions(ss, 4) == 1 && ss[0].rows == 4 && ss[0].session == 1);
    NEAR(ss[0].max_coolant, 83, 0.01);
    NEAR(ss[0].min_voltage, 13.7, 0.01);
    NEAR(ss[0].odo_end - ss[0].odo_start, 3, 0.01);
    /* A report with the context (the support bitmap had no AdBlue PIDs). */
    st.unsupported(kAdblueLevel, kSrcUdsStandard);
    Snapshot s;
    st.snapshot(30000, &s);
    HealthMemory m;
    health_init(&m);
    HealthReport h;
    Discovery d;
    discovery_init(&d);
    Capabilities caps;
    capabilities_make(kProfileF11N57Scr, d, s, &caps);
    HealthInput in = {&s, -1, &caps, NULL};
    health_evaluate(in, &m, &h);
    ReportContext ctx = {&caps, back, 2, ss, 1, NULL};
    Trip trip;
    memset(&trip, 0, sizeof(trip));
    char text[300];
    CHECK(j.write_report(s, h, NULL, 0, false, trip, text, sizeof(text), 1700010000, &ctx));
    CHECK(strstr(text, "checked") != NULL);
    char p[300];
    snprintf(p, sizeof(p), "%s/report.md", dir);
    FILE* f = fopen(p, "r");
    CHECK(f != NULL);
    if (f) {
      static char buf[16384];
      const size_t n = fread(buf, 1, sizeof(buf) - 1, f);
      buf[n] = 0;
      fclose(f);
      CHECK(strstr(buf, "f11-n57-scr") && strstr(buf, "workshop tool") && strstr(buf, "fitted, not monitored"));
      CHECK(strstr(buf, "Particulate filter regenerations") && strstr(buf, "DDE counter"));
      CHECK(strstr(buf, "No findings\\\" covers only") || strstr(buf, "covers only what was checked"));
    }
  }
  char cmd[64];
  snprintf(cmd, sizeof(cmd), "rm -rf %s", dir);
  CHECK(system(cmd) == 0);
}

int main() {
  test_catalog();
  test_store_quality();
  test_history();
  test_obd();
  test_cds();
  test_dtc();
  test_health();
  test_defs();
  test_units();
  test_trip_and_demo();
  test_journal();
  test_journal_retention();
  test_example_files();
  test_profiles_and_coverage();
  test_regen();
  test_analysis();
  test_history_reader();
  test_scr_pids_and_codes();
  test_journal_sessions_and_regens();
  printf("core: %d checks, %d failed\n", g_checks, g_failed);
  return g_failed ? 1 : 0;
}
