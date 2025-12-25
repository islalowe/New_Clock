#include "usermod_base44_clock.h"

static int lastMinute = -1;

void UsermodBase44Clock::setup() {
  // nothing needed
}

void UsermodBase44Clock::loop() {
  if (localTime == 0) return;

  time_t now = localTime;
  struct tm t;
  localtime_r(&now, &t);

  if (t.tm_min == lastMinute) return;
  lastMinute = t.tm_min;

  double seconds = t.tm_hour * 3600.0 +
                   t.tm_min  * 60.0 +
                   t.tm_sec;

  double alt = seconds / 1.01427;

  int h = alt / (44 * 44);
  alt -= h * 44 * 44;

  int m = alt / 44;
  int s = (int)alt % 44;

  char buf[16];
  snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);

  if (strip.getSegmentsNum() > 0) {
    Segment &seg = strip.getSegment(0);
    strncpy(seg.name, buf, sizeof(seg.name));
    seg.name[sizeof(seg.name) - 1] = '\0';
  }
}
