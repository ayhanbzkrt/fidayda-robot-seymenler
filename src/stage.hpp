#include "ulus.hpp"
// Ankara panorama, modeled at miniature scale.
void house(float x, float y, float z, float w, float ht, int seed) {
    F f = F(V(x, y, z)).ry((rnd(seed + 386) - .5f) * .52f);
    M lime(mix(rgb(0xffebcc), rgb(0xf2a964), rnd(seed) * .65f));
    M timber(0x874134), roof(mix(rgb(0xc44c30), rgb(0x944130), rnd(seed + 152)));
    box(f.at(0, ht * .45, 0), V(w * .9, ht * .55, w * .68), lime);
    box(f.at(0, ht * .72, 0), V(w, ht * .28, w * .83), lime);
    for (float h : {.44f, .94f})
        box(f.at(0, h * ht, 0), V(w * 1.03, .03, w * .85), timber);
    for (int s = -1; s <= 1; s++) {
        box(f.at(w * .57 * s, ht * .69, w * .84), V(w * .12, ht * .14, .03), M(0x453642));
        box(f.at(w * .57 * s, ht * .56, w * .85), V(w * .16, .02, .05), timber);
    }
    for (float s : {-1.f, 1.f}) {
        box(f.at(w * .944 * s, ht * .72, w * .84), V(w * .03, ht * .28, .026), timber);
        box(f.at(w * s, ht * .72, 0), V(.01, ht * .136, w * .18), M(0x593b40));
    }
    for (int i = 0; i < 4; i++) {
        F g = f.ry(pi * i * .5f);
        float a = (i % 2 ? .96f : 1.16f) * w, b = (i % 2 ? 1.16f : .96f) * w;
        panel(g(V(-a, ht, b)), g(V(a, ht, b)), g(V(0, ht + w * .47, 0)),
              g(V(0, ht + w * .47, 0)), roof, norm(g.y + g.z * .5f));
    }
    box(f.at(w * .46, ht + w * .26, 0), V(.07, w * .32, .08), M(0xf3c098));
}
void tree(V p, float h, int seed) {
    M leaf(mix(rgb(0x286c65), rgb(0xb0b853), rnd(seed)));
    if (seed % 4 == 0)
        ball(F(p + Y * h * .5), V(.18 * h, h * .51, .18 * h), leaf, 1, 12);
    else
        for (int i = 0; i < 3; i++)
            ball(F(p + V((rnd(seed + 6 * i) - .5f) * .65, .43f + rnd(seed + i * 18) * .37f,
                         rnd(seed - 54) * .2f) *
                           h),
                 V(.43, .4, .38) * h, leaf, 1, 12);
}
void city(float t) {
    for (int i = 0; i < 38; i++) {
        float x = (rnd(i * 47) * 2 - 1) * 60, y = 3 + rnd(i * 359) * 12,
              z = -34 - 20 * rnd(76 * i);
        for (int j = 0; j < 6; j++)
            ball(F(V(x + .85f * j, y + rnd(700 + i * 237 + j) * .7f, z + j * .05)),
                 V(1.9, .65f + 1.35f * rnd(6 + i + j), 1), M(0xfff9e6, 0, .93), 1, 12);
    }
    for (int j = 0; j < 3; j++)
        for (int i = -12; i <= 12; i++) {
            float x = i * 4, z = -40 + j * 9;
            float y = (2.2f - j * 1.22f) + rnd(6532 + j * 13 + i) * 2.4f;
            ball(F(V(x, y - 5, z)), V(7, 5, 2),
                 M(j == 0   ? 0x97899f
                   : j == 1 ? 0xbc8b7e
                            : 0xd0966c),
                 1, 16);
        }
    for (int i = -65; i < 66; i++) {
        float h = 1 + 2 * rnd(999 + i);
        box(F(V(i * .51, 0, -18 + rnd(i + 390) * 3)), V(.14 + .2 * rnd(113 + i), h, .46),
            M(mix(rgb(0xeab098), rgb(0xb6a3a2), rnd(i + 983))));
    }
    // Citadel with castellated walls and a cloth flag.
    F fort(V(-7.69f, 1.88f, -11.18f));
    ball(fort.at(0, -2.56, 0), V(4.9, 2.71, 2.65), M(0xb68258), 1, 24);
    for (int i = 0; i < 8; i++) {
        float x = i * .65f - 2.28f, z = -.17 * x * x, y = .33f + .18f * cosf(i * 2.1);
        F g = fort.at(x, y, z).ry(x * .37f);
        M stone(mix(rgb(0xb4734b), rgb(0xe5ae75), rnd(i + 8)));
        box(g, V(.41, .7, .23), stone);
        for (float u : {-.27f, 0.f, .27f})
            box(g.at(u, .78, 0), V(.08, .105, .23), stone);
        if (i % 2 == 0) {
            cyl(g.at(0, .16, .23), .45, .4, .84, stone, 8, 0);
            cyl(g.at(0, .955, .23), .45, .45, .07, M(0x85503e), 8, 0);
            for (int j = 0; j < 8; j++)
                box(g.at(0, .99, .23).ry(j * pi * .25).at(0, .11, .37), V(.09, .11, .055),
                    stone);
            for (float u : {-.14f, .14f})
                box(g.at(u, .54, .63), V(.03, .12, .02), M(0x543a35));
        }
    }
    F pole = fort.at(-.3, 2.65, 0);
    cyl(pole.at(0, -1.05, 0), .03, .028, 1.15, M(0x4b4148), 8, 0);
    auto flag = [&](float u, float v) {
        return pole(V(1.22f * u, -.8f * v + .08f * u * sinf(u * 7 - t * 4),
                      .133f * sinf(u * 10 - t * 6) * u));
    };
    for (int i = 0; i < 60; i++)
        for (int j = 0; j < 40; j++) {
            float u = i / 60.f, v = j / 40.f, x = (u + .00833f) * 1.5f - .5f,
                  y = v + .0125f - .5f;
            bool cres = sq(x) + sq(y) < .0625f && sq(x - .0625f) + sq(y) > .04f;
            float an = atan2f(y, x - .354f);
            bool star = sqrtf(sq(x - .354f) + sq(y)) < .087f - .039f * cosf(an * 5);
            panel(flag(u, v), flag(u + 1 / 60.f, v), flag(u + 1 / 60.f, v + .025),
                  flag(u, v + .025), M(cres || star ? 0xfffaf0 : 0xe9152e, 0, .43));
        }
    atakule(F(V(2.95, -.34, -10.35)));
    monument(F(V(-2.165, 0, -5.81)));
    for (int j = 0; j < 3; j++)
        for (int i = -24; i <= 24; i++) {
            int seed = i + 590 + j * 120;
            float x = (i + rnd(seed) * .38f) * 1.14f;
            float y = .28f + .24f * sin(.79 * x) + 1.2f * exp(-sq((x + 4.9f) * .39f)) +
                      .34 * rnd(i + j * 90) - j * .46f;
            float z = -9.52f + j * 1.67f + rnd(seed + 222) * .33f;
            if (x > 1.51 && x < 4.5)
                y -= .39;
            if (rnd(i * 91 + j * 87) < .26)
                tree(V(x, y, z), 1.34 + rnd(seed + 117), seed);
            else
                house(x, y, z, .48f + rnd(seed + 451) * .17f, 1 + rnd(seed + 722) * .64f, seed);
            if (j == 2)
                tree(V(x, -.45, z + .75), .81f + .63f * rnd(211 + i), seed * 11);
        }
    // Festival bunting, with separate cloth triangles.
    for (int s : {-1, 1}) {
        auto cord = [&](float u) {
            return V(s * (1 + 9 * u), 4.62f + 5.5f * sq(u - .62f), -4.1f + u * 2);
        };
        for (int i = 0; i < 21; i++) {
            V p = cord(i / 21.f), q = cord((i + 1) / 21.f);
            bar(p, q, .012, M(0x334055), 6, 0);
            V v = (p + q) * .5f +
                  V(.047f * sinf(t * 3 + i), -.47f, .156f * cosf(t * 3 + i * .87f));
            int colors[] = {0xdc4443, 0xf7b24b, 0x299494, 0xfdf2c1, 0xbc3944};
            panel(mix(p, q, .09), mix(p, q, .91), v, v, M(colors[(i + 2 + s) % 5]), Z);
        }
    }
    for (int s : {-1, 1})
        for (int i = 0; i < 29; i++) {
            float x = s * (6.4f + 1.1f * rnd(i + 157)), z = -4.7f + rnd(i + 399) * 3,
                  y = 1 + 2 * rnd(i + 39);
            if (i % 4 == 0)
                bar(V(x, 0, z), V(x, y, z), .073, M(0x693d38));
            ball(F(V(x, y, z)), V(.67, .69, .71),
                 M(mix(rgb(0xff8587), rgb(0xffcfb6), rnd(i + 712))), 1, 12);
        }
}
V ground(V p, float footprint) {
    float d = sqrtf(p.x * p.x + p.z * p.z);
    float u = p.x + .17f * p.z, v = p.z * .94f - p.x * .17f;
    float row = floorf(v * 2.6f);
    float seam = min(fract(v * 2.6f), 1 - fract(v * 2.6f));
    float g = .955f + rnd(int(row) + 100) * .095f +
              .018f * sinf(v * 76 + 1.26f * sinf(u * 3) + sinf(v * 17));
    V c = V(.91, .668, .454) * g;
    float joint = fract(.34f * u + rnd(int(row) + 45));
    if (seam < .019f || joint < .002f)
        c = c * .81;
    else if (seam < .033f)
        c = c * 1.055f;
    if (d > 3.32f && d < 4.16f) {
        V red = rgb(0xa2392a), blue = rgb(0x1c666a), white = rgb(0xfbd28a);
        float az = atan2f(p.z, p.x);
        float a = fabsf(fract(az * 44 / tau) - .5f) * 2, b = fabsf((d - 3.74f) / .42f);
        c = red;
        if (b > .96f)
            c = blue;
        else if (b > .9)
            c = white;
        else if (b > .76)
            c = int(floorf(132 * az / pi)) % 2 ? red : white;
        else if (b > .68)
            c = blue;
        else if (a + 1.5f * b < .98f)
            c = white;
        if (a + 1.5f * b < .73f)
            c = blue;
        if (a + 1.5f * b < .45f)
            c = white;
        if (a + 1.5f * b < .24f)
            c = red;
    }
    if (fabs(d - 3.20f) < .015f || fabs(d - 4.27f) < .018f)
        c = rgb(0x824331);
    if (d < 1.66f) {
        float r = d / (.9f + .46f * fabsf(cosf(atan2f(p.x, p.z) * 8)));
        if (fabs(d - 1.52f) < .018 || fabs(d - 1.6f) < .014 || fabs(r - .98f) < .038 ||
            fabs(r - .81f) < .03)
            c = rgb(0xb96235);
    }
    return mix(c, rgb(0xf3c793), smooth(4.2, 7, d) * .45f);
}
vector<V> bg, frame;
vector<float> occ, rawOcc;
vector<U> pixels;
int W, H, BW, BH;
void backdrop(float dof) {
    back.setup(BW, BH);
    back.draw(false);
    bg.resize(BW * BH);
#pragma omp parallel for
    for (int j = 0; j < BH; j++)
        for (int i = 0; i < BW; i++) {
            int k = i + BW * j;
            float d = back.depths[k];
            V v = norm(cam.ray(i, j));
            V sky = mix(rgb(0xffdfb9), rgb(0x68c6e4), smooth(-.092, .243, v.y));
            sky = mix(sky, rgb(0x439bcd), smooth(.28, .73, v.y));
            sky += V(.14, .071, .022) * sat(-v.x + .36f);
            if (d > 0) {
                auto &g = back.data[k];
                V p = cam.o + cam.ray(i, j) / d;
                V c = light(g.m, g.n, -v, 0, .95);
                float haze =
                    .057f + .305f * smooth(-4, -17, p.z) + .27f * smooth(-18, -38, p.z);
                if (p.y > 4 && p.z < -25)
                    haze = .24;
                bg[k] = mix(c, mix(rgb(0xffe3c8), sky, .44f), haze);
            } else
                bg[k] = sky;
        }
    blur(bg, BW, BH, int(dof * BW / 1280 + .5), 2);
}
V feet[6];
float floorRad = 5.5;
void render() {
    layer.setup(W, H);
    layer.draw(true);
    layer.draw(false);
    int w = W, h = H;
    auto &z = layer.depths;
    int aw = w / 2, ah = h / 2;
    frame.resize(w * h);
    pixels.resize(w * h * 3);
    occ.resize(aw * ah);
    rawOcc.resize(aw * ah);
#pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int k = y * w + x;
            V r = cam.ray(x, y);
            if (r.y < 0) {
                float d = -cam.o.y / r.y;
                V p = cam.o + r * d;
                if (1 / d > z[k] && sq(p.x) + sq(p.z) < sq(floorRad)) {
                    z[k] = 1 / d;
                    layer.data[k] = {Y, M(ground(p, d / cam.focal), -.001)};
                }
            }
        }
