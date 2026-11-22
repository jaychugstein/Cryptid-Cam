// CRYPTID CAM - a cryptid photo safari for the Arduboy (by jaychugstein, Nov 2026)
// You're in a wilderness at night that wraps all the way round: woods, a lake, a crashed flying saucer still smoking, and
// the sky above. Bigfoot creeps between the pine trees, Nessie surfaces in the lake, an alien hides round its wrecked ship,
// Mothman flits between the clouds, and they all hide when you stare at them too long. Move the viewfinder with the arrows (push it against the edge of the screen to look round), press B to take a
// photo. You have 5 photos. Then each one is shown back to you and scored by how much of the cryptid it caught: 10 points
// for every 1% of it (behind a tree is nothing, all of it is 1000). A photo of nothing is worth nothing.
#include <Arduboy2.h>
#include <ArduboyTones.h>
#include "art.h"

Arduboy2Base ab;
ArduboyTones snd(ab.audio.enabled);
// sounds of the woods, heard only when it's on the screen (and nothing else is playing)
const uint16_t SPLASH[] PROGMEM = { 900, 20, 600, 20, 400, 30, 250, 40, TONES_END };
const uint16_t ROAR[] PROGMEM = { 110, 60, 90, 80, 120, 60, 80, 120, TONES_END };
const uint16_t FLEE[] PROGMEM = { 300, 25, 500, 25, 800, 30, TONES_END };
const uint16_t ZING[] PROGMEM = { 2400, 30, 1800, 30, 1200, 40, TONES_END };
const uint16_t CHIRP[] PROGMEM = { 2600, 25, 0, 30, 3000, 25, TONES_END };
const uint16_t TUNE[] PROGMEM = { 330, 150, 0, 30, 392, 150, 0, 30, 494, 150, 0, 30, 466, 300, 0, 60, 440, 120, 392, 120, 330, 400, TONES_END };   // the title's spooky little tune
const uint16_t SHUTTER[] PROGMEM = { 3200, 5, 0, 25, 1700, 9, 0, 70,          // the shutter: click, clack,
  210, 22, 180, 22, 210, 22, 180, 22, 230, 30, TONES_END };            //   then the film winding on

// ---------------------------------------------------------------------------------------------------- the world
const int16_t W = 768;                                    // the world is 6 screens wide and wraps round
const uint8_t FLOOR = 60, SURF = 51;                      // the forest floor (Bigfoot's feet) and the lake's surface
const int16_t LAKE0 = 346, LAKE1 = 600;                   // the lake, from here to here
const int16_t TREE_X[] = { 18, 84, 150, 216, 282, 348 };  // pine trees in the woods (the last one stands at the pond's end)
const uint8_t NTREE = 6, TREE_TOP = 20;
// A pine tree is three tiers of branches, each wider than the one above, and a bush round its foot (its picture, TREE, is
// made by art/make_art.py). Whatever is behind the solid part of a picture is hidden: the same picture is drawn and hides.
const int16_t CLOUD_X[] = { 40, 150, 252, 330, 460, 560, 690 };   // clouds in the sky
const uint8_t CLOUD_Y[] = { 12, 9, 14, 10, 11, 13, 9 }, NCLOUD = 7;
const int16_t SHIP_X = 592, ROCK_X = 700;                 // the crashed saucer (its middle: it came down at the pond's end) and a boulder
const uint8_t SHIP_Y = FLOOR - 20;                        //   (the saucer's picture is 56x26, its top here, its bottom buried)
const uint8_t MOON_BX = 150;                              // the moon, in the far-off layer
const uint8_t FW = 40, FH = 28;                           // the photo frame
const uint8_t FILM = 5;

bool pix(const uint8_t* bm, uint8_t w, uint8_t x, uint8_t y) { return pgm_read_byte(bm + (y >> 3) * w + x) >> (y & 7) & 1; }
int16_t wd(int16_t a) { while (a < -W / 2) a += W; while (a >= W / 2) a -= W; return a; }   // a distance round the world, -384..383
int16_t wrap(int16_t a) { while (a < 0) a += W; while (a >= W) a -= W; return a; }          // (no dividing: it's slow)
const uint8_t POND[] PROGMEM = { 0, 2, 3, 3, 4, 4, 4, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6 };   // (how deep the pond's oval is near its ends)
bool inLake(int16_t wx) { wx = wrap(wx); return wx >= LAKE0 && wx < LAKE1; }

bool behind(const uint8_t* mask, uint8_t w, uint8_t h, int16_t dx, int16_t dy) {   // is (dx, dy) on the solid part of a picture?
  return dx >= 0 && dx < w && dy >= 0 && dy < h && pix(mask, w, dx, dy);
}
bool inPine(int16_t wx, int16_t wy) {                     // the pine trees are solid: anything behind them is hidden
  for (uint8_t i = 0; i < NTREE; i++) if (behind(TREE_MASK, 33, 43, wd(wx - TREE_X[i]) + 16, wy - TREE_TOP + 1)) return true;
  return false;
}
bool inCloud(int16_t wx, int16_t wy) {                    // each cloud is three round puffs
  for (uint8_t i = 0; i < NCLOUD; i++) if (behind(CLOUD_MASK, 43, 24, wd(wx - CLOUD_X[i]) + 21, wy - CLOUD_Y[i] + 12)) return true;
  return false;
}
bool inShip(int16_t wx, int16_t wy) {                     // the wrecked saucer and the boulder are solid too
  return behind(SHIP_MASK, 58, 28, wd(wx - SHIP_X) + 29, wy - SHIP_Y + 1) || behind(ROCK_MASK, 35, 22, wd(wx - ROCK_X) + 17, wy - FLOOR + 17);
}
bool hidden(int16_t wx, int16_t wy) { return inPine(wx, wy) || inCloud(wx, wy) || (inLake(wx) && wy >= SURF) || inShip(wx, wy); }

// ---------------------------------------------------------------------------------------------------- the cryptids
enum { BIGFOOT, NESSIE, MOTHMAN, ALIEN, NCRYPT };
// (positions are in 16ths of a pixel, and speeds in 16ths of a pixel a frame: whole numbers, so no slow, big floating point)
struct Cryptid { int16_t x, y, tx, ty; uint8_t sp, st; uint16_t t; uint8_t nerve; bool left; };
Cryptid cr[NCRYPT];
uint8_t nesRise;                                          // how far Nessie is out of the water (0 under, 15 right up)
uint8_t splash; int16_t splX;                              // a splash, as she comes up or dives
bool flip;                                                // (set by box(): the picture is drawn mirrored, to face the other way)
uint16_t still;                                           // how long the camera's been held still: the cryptids get bolder
bool calm() { return still > 90; }                        //   after a second and a half
enum { GO, WAIT, RISE, UP, SINK, ACT };                  // what a cryptid is doing (ACT: Bigfoot roars, the alien waves, Mothman perches)
int16_t camX;                                             // the world x at the left of the screen
int8_t fx = 44, fy = 18;                                  // the photo frame on the screen
uint16_t tick;
struct Extra { int16_t x, y; int8_t dir; uint16_t t; };
Extra bird, star;                                          // (t counts down to the next one while it's away; dir 0 means away)

