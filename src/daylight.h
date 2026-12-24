#include <time.h>

// Interpolate channel gains between local clock hours. Keep night scenes readable.
static void set_daylight(double hour) {
    static const double stops[][4] = {
        {0, .48, .62, .90},  {5, .48, .62, .90},   {7, 1.08, .94, 1.07}, {12, 1, 1.06, 1.04},
        {16, 1, 1.06, 1.04}, {18, 1.18, .89, .72}, {21, .48, .62, .90},  {24, .48, .62, .90}};
    int i = 0;
    while (hour > stops[i + 1][0])
        i++;
    double t = (hour - stops[i][0]) / (stops[i + 1][0] - stops[i][0]);
    unsigned char table[3][256];
    for (int c = 0; c < 3; c++) {
        double gain = (1 - t) * stops[i][c + 1] + t * stops[i + 1][c + 1];
        for (int j = 0; j < 256; j++)
            table[c][j] = fmin(255, j * gain + .5);
    }
    size_t bytes = frame_bytes();
    for (size_t j = 0; j < bytes; j += 3)
        for (int c = 0; c < 3; c++)
            screen[j + c] = table[c][screen[j + c]];
}

static void local_light(void) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local)
        set_daylight(local->tm_hour + local->tm_min / 60.0 + local->tm_sec / 3600.0);
}