// Screen-space contact occlusion, noise smoothed with a bilateral depth test.
#pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < ah; y++)
        for (int x = 0; x < aw; x++) {
            int i = y * aw + x, k = 2 * y * w + x * 2;
            if (z[k] <= 0) {
                rawOcc[i] = 1;
                continue;
            }
            float d = 1 / z[k], scale = d / cam.focal;
            V n = layer.data[k].n;
            V r = cam.ray(x * 2, y * 2);
            float radius = min(185.f, .29f / scale);
            float total = 0;
            float a = dot(n, r), b = dot(n, cam.x), c = -dot(n, cam.y);
            int seed = (x * 17 + y * 13) & 7;
            for (int j = 0; j < 16; j++) {
                auto &q = offsets[seed][j];
                float rad = radius * (.18f + j * .047f);
                int dx = int(q[0] * rad), dy = int(q[1] * rad);
                if (unsigned(x * 2 + dx) >= unsigned(w) || unsigned(y * 2 + dy) >= unsigned(h))
                    continue;
                float v = z[k + dx + dy * w];
                if (v <= 0)
                    continue;
                float dd = 1 / v - d, sz = (dx * dx + dy * dy) * scale * scale + dd * dd;
                if (sz > .12f || sz < .000002f)
                    continue;
                float nd = a * dd + (b * dx + c * dy) * scale;
                total += sat((nd - .0022f) / sqrtf(sz) - .056f) * sq(1 - sz * 8.1f);
            }
            rawOcc[i] = max(.48f, 1 - total * .085f);
        }