// where each cryptid's picture is in the world, its size and which picture it is right now
void box(uint8_t i, int16_t& x, int16_t& y, uint8_t& w, uint8_t& h, const uint8_t*& mask, const uint8_t*& img) {
  // (every picture has a pixel of black edge all round it, which counts as part of it)
  Cryptid& c = cr[i]; bool f; flip = false;
  if (i == BIGFOOT) {                                     // walking side on (stride, passing, other stride, passing), roaring, or standing
    x = (c.x >> 4) - 9; y = FLOOR - 22; w = 18; h = 24;
    if (c.st == GO) {
      static const uint8_t* const WI[] PROGMEM = { BIGFOOT1, BIGFOOT3, BIGFOOT4, BIGFOOT3 }; static const uint8_t* const WM[] PROGMEM = { BIGFOOT1_MASK, BIGFOOT3_MASK, BIGFOOT4_MASK, BIGFOOT3_MASK };
      uint8_t k = tick / 8 & 3; img = (const uint8_t*)pgm_read_ptr(WI + k); mask = (const uint8_t*)pgm_read_ptr(WM + k);
      if (k & 1) y--;                                       // (he rises a little as his legs pass)
      flip = c.left;
    }
    else if (c.st == ACT && (tick / 16 & 1)) { img = BIGFOOT2; mask = BIGFOOT2_MASK; }
    else { img = BIGFOOT0; mask = BIGFOOT0_MASK; }
  } else if (i == MOTHMAN) {                              // flapping, or perched with his wings wrapped round him
    x = (c.x >> 4) - 13; y = (c.y >> 4) - 1; w = 27; h = 18;
    if (c.st == ACT) { img = MOTH2; mask = MOTH2_MASK; } else { f = tick / 6 & 1; img = f ? MOTH1 : MOTH0; mask = f ? MOTH1_MASK : MOTH0_MASK; }
  } else if (i == ALIEN) {                                // walking, waving, or standing
    x = (c.x >> 4) - 8; y = FLOOR - 17; w = 16; h = 19;
    if (c.st == GO && (tick / 6 & 1)) { img = ALIEN1; mask = ALIEN1_MASK; }
    else if (c.st == ACT && (tick / 12 & 1)) { img = ALIEN2; mask = ALIEN2_MASK; }
    else { img = ALIEN0; mask = ALIEN0_MASK; }
  } else { x = (c.x >> 4) - 8; y = SURF - nesRise; w = 16; h = 18; img = NESSIE_P; mask = NESSIE_P_MASK; flip = !c.left; }
}

// is the photo frame over this cryptid?
bool watched(uint8_t i) {
  int16_t x, y; uint8_t w, h; const uint8_t *m, *im; box(i, x, y, w, h, m, im);
  int16_t dx = wd(x - (camX + fx));
  return dx > -(int16_t)w && dx < FW && y + h > fy && y < fy + FH;
}
// how much of it you can see right now: 0 to 100 percent, in the frame (or anywhere, if frame is false) and not hidden
uint8_t seen(uint8_t i, bool frame, uint8_t st = 1) {   // (st 2 looks at every other pixel: quicker)
  if (i == NESSIE && nesRise == 0) return 0;
  int16_t x, y; uint8_t w, h; const uint8_t *m, *im; box(i, x, y, w, h, m, im);
  uint16_t all = 0, vis = 0;
  for (uint8_t py = 0; py < h; py += st) for (uint8_t px = 0; px < w; px += st) {
    if (!pix(m, w, flip ? w - 1 - px : px, py)) continue;
    if (i == NESSIE && py >= 15) continue;               // (Nessie's lowest part is always under water: right up, she's 100)
    all++; int16_t wx = x + px, wy = y + py;
    if (hidden(wx, wy)) continue;
    if (frame) { int16_t dx = wd(wx - (camX + fx)); if (dx < 0 || dx >= FW || wy < fy || wy >= fy + FH) continue; }
    vis++;
  }
  uint16_t p = all ? vis * 100UL / all : 0; return p > 100 ? 100 : p;
}

int16_t nearestTree(int16_t x, int16_t not_) {
  int16_t best = TREE_X[0], bd = 999;
  for (uint8_t i = 0; i < NTREE; i++) { int16_t d = abs(wd(TREE_X[i] - (int16_t)x)); if (TREE_X[i] != not_ && d < bd) { bd = d; best = TREE_X[i]; } }
  return best;
}
uint8_t nearestCloud(int16_t x) {
  uint8_t best = 0; int16_t bd = 999;
  for (uint8_t i = 0; i < NCLOUD; i++) { int16_t d = abs(wd(CLOUD_X[i] - (int16_t)x)); if (d < bd) { bd = d; best = i; } }
  return best;
}
bool behindTree(int16_t x) { for (uint8_t i = 0; i < NTREE; i++) if (abs(wd((int16_t)x - TREE_X[i])) <= 1) return true; return false; }
int16_t sx(int16_t wx);
void sfx(int16_t wx, const uint16_t* t) { int16_t s = sx(wx); if (s > -8 && s < 136 && !snd.playing()) snd.tones(t); }
void goTo(Cryptid& c, int16_t tx, int16_t ty, uint8_t sp) { c.tx = wrap(tx) << 4; c.ty = ty << 4; c.sp = sp; c.st = GO; }
int16_t wd16(int16_t a) { if (a < -W * 8) a += W * 16; else if (a >= W * 8) a -= W * 16; return a; }   // wd(), in 16ths
// move x toward tx the short way round the world
bool step(int16_t& x, int16_t tx, uint8_t sp) {
  int16_t d = wd16(tx - x);
  if (abs(d) <= sp) { x = tx; return true; }
  x += d > 0 ? sp : -sp; if (x < 0) x += W * 16; else if (x >= W * 16) x -= W * 16; return false;
}

void updateBigfoot() {
  Cryptid& b = cr[BIGFOOT];
  bool c = calm();
  if (watched(BIGFOOT) && !behindTree(b.x >> 4)) { if (!c || tick & 1) b.nerve++; } else if (b.nerve) b.nerve--;   // (held still, you spook him half as fast)
  if (b.nerve > 46 && b.sp < 16) { goTo(b, nearestTree(b.x >> 4, behindTree(b.x >> 4) ? nearestTree(b.x >> 4, -1) : -1), 0, 25); b.nerve = 0; sfx(b.x >> 4, FLEE); }   // spooked: run for the nearest tree
  if (b.st == GO) { b.left = wd16(b.tx - b.x) < 0; if (step(b.x, b.tx, b.sp)) { b.st = !behindTree(b.x >> 4) && random(2) ? ACT : WAIT; if (b.st == ACT) sfx(b.x >> 4, ROAR); b.t = behindTree(b.x >> 4) ? random(61, 132) : random(70, 150); b.sp = 0; } }   // (out in the open he may roar)
  else if ((c && b.t > 1 && behindTree(b.x >> 4) && b.t--), --b.t == 0) {   // (held still, he comes out of hiding sooner,
    uint8_t r = random(c ? 3 : 4);                                         //  and doesn't go back to a tree)
    if (behindTree(b.x >> 4) && r < 2) goTo(b, (b.x >> 4) + (random(2) ? 11 : -11), 0, 5);       // peek out from behind the tree
    else if (r < 3) goTo(b, random(10, LAKE0 - 16), 0, random(3) ? 7 : 16);                // wander off into the open (or run)
    else goTo(b, TREE_X[random(NTREE)], 0, 7);                                         // stroll to a tree
  }
}
void updateMothman() {
  Cryptid& m = cr[MOTHMAN];
  static uint8_t vis; if (!(tick & 3)) vis = seen(MOTHMAN, false, 2);   // (how much of him shows: worked out every 4th frame, it's slow)
  bool c = calm();
  if (watched(MOTHMAN) && vis > 30) { if (!c || tick & 1) m.nerve++; } else if (m.nerve) m.nerve--;
  if (m.nerve > 39 && m.sp < 16) { uint8_t c = nearestCloud(m.x >> 4); goTo(m, CLOUD_X[c], CLOUD_Y[c] - 8, 26); m.nerve = 0; sfx(m.x >> 4, FLEE); }   // spooked: dart behind a cloud
  if (m.st == GO) {
    m.left = wd16(m.tx - m.x) < 0;
    bool ax = step(m.x, m.tx, m.sp); int16_t dy = m.ty - m.y, v = m.sp * 5 >> 3; m.y += dy > m.sp ? v : dy < -m.sp ? -v : dy;
    if (ax && abs(m.ty - m.y) < 16) { bool perch = m.ty == (TREE_TOP - 16) << 4 && behindTree(m.x >> 4); m.st = perch ? ACT : WAIT; m.t = perch ? random(120, 260) : random(66, 143); m.sp = 0; }
  } else {
    if (m.st == WAIT) m.y += (tick >> 4 & 1) ? 1 : -1;   // (hovering)
    if ((c && m.t > 1 && inCloud(m.x >> 4, (m.y >> 4) + 8) && m.t--), --m.t == 0) {
      uint8_t r = random(c ? 1 : 0, 8);                     // (held still, he won't go and hide in a cloud)
      if (r == 0) { uint8_t c = random(NCLOUD); goTo(m, CLOUD_X[c], CLOUD_Y[c] - 8, 11); }    // into a cloud
      else if (r < 3) goTo(m, TREE_X[random(NTREE)], TREE_TOP - 16, 13);                       // to perch on a treetop
      else if (r < 5) goTo(m, (m.x >> 4) + random(-90, 90), random(24, 29), 21);                      // a swoop down low over the woods
      else goTo(m, random(W), random(2, 20), 11);
    }
  }
}
void updateNessie() {
  Cryptid& n = cr[NESSIE];
  bool c = calm();
  if (n.st == UP && watched(NESSIE)) { if (!c || tick & 1) n.nerve++; } else if (n.nerve) n.nerve--;
  switch (n.st) {
    case WAIT: if (c && n.t > 1) n.t--; if (--n.t == 0) {   // (held still, she comes up sooner)
                n.st = RISE; splash = 24; splX = n.x >> 4; sfx(splX, SPLASH); } break;   // under the water (then up she comes, with a splash)
    case RISE: if (tick % 3 == 0 && ++nesRise >= 15) { n.st = UP; n.t = random(160, 320); } break;
    case UP:
      nesRise = 15 - (tick >> 5 & 1);                       // (bobbing)
      n.x += (n.left ? -1 : 1) * (n.t & 64 ? 6 : 2);
      // she swims till she's near the far end, then dives (her humps trail 40 pixels behind her: she never turns, so
      // they never jump round, and they stay in the water)
      if (--n.t == 0 || n.nerve > 46 || (n.left ? n.x < (LAKE0 + 30) * 16 : n.x > (LAKE1 - 30) * 16)) { n.st = SINK; n.nerve = 0; splash = 24; splX = n.x >> 4; sfx(splX, SPLASH); }   // stared at too long: she dives
      break;
    case SINK: if (tick % 2 == 0 && nesRise && --nesRise == 0) { n.st = WAIT; n.t = random(99, 220); n.x = (int16_t)random(LAKE0 + 70, LAKE1 - 70) << 4; n.left = random(2); } break;   // (up somewhere else, room to swim either way)
  }
}

