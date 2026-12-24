#ifndef AQUARIUM_H
#define AQUARIUM_H

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// The live tank stretches the 30-second cycle, which slows every motion without dropping frames.
#ifdef LIVE
enum { CALM = 2 };
#else
enum { CALM = 1 };
#endif
enum { REF_W = 480, REF_H = 270, FRAMES = 900 * CALM, INK = 0x0c0b20 };
typedef uint32_t Color;

static const double tau = 6.283185307179586;

// Canvas and pixel state (pixels.h).
extern int W, H;
extern unsigned char *screen, *backdrop, *deep, *opening, *front_mask;
extern int *ray_buf;
extern unsigned seed;
extern double sprite_haze;

static inline unsigned char *px(unsigned char *buf, int x, int y) {
    return buf + ((size_t)y * W + x) * 3;
}
static inline unsigned char *mask_px(unsigned char *buf, int x, int y) {
    return buf + (size_t)y * W + x;
}
static inline size_t frame_bytes(void) {
    return (size_t)W * H * 3;
}
static inline size_t mask_bytes(void) {
    return (size_t)W * H;
}
static inline int water_h(void) {
    return H > 105 ? H - 45 : 60;
}
static inline double water_y(double y) {
    return y * water_h() / 225.0;
}
static inline int floor_y(int ref_y) {
    return H - (REF_H - ref_y);
}

int pick(unsigned limit);
void free_canvas(void);
int resize_canvas(int w, int h);
void ensure_canvas(void);
void submerged(unsigned char *rgb, double amount);
void dot(int x, int y, Color c);
void box(int x, int y, int w, int h, Color c);
void oval(int x, int y, int w, int h, Color c);
void glow(int x, int y, int r, Color tint);

// Frame-wide motion and clock state (aquarium.c).
extern double flow, drift_x;
extern int shot;
extern long tank_clock;
void frame(int n);

// Stagecraft (stage.h).
enum {
    NO_ICON, HEART, NOTE, ALERT, HUH, SLEEPY, STAR, SHARK_FIN, TREAT, LAUGH, IDEA, SAD,
    PRESENT, ICONS
};
extern const char *const icons[ICONS][12];
double ease(double t);
double ramp(double t, double from, double to);
double mixd(double a, double b, double t);
Color mix(Color a, Color b, double t);
unsigned hash(unsigned a, unsigned b);
double noise(unsigned a, unsigned b);
void tint(int x, int y, Color c, double amount);
void add_light(int x, int y, Color c, double amount);
void dim_tank(double amount);
void limb(double x0, double y0, double x1, double y1, int r, Color c);
void hbox(int x, int d, int off, int y, int w, int h, Color c);
void paint(const char *const *rows, int x, int y, int d, double scale);
void heart(int x, int y, double scale);
void thought(int x, int y, int icon, int age, int life);
int text_bit(const char *s, int i, int j);
int text_width(const char *s, int scale);
void text(const char *s, int x, int y, int scale, Color c);
void sparkle(int x, int y, int r, Color c);
void burst(int x, int y, double age, int count, double reach, const Color *c, int colors);
void bubbles_from(int x, int y, int t, int count);
void spotlight(int x, int top, int bottom, int half, Color c, double strength);
typedef struct {
    unsigned char rgb[180 * 180 * 3];
    int x, y, w, h;
} Veil;
extern Veil veil;
void veil_begin(int x, int y, int w, int h);
void veil_end(double hidden);
void gift(int x, int y, int w, Color paper, Color ribbon);
void gradient(const double *at, const Color *stops, int bands);

// Water, daylight, and scene layout (water.h, daylight.h, scene.h).
extern double overcast;
void kelp(int x, int y, int h, double p, int red);
void sunlight(double p);
void anemone(int x, int y, double p);
#ifdef LIVE
void set_daylight(double hour);
void local_light(void);
#endif

typedef struct {
    int flip, mood, flora, arches, gap, shift, kind[2];
    unsigned seed;
    double chest, eels, relic[2]; // Fractions of the width. Zero means absent.
} Scene;
extern Scene scene;
unsigned vary(unsigned k, unsigned n);
int site_x(double site);
int clearing(int x);
int tall(unsigned k, int h);
void roll_scene(const double *sites, int n, int chest);
void mark_piers(void);
void overlay_piers(void);
void finish_scene(void);

// World creatures, relics, plants, quiet life, and fish bodies.
typedef struct {
    int x, y, d;
} Shark;
void draw_shark_styled(Shark s, double p, int front);
void draw_shark(Shark s, double p);

