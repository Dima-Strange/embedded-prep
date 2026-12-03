// Вправа 6. Парсер GPS-рядка NMEA (GGA) з перевіркою контрольної суми.
// GPS-модулі віддають дані по UART текстовими рядками NMEA. Розібрати рядок
// і не впасти на битих даних — повсякденна задача прошивки GPS-трекера.
//
// $GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
//   поле 1: час UTC, 2-3: широта, 4-5: довгота, 6: фіксація, 7: кількість супутників
//   *47 — контрольна сума: XOR усіх символів між '$' і '*' у hex
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char   time[11];    // hhmmss або hhmmss.ss
    double lat;         // + північ, − південь
    double lon;         // + схід, − захід
    int    fix;         // 0 = немає фіксації
    int    satellites;
} gps_fix_t;

bool nmea_checksum_ok(const char *s) {
    if (s[0] != '$') return false;
    const char *star = strchr(s, '*');
    if (!star || strlen(star) < 3) return false;
    uint8_t sum = 0;
    for (const char *p = s + 1; p < star; p++) sum ^= (uint8_t)*p;
    unsigned int expected;
    if (sscanf(star + 1, "%2x", &expected) != 1) return false;
    return sum == expected;
}

// "4807.038" + 'N' -> 48 + 7.038/60 = 48.1173
double nmea_to_deg(const char *field, char hemi) {
    if (field[0] == '\0') return 0.0;
    double v = atof(field);
    int deg = (int)(v / 100);
    double min = v - deg * 100;
    double res = deg + min / 60.0;
    if (hemi == 'S' || hemi == 'W') res = -res;
    return res;
}

bool parse_gga(const char *line, gps_fix_t *out) {
    if (!nmea_checksum_ok(line)) return false;
    if (strncmp(line + 3, "GGA", 3) != 0) return false;   // $GPGGA, $GNGGA...

    char buf[100];
    strncpy(buf, line, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    char *star = strchr(buf, '*');
    if (star) *star = '\0';

    // Ділимо по комах вручну: strtok пропускає порожні поля і зсуне нумерацію
    char *fields[15] = {0};
    int n = 0;
    char *p = buf;
    while (n < 15) {
        fields[n++] = p;
        char *comma = strchr(p, ',');
        if (!comma) break;
        *comma = '\0';
        p = comma + 1;
    }
    if (n < 8) return false;

    strncpy(out->time, fields[1], sizeof(out->time) - 1);
    out->time[sizeof(out->time) - 1] = '\0';
    out->lat = nmea_to_deg(fields[2], fields[3][0]);
    out->lon = nmea_to_deg(fields[4], fields[5][0]);
    out->fix = atoi(fields[6]);
    out->satellites = atoi(fields[7]);
    return true;
}

void check(const char *name, const char *line, bool expect_ok) {
    gps_fix_t g = {0};
    bool ok = parse_gga(line, &g);
    printf("%-22s %s", name, ok == expect_ok ? "PASS" : "FAIL");
    if (ok) printf("  time=%s lat=%.4f lon=%.4f fix=%d sats=%d",
                   g.time, g.lat, g.lon, g.fix, g.satellites);
    printf("\n");
}

int main(void) {
    check("валідний рядок",
          "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47", true);
    check("зіпсована сума",
          "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*48", false);
    check("втрачено символ",
          "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,*47", false);
    check("немає зірочки",
          "$GPGGA,123519,4807.038,N", false);
    check("порожній рядок", "", false);
    return 0;
}