void resetCryptids() {
  cr[BIGFOOT] = { 150 * 16, 0, 150 * 16, 0, 0, WAIT, 120, 0, false };   // (hidden behind a tree, off the screen: nothing starts in view)
  cr[MOTHMAN] = { 200 * 16, 8 * 16, 200 * 16, 8 * 16, 0, WAIT, 60, 0, false };
  cr[NESSIE] = { 470 * 16, 0, 0, 0, 0, WAIT, 150, 0, true }; nesRise = 0;
  cr[ALIEN] = { (SHIP_X + 3) * 16, 0, 0, 0, 0, WAIT, 90, 0, false };
  splash = 0; still = 0; bird.dir = 0; bird.t = 240; star.dir = 0; star.t = 700;
}
// the alien: hides behind its ship or the boulder, sneaks out to look around, scurries back if it's watched
const int16_t AL_SPOT[] = { SHIP_X + 3, ROCK_X };
bool alienHid(int16_t x) { for (uint8_t i = 0; i < 2; i++) if (abs(wd((int16_t)x - AL_SPOT[i])) <= 1) return true; return false; }
void updateAlien() {
  Cryptid& a = cr[ALIEN];
  bool c = calm();
  if (watched(ALIEN) && !alienHid(a.x >> 4)) { if (!c || tick & 1) a.nerve++; } else if (a.nerve) a.nerve--;
  if (a.nerve > 42 && a.sp < 16) {                       // spooked: scurry to the nearer hiding place
    int16_t s = abs(wd((a.x >> 4) - SHIP_X)) < abs(wd((a.x >> 4) - ROCK_X)) ? SHIP_X + 3 : ROCK_X; goTo(a, s, 0, 26); a.nerve = 0; sfx(a.x >> 4, FLEE); }
  if (a.st == GO) { a.left = wd16(a.tx - a.x) < 0; if (step(a.x, a.tx, a.sp)) { a.st = !alienHid(a.x >> 4) && random(2) ? ACT : WAIT; a.t = alienHid(a.x >> 4) ? random(61, 132) : random(70, 150); a.sp = 0; } }   // (out in the open it may wave)
  else if ((c && a.t > 1 && alienHid(a.x >> 4) && a.t--), --a.t == 0) {
    uint8_t r = random(c ? 3 : 4);                         // (held still, it comes out sooner and stays out)
    if (r < 3) goTo(a, random(LAKE1 + 2, ROCK_X + 14), 0, 8);   // wander about the crash site (not into the water)
    else goTo(a, AL_SPOT[random(2)], 0, 8);
  }
}

// bonus sights: a bird that flaps across the sky now and then, and once in a while a shooting star
void updateExtras() {
  if (bird.dir && !(bird.t & 127)) sfx(bird.x >> 4, CHIRP);
  if (bird.dir) { bird.x += bird.dir * 14; bird.y += (tick / 20 & 1) ? 1 : -1; if (--bird.t == 0) { bird.dir = 0; bird.t = random(300, 700); } }
  else if (--bird.t == 0) { bird.dir = random(2) ? 1 : -1; bird.x = (camX + (bird.dir > 0 ? -12 : 140)) << 4; bird.y = (int16_t)random(12, 30) << 4; bird.t = 360; }
  if (star.dir) { star.x += star.dir * 48; star.y += 16; if (--star.t == 0) { star.dir = 0; star.t = random(500, 1200); } }
  else if (--star.t == 0) { star.dir = random(2) ? 1 : -1; star.x = (camX + (int16_t)random(30, 98)) << 4; star.y = (int16_t)random(1, 8) << 4; star.t = 14; sfx(star.x >> 4, ZING); }
}
void updateWorld() { if (splash) splash--; updateBigfoot(); updateMothman(); updateNessie(); updateAlien(); updateExtras(); }

// ---------------------------------------------------------------------------------------------------- drawing
uint8_t hash(int16_t x) { uint16_t h = x * 40503u; return h >> 8 ^ h; }
int16_t sx(int16_t wx) { return wd(wx - camX); }          // where a world x is on screen (may be off it)