typedef struct {
    double x, y, spin, close, babies;
} Couple;
enum { WALTZ = 880 };
void hermit(double p);
void seahorse_body(int x, int y, int d, int pink, double size, double c);
Couple couple_at(double clock, double t, unsigned salt);
void seahorse_pair(double clock, double t, unsigned salt);
void seahorse_home(void);

typedef struct {
    int state;
    int timer;
    int spot;
    int look_x, look_y, gaze_timer, blink_timer;
    double lift;
} Flounder;
extern Flounder flounder;
#ifdef LIVE
void init_flounder(void);
void tick_flounder(int panic);
#endif
void render_flounder(int n, int x, int y, Color dark, Color mid, Color lit);

void jelly(int x, int y, double p, int variant);
void relics(int y);
void grow(int spot, int x, int y, int h, double sway, int red);
void thicket(int left, int right, double p, int red);

typedef struct {
    int kind, dir, timer;
    double x, y;
} Giant;
extern Giant giant;
enum { WHALE, MANTA, SHOAL, GIANT_REACH = 190 };
void draw_giant(double p);
void eels(double p);
void plankton(double p);
#ifdef LIVE
void tick_quiet(int threat, int first);
#endif

typedef struct {
    int hat_x, hat_y, nose_x, nose_y;
} Fitting;
void fish_body(const char **sprite, int w, int h, const Color *c, int x, int y, int dir, int width,
               int height, double lean, double kick, double beat);
Fitting measure(const char **sprite, int w, int h, int width, int height);

// Swimmers, visitors, cast, feeding, and stories.
typedef struct {
    int type, laps;
    double x, y, rx, ry, phase, size;
} Route;
typedef struct {
    double x, y;
} Point;
typedef struct {
    int on, icon, age, life;
    double face, vx, vy, grow;
} Pose;
typedef struct {
    Route route;
    Point pos;
    double depth;
    int id;
    double rush_dir, pitch;
    Pose pose;
} Swimmer;
enum { TURTLE = 6, SIDE_LEFT, SIDE_RIGHT };

#ifdef LIVE
enum {
    SCHOOL = 18,
    SCHOOL2 = 12,
    MAX_SIDES = 10,
    INDIVIDUALS = 72,
    MAX_CREATURES = 3 + 1 + 1 + MAX_SIDES + SCHOOL + SCHOOL2 + INDIVIDUALS,
    COUNT = SCHOOL + SCHOOL2 + 1 + MAX_SIDES + INDIVIDUALS,
    OFFSETS = INDIVIDUALS + 2,
    LIVE_SIDE_BASE = SCHOOL + SCHOOL2 + 1,
    LIVE_IND_BASE = SCHOOL + SCHOOL2 + 1 + MAX_SIDES,
    SOLO_BASE = LIVE_IND_BASE
};
enum { CREATURES_AUTO = 0, CREATURES_DELTA = 1, CREATURES_EXACT = 2 };
enum { APEX_IDLE, APEX_APPROACH, APEX_SCATTER, APEX_SWIM, APEX_RECOVER };

typedef struct {
    int species, color, outside, departing, prior_departing, absent;
    double inner_ratio, prior_inner_ratio, size, target_speed;
} Visitor;
typedef struct {
    int color, count, outside, departing, prior_departing, absent;
    double inner_ratio, prior_inner_ratio, y_ref;
} Shoal;
typedef struct {
    int color, kind, state, timer;
    double climb, lift, x_shift;
    double shove;
} SideState;
typedef struct {
    int hermit, pair, crab, turtle, sides, school1, school2, solo, total;
} Population;

extern const char *butterfly[];
extern const char *wrasse[];
extern const char *idol[];
extern const char *anthias[];
extern const char *trigger[];
extern Visitor visitors[INDIVIDUALS];
extern Shoal shoals[2];
extern SideState sides[MAX_SIDES];
extern int creature_mode, creature_arg;
extern unsigned char active_slot[COUNT];
extern int event_frame;
extern long lap_start;
extern int apex_state, apex_timer, apex_dir, pursuers;
// Keyboard requests, answered by the next live_paths().
extern int shark_called, feast_called, school_called, pinches;
extern double apex_x, apex_y;
extern Shark apex_shark;
Population plan_population(int w, int h, int mode, int arg);
Population current_population(void);
void start_apex_shark(Population pop);
double shark_reach(void);
void live_paths(int n);
#else
enum {
    SCHOOL = 9,
    INDIVIDUALS = 5,
    COUNT = SCHOOL + 3 + INDIVIDUALS,
    OFFSETS = INDIVIDUALS + 1,
    SOLO_BASE = SCHOOL + 3
};
void plan_paths(void);
void smooth_paths(void);
#endif