#pragma omp parallel for
    for (int y = 0; y < ah; y++)
        for (int x = 0; x < aw; x++) {
            int i = y * aw + x, k = 2 * y * w + x * 2;
            float d = z[k], sum = 0, n = 0;
            if (!d || x < 2 || x > aw - 3 || y < 2 || y > ah - 3) {
                occ[i] = rawOcc[i];
                continue;
            }
            for (int j = -2; j <= 2; j++)
                for (int u = -2; u <= 2; u++)
                    if (fabsf(z[k + 2 * (j * w + u)] - d) < d * d * .037) {
                        sum += rawOcc[i + j * aw + u];
                        n++;
                    }
            occ[i] = sum / n;
        }
#pragma omp parallel for schedule(dynamic, 8)
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int k = y * w + x;
            V c;
            if (z[k] > 0) {
                float d = 1 / z[k];
                V r = cam.ray(x, y), p = cam.o + r * d;
                auto &g = layer.data[k];
                float ao = occ[y / 2 * aw + x / 2], sh = 0;
                if (dot(g.n, sun) > -.06f)
                    sh = shaded(p, g.n, (x + 3 * y) & 7);
                if (g.m.spec < 0) {
                    for (auto &f : feet) {
                        float s = sq(p.x - f.x) + sq(p.z - f.z) * .61f;
                        ao *= 1 - .48f * sq(sat(1 - s / .157f)) * sat(1 - f.y * 2.7f);
                    }
                    ao *= .93f;
                }
                c = light(g.m, g.n, -norm(r), sh, ao);
            } else
                c = sample(bg, BW, BH, x * (float(BW) / w), y * (float(BH) / h));
            frame[k] = c;
        }
    // Halation on the LED eyes and polished metal.
    int bw = w / 8, bh = h / 8;
    vector<V> bloom(bw * bh);