// Greys, made of dots: 0 is black, 1 a quarter lit, 2 half, 3 three quarters, 4 white. Far things are dim and dotty, near
// things solid and bright, and everything solid gets a black edge so it stands clear of what's behind it. (The scenery is
// drawn straight into the screen's memory a column of 8 pixels at a time, which is fast.)
uint8_t dots(uint8_t lv, uint8_t x) {                     // the dots of a grey down column x (bit 0 = an even row): 1 a quarter, 2 half
  if (lv == 2) return x & 1 ? 0xAA : 0x55;
  return x & 1 ? 0 : x & 2 ? 0xAA : 0x55;
}
uint8_t FROM[9] = { 0xFF, 0xFE, 0xFC, 0xF8, 0xF0, 0xE0, 0xC0, 0x80, 0 };   // the rows of a byte from row n down
void drawSprite(int16_t x, int16_t y, const uint8_t* img, const uint8_t* mask, bool fl = false) {   // a picture (x, y in the world), with its black edge
  int16_t s = sx(x) - 1; uint8_t w = pgm_read_byte(img); if (s < -(int16_t)w || s > 127) return;
  y--; if (!fl) { Sprites::drawExternalMask(s, y, img, mask, 0, 0); return; }
  uint8_t nb = (pgm_read_byte(img + 1) + 7) >> 3, mul = 1 << (y & 7); int8_t pg0 = y >> 3; img += 2;   // mirrored: column by column, a byte at a time
  for (uint8_t c = 0; c < w; c++) {
    int16_t X = s + w - 1 - c; if ((uint16_t)X > 127) continue;
    uint8_t* q = ab.sBuffer + X;
    for (uint8_t k = 0; k < nb; k++) {
      uint16_t m = pgm_read_byte(mask + k * w + c) * mul, i = pgm_read_byte(img + k * w + c) * mul; uint8_t pg = pg0 + k;
      if (pg < 8) q[pg * 128] = (q[pg * 128] & ~(uint8_t)m) | (uint8_t)i;
      if (++pg < 8) q[pg * 128] = (q[pg * 128] & ~(uint8_t)(m >> 8)) | (uint8_t)(i >> 8);
    }
  }
}
__attribute__((noinline)) void orSpan(uint8_t* col, int8_t y0, int8_t y1, uint8_t d) {   // set rows y0 to y1-1 of a column to dots d
  if (y0 >= y1) return;
  uint8_t p0 = y0 >> 3, p1 = (y1 - 1) >> 3, a = FROM[y0 & 7], z = ~FROM[((y1 - 1) & 7) + 1];
  for (uint8_t p = p0; p <= p1; p++) { uint8_t m = (p == p0 ? a : 0xFF) & (p == p1 ? z : 0xFF), *q = col + p * 128; *q = (*q & ~m) | (d & m); }
}
void drawCryptid(uint8_t i) { int16_t x, y; uint8_t w, h; const uint8_t *m, *im; box(i, x, y, w, h, m, im); drawSprite(x + 1, y + 1, im, m, flip); }
void drawFar() {
  // Far away, moving at half speed as you look round: the stars, the moon and a mountain range in dim dots with snow on the
  // peaks (this layer is half as wide, so it wraps round just as the world does). Nearer: hills on the horizon with little
  // pines, in half dots, then the bright ground in front. It's added to the empty screen a column at a time, top to bottom,
  // with no dividing, as it's done 128 times a frame.
  int16_t bx0 = camX >> 1, b = bx0 - 1;                  // (the far layer is half the world's width, so it wraps round with it)
  for (uint8_t x = 0; x < 128; x++) {
    if (++b == W / 2) b = 0;
    uint8_t hb = hash(b + 1000), seg = b >> 4, f = b & 15, s1 = seg + 1 == W / 32 ? 0 : seg + 1;   // (peaks and valleys take turns, every 16 pixels)
    uint8_t y0 = seg & 1 ? 26 + (hash(seg * 7 + 3) & 3) : 13 + (hash(seg * 7 + 3) & 7), y1 = s1 & 1 ? 26 + (hash(s1 * 7 + 3) & 3) : 13 + (hash(s1 * 7 + 3) & 7);
    int8_t ry = y0 + (((int8_t)(y1 - y0) * f) >> 4);
    int16_t wx = wrap(camX + x);
    int16_t k = wx >> 3, k1 = k + 1 == W / 8 ? 0 : k + 1;   // (rolling hills, joined up where the world wraps)
    int8_t hy = 34 + (((hash(k) & 3) * (8 - (wx & 7)) + (hash(k1) & 3) * (wx & 7)) >> 3), top = hy;
    if (hash((wx >> 3) + 77) & 3) { int8_t c = (wx & 7) - 3; top = hy - 7 + 2 * abs(c); if (top > hy) top = hy; }   // little pines
    uint8_t m1 = dots(1, b), m2 = dots(2, b), *col = ab.sBuffer + x;
    int8_t y = ry, end = top - 1;                         // the mountain, from its ridge down to just above the hills
    if (y < 19) { orSpan(col, y, 19, 0xFF); y = 19; }     // snow,
    if (y == 19) { orSpan(col, 19, 20, ~m1); y = 20; }    //   thinning out
    if (y == 20) { orSpan(col, 20, 21, m2); y = 21; }
    if (y1 > y0 && y < ry + 3) { orSpan(col, y, min(ry + 3, end), m2); y = ry + 3; }   // (slopes facing the moon catch a little light)
    orSpan(col, y, end, m1);
    uint8_t h = hash(wx); col[7 * 128] = 0x60 | (!inLake(wx) && (h & 7) < 2 ? (h & 1 ? 0x18 : 0x10) : 0);   // the ground, with tufts of grass
    if ((hb & 15) == 0) { int8_t sy = (hb >> 4) + 3; if (sy < ry - 2) { ab.drawPixel(x, sy, WHITE); if (hb & 64) { ab.drawPixel(x, sy - 1, WHITE); ab.drawPixel(x, sy + 1, WHITE); } } }   // stars, some brighter
  }
  int16_t mo = MOON_BX - bx0; while (mo < -W / 4) mo += W / 2; while (mo >= W / 4) mo -= W / 2;
  Sprites::drawExternalMask(mo - 6, 2, MOON, MOON_MASK, 0, 0);
}
void drawWorld() {
  drawFar();
  // Mothman, behind the clouds
  drawCryptid(MOTHMAN);
  if (star.dir) { int16_t x = sx(star.x >> 4); if (x > -12 && x < 140) for (uint8_t k = 0; k < 3; k++) ab.fillRect(x - star.dir * (k * 3 + (star.dir < 0 ? 0 : 2)), (star.y >> 4) - k, 3, 2 - (k == 2), WHITE); }   // a shooting star, its tail thinning
  if (bird.dir) drawSprite(bird.x >> 4, bird.y >> 4, tick / 8 & 1 ? BIRD1 : BIRD0, tick / 8 & 1 ? BIRD1_MASK : BIRD0_MASK);
  for (uint8_t i = 0; i < NCLOUD; i++) drawSprite(CLOUD_X[i] - 20, CLOUD_Y[i] - 11, CLOUD, CLOUD_MASK);   // clouds: lit on top, dots underneath
  // Bigfoot, behind the trees
  drawCryptid(BIGFOOT);
  for (uint8_t i = 0; i < NTREE; i++) drawSprite(TREE_X[i] - 15, TREE_TOP, TREE, TREE_MASK);   // pine trees (the shape inPine() hides with)
  // Nessie and her humps, then the water over everything under the surface
  if (nesRise) {
    Cryptid& n = cr[NESSIE];
    if (nesRise > 8) for (uint8_t k = 1; k <= 2; k++) drawSprite((n.x >> 4) + (n.left ? 4 + 13 * k : -14 - 13 * k), SURF - 3, HUMP, HUMP_MASK);
    drawCryptid(NESSIE);
  }
  for (uint8_t x = 0; x < 128; x++) {
    int16_t wx = wrap(camX + x); if (!inLake(wx)) continue;
    // a pond lying in the ground: its far shore on top, curving down at each end to meet the ground in front
    int16_t e = min(wx - LAKE0, LAKE1 - 1 - wx); uint8_t hh = e < 20 ? pgm_read_byte(POND + e) : 6, top = 60 - hh * 3 / 2, bot = 60;
    uint8_t s = top + (hh == 6 && ((wx + (tick >> 3)) & 15) >= 8);   // (the far shore, the water gently lapping at it)
    uint8_t* col = ab.sBuffer + x; orSpan(col, SURF, 64, 0); orSpan(col, s, s + 2, 0xFF); orSpan(col, bot + 1, 63, 0xFF);   // (water, and the bank in front, over anything sunk in it)
    for (uint8_t r = 0; r < 2; r++) {                     // a few ripples, drifting
      uint8_t y = SURF + 3 + r * 3; if (y > s + 2 && y + 2 < bot && ((wx + (tick >> 5) + r * 9 + hash(r + (wx >> 4))) & 31) < 5 + r * 3) ab.drawFastVLine(x, y, 2, WHITE);
    }
  }
  drawSprite(TREE_X[NTREE - 1] - 15, TREE_TOP, TREE, TREE_MASK);   // (the pine at the pond's end stands in front of the water)
  // (and so does the saucer at its other end:) the alien, then its crashed saucer with dirt heaped up round it, the boulder, then the smoke
  drawCryptid(ALIEN);
  drawSprite(SHIP_X - 28, SHIP_Y, SHIP, SHIP_MASK);   // the crashed saucer, its nose buried in the ground
  if (abs(wd((cr[ALIEN].x >> 4) - AL_SPOT[0])) <= 1 && cr[ALIEN].st != GO && (tick & 4)) {   // the alien's behind it, fixing it: sparks
    uint8_t h = hash(tick >> 2); ab.fillRect(sx(SHIP_X - 6 + (h & 7)), SHIP_Y + 2 + (h >> 5), 2, 2, WHITE); }
  drawSprite(SHIP_X + 24, FLOOR - 2, PUFF4, PUFF4_MASK);   // (dirt thrown up)
  drawSprite(ROCK_X - 16, FLOOR - 16, ROCK, ROCK_MASK);
  static const uint8_t* const PF[] PROGMEM = { PUFF1, PUFF2, PUFF3, PUFF4, PUFF5 }; static const uint8_t* const PM[] PROGMEM = { PUFF1_MASK, PUFF2_MASK, PUFF3_MASK, PUFF4_MASK, PUFF5_MASK };
  // smoke from the wreck: 8 puffs, a new one every 28 frames, each rising, drifting and swelling for 224 frames. Where each
  // one is depends only on the time, so it needs no memory, and a photo redraws it from its time alone.
  uint8_t a0 = 0, i0 = 0; for (uint8_t i = 0; i < 8; i++) { uint8_t a = (tick + i * 28) % 224; if (a >= a0) { a0 = a; i0 = i; } }
  for (uint8_t n = 0; n < 8; n++) {                         // (oldest first, so newer puffs sit in front; it thins as it rises)
    uint8_t i = (i0 - n) & 7; uint16_t t = tick + i * 28; uint8_t a = t % 224, r = a / 50;
    int16_t x = SHIP_X - 22 + hash(t / 224 * 8 + i) % 3 + a / 16, y = 46 - a / 8;   // (from a hole in the hull's raised left side)
    drawSprite(x - r - 1, y - r - 1, (const uint8_t*)pgm_read_ptr(PF + r), (const uint8_t*)pgm_read_ptr(PM + r));
  }
  for (uint8_t k = 0; k < 4 && splash; k++) {            // the splash: drops thrown up and falling back
    uint8_t a = 24 - splash; int16_t dx = (k * 2 - 3) * a / 4; int8_t dy = a * (24 - a) / (k & 1 ? 14 : 9);
    ab.fillRect(sx(splX + dx), SURF - dy, 2, 2, WHITE);
  }
  if (cr[NESSIE].st == WAIT && cr[NESSIE].t < 60 && (tick & 8)) {   // bubbles where she's about to come up
    int16_t b = sx(cr[NESSIE].x >> 4); uint8_t k = tick >> 3 & 1; ab.fillRect(b - 2 + k * 3, SURF - 1 - k, 2, 2, WHITE); ab.fillRect(b + 2 - k * 4, SURF - 2 * k, 2, 2, WHITE);
  }
}

