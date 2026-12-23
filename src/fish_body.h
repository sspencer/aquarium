// Column-by-column fish body, shared by residents and guest stars.
static void fish_body(const char **sprite, int w, int h, const Color *c, int x, int y, int dir,
                      int width, int height, double lean, double kick, double beat) {
    // Sample the sprite by column to keep the silhouette solid as it turns.
    for (int i = 0; i < width; i++) {
        int u = (2 * i + 1) * w / (2 * width);
        double f = (double)i / width, tail = fmax(0, 1 - f * 1.65);
        int offset = lround((i - width * .5) * .32 * lean + tail * tail * kick * sin(beat - 5 * f));
        for (int j = 0; j < height; j++) {
            const char *row = sprite[j * h / height];
            if (u >= (int)strlen(row) || row[u] == ' ')
                continue;
            dot(x + dir * (i - width / 2), y + j - height / 2 + offset,
                c[row[u] == '#' ? 0 : row[u] - '0']);
        }
    }
}
// Where a costume attaches, measured from the sprite itself: headgear on the
// highest pixel behind the eye, a red nose on the tip of the snout.
typedef struct {
    int hat_x, hat_y, nose_x, nose_y;
} Fitting;
static Fitting measure(const char **sprite, int w, int h, int width, int height) {
    int eye = w * 2 / 3, crown = 0, tip = 0, tip_y = h / 2;
    for (int j = 0; j < h; j++) {
        int length = strlen(sprite[j]);
        for (int u = w / 2; u < length; u++)
            if (sprite[j][u] == '5')
                eye = u - 1;
        if (length > tip) {
            tip = length;
            tip_y = j;
        }
    }
    while (crown < h - 1 && (eye >= (int)strlen(sprite[crown]) || sprite[crown][eye] == ' '))
        crown++;
    return (Fitting){(eye * 2 + 1 - w) * width / (2 * w), crown * height / h + 1 - height / 2,
                     (tip * 2 - w) * width / (2 * w), tip_y * height / h + 1 - height / 2};
}