#pragma omp parallel for
    for (int j = 0; j < bh; j++)
        for (int i = 0; i < bw; i++) {
            V c = 0;
            for (int y = 0; y < 8; y += 2)
                for (int x = 0; x < 8; x += 2) {
                    V q = frame[(j * 8 + y) * w + i * 8 + x];
                    float a = max({q.x, q.y, q.z});
                    c += q * (sat(a - .93f) * .024f);
                }
            bloom[j * bw + i] = c;
        }
    blur(bloom, bw, bh, max(1, w / 720), 2);
#pragma omp parallel for
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int k = j * w + i;
            V c = frame[k] + sample(bloom, bw, bh, i * .125f, j * .125f);
            float vg = 1 - .078f * sq(sq(i * 2.f / w - 1) + sq(j * 2.f / h - 1)) * .57f;
            c = (c - V(.45f)) * (1.065f * vg) + V(.45f) + V(.004f, .001f, .008f);
            float noise = (rnd(k) - .5f) * 1.55f;
            auto byteC = [&](float a) {
                if (a > .895f)
                    a = .895f + .105f * (1 - 1 / (1 + 9.52f * (a - .895f)));
                return U(min(255.f, max(0.f, 255 * a + .5f + noise)));
            };
            pixels[k * 3] = byteC(c.x);
            pixels[k * 3 + 1] = byteC(c.y);
            pixels[k * 3 + 2] = byteC(c.z);
        }
}