// ---------------------------------------------------------------------------------------------------- photos
// A photo keeps where everything was when you took it (not its pixels, which would fill the memory), and is drawn again for
// the reveal at the end: the same world, the same moment.
uint8_t best[4];                                            // (each cryptid's best photo so far, in %)
struct Photo { int16_t cam, bx, mx, my, nx, ax; uint16_t t, nt; int8_t fx, fy; uint8_t rise, bst, nst, ast, mst; bool nleft, bleft; uint8_t who, pct, got; bool dbl, gotBird, gotStar; uint16_t pts; int16_t brx, stx; int8_t bry, sty, brd, std; };
Photo ph[FILM];
uint8_t shots;
const char N0[] PROGMEM = "BIGFOOT"; const char N1[] PROGMEM = "NESSIE"; const char N2[] PROGMEM = "MOTHMAN"; const char N3[] PROGMEM = "ALIEN";
const char* const NAMES[] PROGMEM = { N0, N1, N2, N3 };

bool inFrame(int16_t wx, int16_t wy) { int16_t dx = wd(wx - (camX + fx)); return dx >= 0 && dx < FW && wy >= fy && wy < fy + FH; }
void takePhoto() {                                         // (called after the world is drawn, before the viewfinder)
  Photo& p = ph[shots];
  p.cam = camX; p.fx = fx; p.fy = fy; p.t = tick; p.bx = cr[BIGFOOT].x; p.bst = cr[BIGFOOT].st; p.bleft = cr[BIGFOOT].left; p.mx = cr[MOTHMAN].x; p.my = cr[MOTHMAN].y;
  p.nx = cr[NESSIE].x; p.nleft = cr[NESSIE].left; p.rise = nesRise; p.nst = cr[NESSIE].st; p.nt = cr[NESSIE].t; p.ax = cr[ALIEN].x; p.ast = cr[ALIEN].st; p.mst = cr[MOTHMAN].st;
  p.brx = bird.x; p.bry = bird.y >> 4; p.brd = bird.dir; p.stx = star.x; p.sty = star.y >> 4; p.std = star.dir;
  p.who = 255; p.pct = 0; p.pts = 0; p.got = 0; uint8_t good = 0;
  for (uint8_t i = 0; i < NCRYPT; i++) {
    uint8_t s = seen(i, true); if (s == 0) continue;
    if (s > best[i]) best[i] = s;
    if (s >= 50) good++; if (s >= 30) p.got |= 1 << i;   // (which cryptids it's a photo of)
    if (p.who == 255 || s > p.pct) { p.who = i; p.pct = s; }
  }
  p.pts = p.pct * 10;                                       // (simple: 10 points for every 1% of the cryptid you caught, so 82% is 820)
  p.dbl = good >= 2; if (p.dbl) p.pts *= 2;
  { int16_t bx = bird.x >> 4, by = (bird.y >> 4) + 2; p.gotBird = !(p.got >> MOTHMAN & 1) && bird.dir && inFrame(bx + 1, by) && inFrame(bx + 5, by) && !inCloud(bx + 3, by); } if (p.gotBird) p.pts += 300;   // bonus sights
  p.gotStar = star.dir && inFrame(star.x >> 4, star.y >> 4); if (p.gotStar) p.pts += 500;
  shots++;
  snd.tones(SHUTTER);
}

// ---------------------------------------------------------------------------------------------------- screens
enum { TITLE, INTRO, PLAY, SHOW, TOTAL };
uint8_t scr = TITLE, showN, flash, doneT;
uint16_t total, psum, secs, speed; uint8_t page, shown;                       // (secs: how long you took over your 5 photos)
uint32_t startMs;
uint8_t worst() { uint8_t lo = 100; for (uint8_t i = 0; i < 4; i++) if (best[i] < lo) lo = best[i]; return lo; }
void stopClock() { if (!secs) { secs = (millis() - startMs) / 1000; if (secs > 599) secs = 599; if (!secs) secs = 1; } }
void add(uint16_t v) { uint16_t t = total + v; total = t < total ? 65535 : t; }   // (adds up points, never rolling over)
const uint16_t SPEED_PTS[] PROGMEM = { 1500, 1000, 600, 300, 100 };   // under 1 minute, 2, 3, 4, 5
bool allFour; uint8_t tier;                                // the bonuses at the end: a photo of every cryptid, and all of them good
const char TB1[] PROGMEM = "ALL 4 OVER 50%"; const char TB2[] PROGMEM = "ALL 4 OVER 75%"; const char TB3[] PROGMEM = "ALL 4 OVER 85%";
const char* const TIERS[] PROGMEM = { TB1, TB2, TB3 }; const uint16_t TIER_PTS[] PROGMEM = { 1000, 2500, 5000 };
// what kind of photographer you are, by your total
const char R0[] PROGMEM = "LENS CAP ON"; const char R1[] PROGMEM = "THUMB IN THE SHOT"; const char R2[] PROGMEM = "BLURRY BLOB GUY";
const char R3[] PROGMEM = "WEEKEND TOURIST"; const char R4[] PROGMEM = "TABLOID SNAPPER"; const char R5[] PROGMEM = "CRYPTID HUNTER";
const char R6[] PROGMEM = "NAT GEO MATERIAL"; const char R7[] PROGMEM = "LEGEND OF THE WOODS";
const char* const RANKS[] PROGMEM = { R0, R1, R2, R3, R4, R5, R6, R7 }; const uint16_t RANK_AT[] PROGMEM = { 300, 1000, 2000, 3500, 5500, 8000, 12000 };