extern Swimmer paths[FRAMES][COUNT];
extern double crab_offset;
int event_time(int n);
void draw_swimmer_item(Swimmer item, double p);
void turtle(int x, int y, int d, double p);
void paint_through(Swimmer *list, int count, int *next, double depth, double p);
void reef(int n, double p);

// Cast and games (cast.h).
enum { MAX_CREW = 6, MAX_FLOCK = 12 };
enum { TAG, CHAT, CONGA, DANCE, NAP, SNOOP, FLOCK, GAMES };
typedef struct {
    int on, claimed, look, icon, icon_age, icon_life;
    double x, y, vx, vy, gx, gy, speed, face, weight, grow, home_speed;
} Puppet;
typedef struct {
    int kind, t, length, n, wait;
    unsigned salt;
    int who[COUNT];
    double x, y;
} Game;
extern Puppet puppets[COUNT];
extern Game games[2];
extern int now;
int dice(unsigned limit);
int on_stage(int i);
void summon(int i, double x, double y, double speed);
void look_at(int i, double x);
void think(int i, int icon, int life);
double range(int i, double x, double y);
int casting_call(int *who, int want, int anyone);
void tick_games(int quiet, int busy_stage);
void end_games(void);
void dismiss_cast(void);
void move_puppets(int n);

// Feeding (feeding.h).
enum { LAST_BITE = 120, RETURN_TIME = 105, DIGEST_TIME = 240 };
typedef struct {
    Point from;
    double x, sink, phase;
    int start, drop, bite, dir;
} Flake;
extern Flake flakes[COUNT];
#ifdef LIVE
extern int meal_age, digestion;
int feasting(void);
int dining(int i);
#else
extern int meal_start;
double cruise_offset(int n);
#endif
Point flake_position(Flake f, int age);
int eats_flakes(const Swimmer *fish);

// Actors (actors.h).
typedef Point (*Trail)(double t);
void guest(int k, int x, int y, double face, double scale, double clock);
void minnow(int x, int y, int d, Color c, int beat);
void octopus(int x, int y, double c, Color skin, double reach, int blink, int look);
void crablet(int x, int y, double c, double lift, Color shell);
void diver(int x, int y, int d, double c, double wave);
void submarine(int x, int y, int d, double c);
void whale(int x, int y, int d, double s, double c);
void acrobat(Trail trail, double t, double pace, double size, double c);

// Stories (stories.h).
enum { CAST, BACK, FRONT, STORIES = 16 };
typedef struct {
    int id, t;
    unsigned salt;
} Cue;
typedef struct {
    Cue cue;
    int on, wait, crew_n, crew[MAX_CREW];
} Show;
typedef struct {
    const char *name;
    int length;
    void (*play)(int t, unsigned salt, int pass);
} Story;
extern Show show;
extern Cue playbill[FRAMES];
extern const Story stories[STORIES];
int find_story(const char *name);
void direct(int n, int hold);
void play_story(int n, int pass);
int waltz_time(int n);
void backstage(void);

// Theme hooks (themes/<name>/theme.h).
extern const int HOLIDAY;
extern const char *const EXPORT_STORY;
extern const Color palettes[6][6];
extern const char **sprites[6];
extern const int widths[6], heights[6];
int pier_x(int side);
void scenery(void);
void new_scene(void);
void setup(void);
void background(int n, double p);
void foreground(int n, double p);
void garden(double p);
Shark patrol(int n);
double crab_phase(int n, double p);
double crab_x(double p);
void crab_decor(int n, double p);
void claw_pose(int *x, int *y, double p);
void draw_hat(int x, int y, int d, int r, double p);
void dress(int kind, int x, int y, int d, int r, double p);
void red_nose(int x, int y, double p);
void snowfall(long clock, double p);
int landmark_x(void);
int feast_x(void);
int side_is_fish(int kind);
void side_swimmer(int x, int y, double p, int right, int variant, int kind);
void draw_flounder(int n);
#ifdef LIVE
void next_event(void);
void draw_shark_hat(Shark s, double p);
#endif

// Live mode helpers (live.h).
#ifdef LIVE
void canvas_size(int out_w, int out_h, int *cw, int *ch);
int parse_creatures(const char *s, int *mode, int *arg);
void tank_key(unsigned key);
int aquarium_live_main(int argc, char **argv);
#endif

#endif