// Text: just the letters the game uses, from the Arduboy's own font (the whole font won't fit).
const char GLYPHS[] PROGMEM = "0123456789ABCDEFGHIKLMNOPRSTUVWY!%+.";
const uint8_t FONT[] PROGMEM = { 0x3e, 0x51, 0x49, 0x45, 0x3e, 0x00, 0x42, 0x7f, 0x40, 0x00, 0x72, 0x49, 0x49, 0x49, 0x46, 0x21, 0x41, 0x49, 0x4d, 0x33, 0x18, 0x14, 0x12, 0x7f, 0x10, 0x27, 0x45, 0x45, 0x45, 0x39, 0x3c, 0x4a, 0x49, 0x49, 0x31, 0x41, 0x21, 0x11, 0x09, 0x07, 0x36, 0x49, 0x49, 0x49, 0x36, 0x46, 0x49, 0x49, 0x29, 0x1e, 0x7c, 0x12, 0x11, 0x12, 0x7c, 0x7f, 0x49, 0x49, 0x49, 0x36, 0x3e, 0x41, 0x41, 0x41, 0x22, 0x7f, 0x41, 0x41, 0x41, 0x3e, 0x7f, 0x49, 0x49, 0x49, 0x41, 0x7f, 0x09, 0x09, 0x09, 0x01, 0x3e, 0x41, 0x41, 0x51, 0x73, 0x7f, 0x08, 0x08, 0x08, 0x7f, 0x00, 0x41, 0x7f, 0x41, 0x00, 0x7f, 0x08, 0x14, 0x22, 0x41, 0x7f, 0x40, 0x40, 0x40, 0x40, 0x7f, 0x02, 0x1c, 0x02, 0x7f, 0x7f, 0x04, 0x08, 0x10, 0x7f, 0x3e, 0x41, 0x41, 0x41, 0x3e, 0x7f, 0x09, 0x09, 0x09, 0x06, 0x7f, 0x09, 0x19, 0x29, 0x46, 0x26, 0x49, 0x49, 0x49, 0x32, 0x03, 0x01, 0x7f, 0x01, 0x03, 0x3f, 0x40, 0x40, 0x40, 0x3f, 0x1f, 0x20, 0x40, 0x20, 0x1f, 0x3f, 0x40, 0x38, 0x40, 0x3f, 0x03, 0x04, 0x78, 0x04, 0x03, 0x00, 0x00, 0x5f, 0x00, 0x00, 0x23, 0x13, 0x08, 0x64, 0x62, 0x08, 0x08, 0x3e, 0x08, 0x08, 0x00, 0x00, 0x60, 0x60, 0x00 };
uint8_t ink = WHITE;
void letter(int16_t& x, int8_t y, char c, uint8_t sz) {
  for (uint8_t g = 0; g < sizeof(GLYPHS) - 1; g++) if (pgm_read_byte(GLYPHS + g) == c)
    for (uint8_t col = 0; col < 5; col++) { uint8_t b = pgm_read_byte(FONT + g * 5 + col); for (uint8_t r = 0; r < 7; r++) if (b >> r & 1) ab.fillRect(x + col * sz, y + r * sz, sz, sz, ink); }
  x += 6 * sz;
}
void txt(int16_t x, int8_t y, const char* s, uint8_t sz = 1) { char c; while ((c = pgm_read_byte(s++))) letter(x, y, c, sz); }   // (s in PROGMEM)
int16_t num(int16_t x, int8_t y, uint16_t n, uint8_t sz = 1) { char b[6]; uint8_t i = 0; do b[i++] = '0' + n % 10; while (n /= 10); while (i) letter(x, y, b[--i], sz); return x; }
void centred(int8_t y, const char* s) { txt(64 - strlen_P(s) * 3, y, s); }
void bar(int16_t x, int16_t y, uint8_t w, uint8_t h) { ab.fillRect(x - 1, y - 1, w + 2, h + 2, BLACK); }
void drawFrame() {                                        // the viewfinder: four thick corners and a little cross in the middle
  uint8_t r = fx + FW - 2, b = fy + FH - 2, cx = fx + FW / 2, cy = fy + FH / 2;
  for (uint8_t c = 0; c < 2; c++) {                       // (black edges first, then the white over them)
    void (*f)(int16_t, int16_t, uint8_t, uint8_t) = c ? [](int16_t x, int16_t y, uint8_t w, uint8_t h) { ab.fillRect(x, y, w, h, WHITE); } : bar;
    f(fx, fy, 7, 2); f(fx, fy, 2, 6); f(r - 5, fy, 7, 2); f(r, fy, 2, 6);
    f(fx, b, 7, 2); f(fx, b - 4, 2, 6); f(r - 5, b, 7, 2); f(r, b - 4, 2, 6);
    f(cx - 3, cy, 7, 1); f(cx, cy - 3, 1, 7);
  }
}
void drawFilm() {                                         // photos left, top right
  ab.fillRect(106, 0, 22, 9, BLACK); Sprites::drawExternalMask(107, 0, ICON, ICON_MASK, 0, 0);
  num(120, 1, FILM - shots);
}

void play() {
  // the viewfinder: arrows move it; pushed against the left or right edge, you look round instead
  if (shots < FILM) {
    static uint16_t acc; static uint8_t spd;               // (from 2.14 pixels a frame, speeding up to 3.4 while you hold it)
    if (ab.buttonsState() & (LEFT_BUTTON | RIGHT_BUTTON | UP_BUTTON | DOWN_BUTTON)) { if (spd < 15) spd++; still = 0; } else { spd = 0; if (still < 999) still++; }
    acc += 214 + spd * 17 / 2; uint8_t v = acc / 100; acc %= 100;
    for (uint8_t k = 0; k < v; k++) {
      if (ab.pressed(LEFT_BUTTON)) { if (fx > 0) fx--; else camX = wrap(camX - 1); }
      if (ab.pressed(RIGHT_BUTTON)) { if (fx < 128 - FW) fx++; else camX = wrap(camX + 1); }
      if (ab.pressed(UP_BUTTON) && fy > 0) fy--;
      if (ab.pressed(DOWN_BUTTON) && fy < 64 - FH) fy++;
    }
  }
  updateWorld();
  drawWorld();
  if (ab.justPressed(B_BUTTON) && shots < FILM && !flash) { takePhoto(); flash = 14; if (shots == FILM || worst() >= 30) stopClock(); }   // (the clock stops once you've got all 4, or run out of film)
  if (shots < FILM || flash) drawFrame();
  if (flash) {                                            // snap: a white flash, then the shutter shuts and opens again
    flash--;
    if (flash >= 11) ab.fillScreen(WHITE);
    else { uint8_t c = flash > 5 ? 11 - flash : flash, hh = c * (FH / 2) / 5; ab.fillRect(fx, fy, FW, hh, BLACK); ab.fillRect(fx, fy + FH - hh, FW, hh, BLACK); }
  }
  drawFilm();
  if (shots >= FILM && !flash && ++doneT > 50) { scr = SHOW; showN = 0; total = 0; snd.tone(700, 60, 1000, 90); }
}

const char TINY[] PROGMEM = "ABCDEFGHIKLMNOPRSTUVWY,.\'0123456789+-:%!";   // a tiny 3x5 font
const uint8_t TINYF[] PROGMEM = { 0x1e, 0x05, 0x1e, 0x1f, 0x15, 0x0a, 0x0e, 0x11, 0x11, 0x1f, 0x11, 0x0e, 0x1f, 0x15, 0x11, 0x1f, 0x05, 0x01, 0x0e, 0x11, 0x1d, 0x1f, 0x04, 0x1f, 0x11, 0x1f, 0x11, 0x1f, 0x04, 0x1b, 0x1f, 0x10, 0x10, 0x1f, 0x06, 0x1f, 0x1f, 0x01, 0x1e, 0x0e, 0x11, 0x0e, 0x1f, 0x05, 0x02, 0x1f, 0x05, 0x1a, 0x12, 0x15, 0x09, 0x01, 0x1f, 0x01, 0x1f, 0x10, 0x1f, 0x0f, 0x10, 0x0f, 0x1f, 0x0c, 0x1f, 0x03, 0x1c, 0x03, 0x10, 0x08, 0x00, 0x00, 0x10, 0x00, 0x00, 0x03, 0x00, 0x1f, 0x11, 0x1f, 0x12, 0x1f, 0x10, 0x1d, 0x15, 0x17, 0x11, 0x15, 0x1f, 0x07, 0x04, 0x1f, 0x17, 0x15, 0x09, 0x1f, 0x15, 0x1d, 0x01, 0x19, 0x07, 0x1f, 0x15, 0x1f, 0x17, 0x15, 0x1f, 0x04, 0x0e, 0x04, 0x04, 0x04, 0x04, 0x00, 0x0a, 0x00, 0x19, 0x04, 0x13, 0x00, 0x17, 0x00 };
void tinyChar(uint8_t x, uint8_t y, char c, uint8_t colour) {
  for (uint8_t g = 0; g < sizeof(TINY) - 1; g++) if (pgm_read_byte(TINY + g) == c)
    for (uint8_t col = 0; col < 3; col++) { uint8_t b = pgm_read_byte(TINYF + g * 3 + col); for (uint8_t r = 0; r < 5; r++) if (b >> r & 1) ab.drawPixel(x + col, y + r, colour); }
}
void tiny(uint8_t x, uint8_t y, const char* s, uint8_t n, uint8_t colour = WHITE) {   // the first n letters of s (^ switches to bold, bigger letters)
  uint8_t tx = x; bool big = false;
  for (uint8_t i = 0; i < n; i++) {
    char c = pgm_read_byte(s + i); if (!c) return;
    if (c == '^') { big = !big; continue; }
    if (c == '\n') { tx = x; y += big ? 10 : 7; continue; }
    if (big) { for (uint8_t k = 0; k < 2; k++) { int16_t t = tx; letter(t, y + k, c, 1); } tx += 6; continue; }   // (bold: drawn twice, a pixel apart)
    tinyChar(tx, y, c, colour); tx += 4;
  }
}
uint8_t digits(uint16_t n) { uint8_t d = 1; while (n >= 10) { n /= 10; d++; } return d; }
void tinyNum(uint8_t x, uint8_t y, uint16_t n) { for (uint8_t d = digits(n); d--; ) { tinyChar(x + d * 4, y, '0' + n % 10, WHITE); n /= 10; } }
void tinyPts(uint8_t y, uint16_t pts) {                    // points at the right edge: +1500, or a dash for none
  if (!pts) { tinyChar(124, y, '0', WHITE); return; }   // (nothing scores 0)
  uint8_t x = 127 - (digits(pts) + 1) * 4; tinyChar(x, y, '+', WHITE); tinyNum(x + 4, y, pts);
}
uint8_t tinyLen(const char* s) { return strlen_P(s) * 4 - 1; }
const char I0[] PROGMEM = "FILM"; const char I1[] PROGMEM = "WASTED"; const char I2[] PROGMEM = "YOU"; const char I3[] PROGMEM = "BLINKED";
const char I4[] PROGMEM = "PURE"; const char I5[] PROGMEM = "NOTHING"; const char I6[] PROGMEM = "TRY"; const char I7[] PROGMEM = "AIMING";
const char I8[] PROGMEM = "NICE"; const char I9[] PROGMEM = "DIRT."; const char I10[] PROGMEM = "BIGFOOT"; const char I11[] PROGMEM = "LAUGHS.";
const char* const INSULTS[] PROGMEM = { I0, I1, I2, I3, I4, I5, I6, I7, I8, I9, I10, I11 };   // (for a photo of nothing alive at all)
void showPhoto() {                                        // one photo, twice the size, with how it scored
  Photo& p = ph[showN];
  // put the world back as it was, draw it, keep just the photo's part of the screen, and draw that twice the size
  static uint8_t bits[FW * FH / 8], made = 255;            // (done once for each photo: it's slow)
  if (made != showN) {
    made = showN;
    uint16_t now = tick; tick = p.t; camX = p.cam;
    cr[BIGFOOT].x = p.bx; cr[BIGFOOT].st = p.bst; cr[BIGFOOT].left = p.bleft; cr[MOTHMAN].x = p.mx; cr[MOTHMAN].y = p.my;
    cr[NESSIE].x = p.nx; cr[NESSIE].left = p.nleft; nesRise = p.rise; cr[NESSIE].st = p.nst; cr[NESSIE].t = p.nt; cr[ALIEN].x = p.ax; cr[ALIEN].st = p.ast; cr[MOTHMAN].st = p.mst;
    bird.x = p.brx; bird.y = p.bry << 4; bird.dir = p.brd; star.x = p.stx; star.y = p.sty << 4; star.dir = p.std;
    drawWorld(); tick = now;
    memset(bits, 0, sizeof bits);
    for (uint8_t x = 0; x < FW; x++) for (uint8_t y = 0; y < FH; y++) if (ab.getPixel(p.fx + x, p.fy + y)) { uint16_t k = y * FW + x; bits[k >> 3] |= 1 << (k & 7); }
  }
  ab.clear();
  ab.drawRect(0, 2, FW * 2 + 4, FH * 2 + 4, WHITE);
  for (uint8_t x = 0; x < FW; x++) for (uint8_t y = 0; y < FH; y++) { uint16_t k = y * FW + x; if (bits[k >> 3] >> (k & 7) & 1) ab.fillRect(2 + x * 2, 4 + y * 2, 2, 2, WHITE); }
  // the card beside it, everything centred on x 106: which photo, who's in it, how much of them (big), how good that is,
  // any bonus, and the points
  tiny(92, 3, PSTR("PHOTO"), 5); tinyNum(116, 3, showN + 1);
  const char* ex[3]; uint8_t ne = 0;                        // (bonuses take turns on one line)
  if (p.dbl) ex[ne++] = PSTR("DOUBLE!"); if (p.gotBird) ex[ne++] = PSTR("BIRD!"); if (p.gotStar) ex[ne++] = PSTR("STAR!");
  if (ne) { const char* b = ex[tick / 40 % ne]; tiny(106 - tinyLen(b) / 2, 46, b, 9); }
  if (p.who == 255) {                                       // no cryptid in it: a bird's something, otherwise an insult
    const char *a = PSTR("NICE"), *b = PSTR("BIRD");
    if (!p.gotBird && p.gotStar) { a = PSTR("LUCKY"); b = PSTR("STAR"); }
    else if (!p.gotBird) { uint8_t k = hash(p.t) % 6 * 2; a = (const char*)pgm_read_ptr(INSULTS + k); b = (const char*)pgm_read_ptr(INSULTS + k + 1); }
    txt(107 - strlen_P(a) * 3, 13, a); txt(107 - strlen_P(b) * 3, 25, b);
  }
  else {
    const char* n = (const char*)pgm_read_ptr(NAMES + p.who); txt(107 - strlen_P(n) * 3, 12, n);
    uint8_t w = digits(p.pct) * 12 + 4, x = 106 - w / 2; num(x, 22, p.pct, 2); tinyChar(x + w - 4, 31, '%', WHITE);
    const char* g = p.pct >= 97 ? PSTR("PERFECT!") : p.pct >= 80 ? PSTR("GREAT") : p.pct >= 50 ? PSTR("GOOD") : PSTR("PEEKING"); tiny(106 - tinyLen(g) / 2, 39, g, 9);
  }
  int16_t e = 106 - (digits(p.pts) + (p.pts ? 1 : 0)) * 3; if (p.pts) letter(e, 55, '+', 1); num(e, 55, p.pts);
  if (ab.justPressed(B_BUTTON)) {
    add(p.pts);
    if (++showN >= FILM) {                                // the end: bonuses for a full set of cryptids, more if every photo's good
      uint8_t lo = worst();                               // (judged on each cryptid's best photo, so the spare photo never spoils it)
      allFour = lo >= 30; tier = !allFour ? 0 : lo >= 85 ? 3 : lo >= 75 ? 2 : lo >= 50 ? 1 : 0;
      psum = total; if (allFour) add(1500); if (tier) add(pgm_read_word(TIER_PTS + tier - 1));
      speed = 0; if (allFour) for (uint8_t k = 0; k < 5; k++) if (secs < (k + 1) * 60) { speed = pgm_read_word(SPEED_PTS + k); break; }   // (fast, if you got all 4)
      add(speed);
      scr = TOTAL; page = 0; snd.tone(523, 80, 659, 80, 784, 160);
    }
    else snd.tone(p.pct >= 97 ? 1300 : 900, 40, 1500, 60);
  }
}

void outlined(int8_t x, int8_t y, const uint8_t* bm) {   // a picture in white, with a black edge round it
  for (uint8_t d = 0; d < 9; d++) Sprites::drawErase(x + d % 3 - 1, y + d / 3 - 1, bm, 0);
  Sprites::drawSelfMasked(x, y, bm, 0);
}
void pressB(uint8_t x, uint8_t y) { ab.fillRect(x, y, 33, 9, BLACK); ab.drawRect(x, y, 33, 9, WHITE); tiny(x + 3, y + 2, PSTR("PRESS B"), 7, WHITE); }
void title() {
  camX = wrap(camX + (tick & 1)); drawFar();          // (just the far-off hills and mountains behind the name)
  ab.fillRect(19, 29, 38, 18, BLACK);                       // the name in big 3D letters, and a film camera (its body solid black)
  outlined(19, 4, T_CRYPTID); outlined(19, 21, T_CAMERA); outlined(65, 28, T_CAM);
  static bool tune; if (!tune) { snd.tones(TUNE); tune = true; }   // (a little tune as the title comes up)
  if (ab.justPressed(A_BUTTON)) { ab.audio.toggle(); ab.audio.saveOnOff(); snd.tone(1000, 50, 1500, 80); }   // A: sound on or off (remembered; a beep says it's on)
  bool on = ab.audio.enabled(); ab.fillRect(60, 46, 60, 13, BLACK); Sprites::drawSelfMasked(61, 50, on ? SPK_ON : SPK_OFF, 0); tiny(72, 51, ab.audio.enabled() ? PSTR("SOUND ON") : PSTR("SOUND OFF"), 9, WHITE); Sprites::drawSelfMasked(on ? 106 : 110, 49, ABUTTON, 0);
  if (tick & 32) pressB(22, 50);                          // (under the camera)
  if (ab.justPressed(B_BUTTON)) { scr = INTRO; page = 0; shown = 0; tune = false; snd.tone(900, 40); }
}

// Agent Sculder of the FBI gives you the job, a page at a time, in a speech bubble, talking as the words come out.
// B: on (or all of a page at once).
const char P0[] PROGMEM = "I'M AGENT SCULDER,\nFBI. CRYPTIDS HAVE\nBEEN SPOTTED\nNEARBY.\n\nSNAP BIGFOOT,\nNESSIE, MOTHMAN\nAND THE ALIEN.";
const char P1[] PROGMEM = "^YOU HAVE\nFIVE PHOTOS\nLEFT ON THE\nROLL.^\n\nI'LL BE IN\nTHE VAN...";   // (^ switches to the bigger letters and back)
const char* const PAGES[] PROGMEM = { P0, P1 };
void intro() {
  const char* s = (const char*)pgm_read_ptr(PAGES + page); uint8_t len = strlen_P(s);
  const uint8_t* p = AGENT; uint8_t x = 0, pg = 0;          // him (packed: runs of solid bytes stored as the byte and a count)
  while (pg < 8) { uint8_t b = pgm_read_byte(p++), n = (b == 0 || b == 255) ? pgm_read_byte(p++) : 1; while (n--) { ab.sBuffer[pg * 128 + x] = b; if (++x == 48) { x = 0; pg++; } } }
  bool talking = shown < len;
  if (talking && (tick & 8)) ab.fillRect(21, 35, 7, 3, BLACK);   // (his mouth, moving as he talks)
  ab.fillRect(52, 2, 75, 61, WHITE); ab.drawPixel(52, 2, BLACK); ab.drawPixel(126, 2, BLACK); ab.drawPixel(52, 62, BLACK); ab.drawPixel(126, 62, BLACK);
  for (uint8_t k = 0; k < 6; k++) ab.drawFastHLine(46 + k, 33 - k, 7 - k, WHITE);   // the speech bubble, its tail pointing at him
  ink = BLACK; tiny(55, 5, s, shown, BLACK); ink = WHITE;
  if (talking && tick % 3 == 0) { char c = pgm_read_byte(s + shown++); if (c > ' ' && (shown & 1)) snd.tone(140 + (c & 15) * 12, 20); }   // (a mumble for each word)
  else if (!talking && (tick & 32)) Sprites::drawErase(115, 51, BBUTTON, 0);   // (B, in a circle: on you go)
  if (ab.justPressed(B_BUTTON)) {
    if (talking) shown = len;
    else if (++page < 2) shown = 0;
    else { scr = PLAY; shots = 0; doneT = 0; flash = 0; fx = 44; fy = 18; camX = 0; resetCryptids(); snd.tone(900, 40); startMs = millis(); secs = 0; memset(best, 0, 4); }
  }
}

void setup() {
  ab.boot(); ab.display(); ab.flashlight(); ab.systemButtons(); ab.audio.begin(); ab.waitNoButtons();   // (begin(), without the logo: there's no room for it)
  ab.setFrameRate(60);
  randomSeed(micros()); resetCryptids();
}

void loop() {
  if (!ab.nextFrame()) return;
  ab.pollButtons(); ab.clear(); tick++;
  switch (scr) {
    case TITLE: title(); break;
    case INTRO: intro(); break;
    case PLAY: play(); break;
    case SHOW: showPhoto(); break;
    case TOTAL:
      if (page == 0) {                                     // page 1: each photo, who's in it and what it scored
        tiny(1, 1, PSTR("YOUR 5 PHOTOS"), 13); ab.drawFastHLine(0, 7, 128, WHITE);
        for (uint8_t i = 0; i < FILM; i++) {
          Photo& p = ph[i]; uint8_t y = 10 + i * 7; tinyNum(1, y, i + 1);
          if (p.who != 255) { const char* n = (const char*)pgm_read_ptr(NAMES + p.who); tiny(8, y, n, 9); tinyNum(40, y, p.pct); tinyChar(40 + digits(p.pct) * 4, y, '%', WHITE); }
          else tiny(8, y, p.gotBird ? PSTR("A BIRD") : p.gotStar ? PSTR("A SHOOTING STAR") : PSTR("NOTHING"), 15);
          if (p.dbl) tiny(58, y, PSTR("2 IN ONE!"), 9);
          tinyPts(y, p.pts);
        }
        ab.drawFastHLine(0, 46, 128, WHITE); tiny(1, 49, PSTR("PHOTO POINTS"), 12); tinyPts(49, psum);
        if (tick & 32) pressB(47, 56);
        if (ab.justPressed(B_BUTTON)) { page = 1; snd.tone(900, 40); }
        break;
      }
      {                                                    // page 2: the bonuses, each saying what you got or why not
        tiny(1, 1, PSTR("BONUSES"), 7); ab.drawFastHLine(0, 7, 128, WHITE);
        uint8_t have = 0; for (uint8_t i = 0; i < 4; i++) if (best[i] >= 30) have++;
        tiny(1, 10, PSTR("SNAP ALL 4 CRYPTIDS"), 19);
        if (allFour) tinyPts(10, 1500); else { tiny(105, 10, PSTR("GOT"), 3); tinyNum(121, 10, have); }
        tiny(1, 17, (const char*)pgm_read_ptr(TIERS + (tier ? tier - 1 : 0)), 14);
        if (tier) tinyPts(17, pgm_read_word(TIER_PTS + tier - 1)); else tiny(119, 17, PSTR("NO"), 2);
        tiny(1, 24, PSTR("SPEED"), 5); tinyNum(25, 24, secs / 60); tinyChar(29, 24, ':', WHITE); tinyNum(33, 24, secs % 60 / 10); tinyNum(37, 24, secs % 10);
        if (speed) tinyPts(24, speed); else tiny(allFour ? 119 : 85, 24, allFour ? PSTR("NO") : PSTR("NEEDS ALL 4"), 11);
        ab.drawFastHLine(0, 30, 128, WHITE);
        tiny(1, 37, PSTR("TOTAL"), 5); num(127 - digits(total) * 12, 32, total, 2);
        { uint8_t r = 0; while (r < 7 && total >= pgm_read_word(RANK_AT + r)) r++; centred(47, (const char*)pgm_read_ptr(RANKS + r)); }   // what kind of photographer you are
        if (tick & 32) pressB(47, 55);
        if (ab.justPressed(B_BUTTON)) { scr = TITLE; snd.tone(900, 40); }
      }
      break;
  }
#ifdef FPSDBG
  { static uint32_t last; uint32_t n = micros(); ab.fillRect(0, 0, 24, 8, BLACK); num(0, 0, (n - last) / 100); last = n; }   // (frame time, 0.1ms)
#endif
  ab.display();
}
