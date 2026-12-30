#include "render.hpp"
#include "stage.hpp"
#include "dancers.hpp"
#include "baglama.hpp"
float pulse(float u, float center, float radius) {
    return smooth(radius, 0, abs(u - center));
}
float between(float u, float start, float end, float ramp = .5f) {
    return smooth(start - ramp, start + ramp, u) * smooth(end + ramp, end - ramp, u);
}
struct Cue {
    float e[6];
};
vector<Cue> cues;
float envelope(int role, float t) {
    int k = int(t * 120.f);
    if (k < 0 || k >= int(cues.size()) - 1)
        return 0;
    return mix(cues[k].e[role], cues[k + 1].e[role], fract(t * 120));
}
float rootX[3] = {-2.79, 0, 2.79};
float rootZ[3] = {-.34, .3, -.34};
float sizeOf(int i) {
    return i == 0 ? .958f : i == 1 ? 1.035f : .938f;
}
int who(float t) {
    if (t < 6 || t >= 102 || (t >= 50 && t < 54))
        return -1;
    static const int leads[] = {1, 0, 2, 1, 0, 2, 1, 0, 3, 3, 3, 2,
                                1, 0, 2, 1, 0, 2, 1, 3, 3, 3, 3};
    return leads[int((t - 6 - (t >= 54 ? 4 : 0)) / 4)];
}
int closeup(float t) {
    if (instrumental(t))
        return player(t);
    if (t >= 5.94f && t < 9.89f)
        return 1;
    if (t >= 9.89f && t < 14.f)
        return 0;
    if (t >= 14 && t < 18.f)
        return 2;
    if (t >= 25.9f && t < 29.90f)
        return 2;
    if (t >= 29.9f && t < 33.9f)
        return 1;
    if (t >= 53.9f && t < 57.88f)
        return 2;
    if (t >= 61.94f && t < 65.9f)
        return 0;
    if (t >= 69.87f && t < 73.95f)
        return 1;
    if (t >= 73.95f && t < 77.94f)
        return 0;
    if (t >= 77.94f && t < 81.92f)
        return 2;
    return -1;
}
float shot(float t) {
    V tgt(0, 1.51, 0);
    float angle = .082f * sinf(.55f * t), el = .048f + .017f * cosf(.48f * t), dist = 12,
          w = 9.92f, roll = 0, dof = .87;
    int focus = closeup(t);
    if (instrumental(t)) {
        float a = t < 6 ? (t - 2) / 3.92f : t < 54 ? (t - 52) / 1.9f : (t - 102) / 2.f;
        dist = 5.27f;
        angle = -.184f + .27f * a;
        el = .167f - .126f * a;
        dof = 5.8f;
        if (t < 6) {
            float z = smooth(.19f, .96f, a);
            tgt = V(rootX[focus] + .139f, 1.35f + .49f * z, rootZ[focus] + .46f);
            w = 2.82f + 2.21f * z;
        } else if (t < 54) {
            tgt = V(rootX[focus] + .11f, 1.818f, rootZ[focus] + .24f);
            w = 5.15f - .19f * a;
        } else {
            tgt = V(rootX[focus] + .132f, 1.410f, rootZ[focus] + .462f);
            w = 3.344f - .353f * a;
        }
    } else if (focus >= 0) {
        float a = .5f + .5f * sin(t * .785398f + .02f);
        dist = 6.7f;
        angle = ((1 - focus) * .142f + .143f * sinf(t * .88f));
        w = 4.97f - .82f * a;
        el = .058f * cosf(t * .619f);
        tgt = V(rootX[focus] + .053f * (1 - focus), focus == 1 ? 2.139f : 2.034f,
                rootZ[focus] + .132f);
        dof = 5.4;
    } else if (t < 6.f) {
        angle = -.048f + .08f * smooth(0, 6, t);
        tgt.y = 1.72f - .18f * smooth(0, 6, t);
        w = 10.57f - .77f * smooth(0, 6, t);
        el = .018f + .038f * smooth(0, 6, t);
    } else if (t >= 50 && t < 52) {
        float a = (t - 50) * .5;
        dist = 5.1f;
        tgt = V(.06, .75, .48);
        angle = -.32f + .52f * a;
        el = .052;
        w = 3.3f + .71f * a;
        dof = 5;
    } else if (t >= 52 && t < 53.9f) {
        angle = (t - 52) * .202f - .24f;
        el = .253f - .09f * (t - 52);
        w = 10.37f;
        dof = 1.3;
    } else if ((t >= 18 && t < 25.9) || (t >= 38 && t < 50) || (t >= 81.92f && t < 102)) {
        float part = t < 26 ? t - 18 : t < 50 ? t - 38 : t - 82;
        float u = part * .579f;
        angle = .296f * sinf(u);
        el = .046f + .023f * sinf(u - .8);
        w = 10.27f - .28f * cosf(1.3f * u);
        tgt.x = .25f * angle;
        dist = 11.75f;
        dof = 1.25;
        if ((t >= 42 && t < 46) || (t >= 90 && t < 94)) {
            el = .213f + .114f * cosf((t - 42) * .7854f);
            angle = .409f * sinf((t - 42) * .7854f + .68f);
            w = 10.65f;
            dist = 12.61f;
            tgt.y = 1.37;
        }
        if (t >= 98) {
            angle *= smooth(102, 98, t);
            el = .058;
            w = 9.78f;
            tgt.y = 1.54f;
        }
    } else if (t >= 102) {
        float a = smooth(102, 106, t);
        el = .061f - .028f * a;
        angle = 0;
        tgt.y = 1.49f + .11f * a;
        w = 9.74f + .55f * a;
    }
    V eye = tgt + V(sinf(angle) * cosf(el), sinf(el), cosf(angle) * cosf(el)) * dist;
    cam.init(eye, tgt, w, roll, W, H);
    return dof;
}
void dance(int id, float t) {
    float global = 2 * t;
    float beat = global < 12 ? global
                             : (global < 204 ? 12 + fmodf(global - 12, 32.f)
                                             : 40 + (global - 204) * 1.04f);
    float off = (id - 1) * (.058f + .05f * between(beat, 15, 27));

    float aSolo = 0;
    for (float q = 6; q < 102; q += 4)
        if (q != 50 && who(q + .5f) == id)
            aSolo += between(t, q, q + 4, .27f);
    float chorus = between(t, 38, 50, .43f) + between(t, 86, 102, .43f);
    float follow = smooth(105.4, 106, t);
    float calm = follow;
    int step = int(floorf(global - off));
    if (step < 0)
        step = 0;
    float danceBeat = max(0.f, global - off);
    float phase = tau * danceBeat;
    float rock = cosf(phase * .5f - .45f) * (1 - calm);
    float lean = sin(phase * .5f - .28f) * (1 - calm);
    float bounce = (.5f + .5f * cosf(phase - .24f)) * (1 - calm);
    float u = fract(danceBeat),
          active = smooth(0, .6f, danceBeat) * smooth(212, 211.0f, danceBeat);
    float lift = powf(max(0.f, sinf(pi * u)), 1.36f) * active;
    float dip = pulse(t, 4.16f, .53f) * .64f + pulse(t, 20.16f, .79f) +
                pulse(t, 36.3f, .62f) * .59f + pulse(t, 46.23f, .7f) + pulse(t, 52.42f, .5f) +
                pulse(t, 59.4f, .68f) * .66f + pulse(t, 67.3f, .77f) * .64f +
                pulse(t, 84.4f, .7f) + pulse(t, 92.4f, .63f) * .88f + pulse(t, 104.9f, .62f);
    dip *= 1 - .67f * aSolo;
    float twist = (between(t, 2, 5.5) + between(t, 18, 24) + between(t, 38, 44) +
                   between(t, 58, 61) + between(t, 86, 89.8) + between(t, 97, 101)) *
                  sinf(t * pi * .5f);
    float trot = between(t, 48, 54) + between(t, 65.9, 69.8) + between(t, 90, 96);
    float turn =
        between(t, 21, 24) + between(t, 42, 45) + between(t, 66, 69) + between(t, 93, 96);
    float hop =
        between(t, 1, 4) + between(t, 49.5, 53.2) + between(t, 101.7, 105.3) + .6f * chorus;
    float jump =
        (hop * .085f + pulse(t, 105.72f, .246f) * .15f) * sq(sat(sin(pi * (u - .08f))));
    float dir = step % 2 == 0 ? 1 : -1;
    // Keep neighbouring dancers outside solo close-ups.
    int focus = closeup(t);
    float spread = focus >= 0 ? (id - focus) * 1.24f : 0;
    F world = F(V(rootX[id] + spread, 0, rootZ[id])).scale(sizeOf(id));
    F shoe[2];
    V mid = 0;
    for (int side : {-1, 1}) {
        bool moving = dir == side;
        int n = moving ? step : step - 1;
        auto destination = [&](int k) {
            float q = (k + .50f) * .5f;
            float route = (.157f * sinf(q * pi * .5f) + .064f * sinf(q * pi * .25f)) *
                          smooth(0, 2, q) * smooth(105, 103, q);
            float forward =
                .155f * sinf(q * pi * .5f + .39f) * smooth(0, 2, q) * smooth(105, 103, q);
            return V(side * (.276f + .064f * smooth(103, 104, q)) + route, 0,
                     forward + .032f * side);
        };
        V p = mix(destination(n - 2), destination(n), moving ? smooth(.04, .93, u) : 1.f);
        mid += p * .5f;
        float high = moving ? lift : 0;
        float kick = high * (.135f + .11f * aSolo + .14f * hop + .26f * between(t, 49.85, 52) +
                             .10f * trot);
        float d = high * (.149f + .175f * aSolo + .076f * trot + .13f * hop +
                          .059f * sin(pi * danceBeat * .5f));
        p += V(.094f * side * high, d + jump, kick);
        float yaw = side * (.196f + .29f * high) - .135f * (id - 1) + twist * .28f;
        shoe[side > 0] =
            F(p).ry(yaw).rx(high * (.29f * cosf(u * pi) - .135f)).rz(-side * .07f * high);
    }
    float sway = -.114f * lean + .024f * rock;
    float h = 1.026f - .112f * bounce - .397f * dip + .037f * lift + jump;
    if (danceBeat < .6f)
        h += .037f * (1 - danceBeat / .6f);
    mid += V(sway, h, .014f - .091f * dip);
    float yaw =
        -(id - 1) * (.139f + .60f * turn) + .136f * lean + twist * .54f + trot * .125f * rock;
    F pel = F(mid).ry(yaw * .72f).rz(-.048f * rock);
    F tr = F(mid)
               .ry(yaw)
               .rz(-.098f * lean - .05f * rock - .12f * twist)
               .rx(.027f + .19f * dip + .077f * bounce - .06f * hop);
    float start = smooth(-.34, 2.1, global);
    float raised = .75f * chorus + .78f * between(t, 2, 5) + .8f * between(t, 23, 28) +
                   .84f * between(t, 48, 54) + .9f * between(t, 64, 69) +
                   .75f * between(t, 101, 104);
    float end = smooth(104.8f, 105.76f, t);
    auto s = trio[id];
    ball(world * pel.at(0, .024, 0), V(.374, .179, .236), s.cloth, .85, 24);
    for (int side : {-1, 1})
        leg(world * pel, s, id, side, world * shoe[side > 0]);
    bool music = instrumental(t) && id == player(t);
    if (music)
        tr = F(mid).ry(.085f * lean).rz(-.052f * lean).rx(.027f + .044f * bounce);
    vest(world * tr, s);
    if (music)
        baglama(world * tr, s, t);
    else
        for (int side : {-1, 1}) {
            float splay = .26f * rock * side + .126f * sinf(phase - .97f) * (1 - calm);
            float hi = side * (id == 0 ? -1 : 1);
            float shoulder = -.18f + .24f * raised + splay + .20f * dip - .14f * turn;
            float display = .67f * chorus + between(t, 2, 5) + between(t, 19, 22) +
                            between(t, 49.7, 53) + between(t, 58, 61) + between(t, 65, 68) +
                            between(t, 102.4, 105);
            float wave = sin((danceBeat - 3.5f) * pi * .48f + id * .71f) * side;
            shoulder += display * (.37f * wave + .175f);
            float elbow = .38f + .29f * raised + .33f * side * lean +
                          .29f * sin(phase - .55f) * (1 - calm);
            elbow += display * (.65f * wave + .174f);
            float front = .092f + .13f * side * lean + .08f * twist;
            shoulder = mix(-1.33f, shoulder, start);
            elbow = mix(-.29f, elbow, start);
            if (id != 1) {
                shoulder += .23f * hi * aSolo;
                elbow += .54f * hi * aSolo;
            } else {
                shoulder += .28f * aSolo;
                elbow += .32f * aSolo;
            }
            float hands = (between(t, 6, 18) + between(t, 25.9, 34) + between(t, 54, 65.8) +
                           between(t, 69.9, 82)) *
                          (1 - aSolo);
            shoulder = mix(shoulder, -.81f + .17f * rock * side, hands);
            elbow = mix(elbow, 1.12f + .25f * cosf(phase), hands);
            front += hands * .29f;
            shoulder = mix(shoulder, .16f + .16f * hi, end);
            elbow = mix(elbow, .82f + .43f * hi, end);
            float snap = .5f + .5f * cosf(phase * 2 - .7f + side * .3f);
            arm(world * tr, s, side, shoulder, elbow, .45f * rock + .21f * sinf(phase), snap,
                front, id, t);
        }
    float look = ((id - 1) * -.20f * chorus + .14f * sin(danceBeat * pi * .25f)) * (1 - calm);
    look += (id - 1) * .081f * aSolo;
    F skull = tr.at(0, 1.302, 0)
                  .ry(look - .31f * twist - .24f * turn * (1 - id))
                  .rx(.078f * cosf(phase - .71f) * (1 - calm) - .099f - .103f * dip)
                  .rz(.032f * lean + .075f * sinf(phase * .25f) * (1 - calm));
    if (music)
        skull = skull.rx(.13 + .093 * sin(phase * .25f));
    head(world * skull, s, id, t, envelope(id, t), envelope(id + 3, t), phase, calm);
}
void festival(float t) {
    for (int i = 0; i < 195; i++) {
        float cycle = 5.8f + rnd(414 + i) * 4, u = fract(t / cycle + rnd(i + 178));
        if (i >= 38) {
            float time = t - (t < 55 ? 38.f : t < 98 ? 86.f : 100.65f) - rnd(544 + i) * 1.63f;
            if (time < 0 || time > 5.3f)
                continue;
            u = time / 5.3f;
        }
        float x = (rnd(75 + i) * 2 - 1) * 6 + .51f * sinf(t * 2 + rnd(i * 352) * tau);
        float z = -4.5f + 4 * rnd(i + 891), y = 5 - u * 5.4f;
        if (i >= 38) {
            z = -2.6f + 4.2f * rnd(845 + i);
            y = .03 + u * (20 + rnd(54 + i) * 7) - u * u * 29;
            x = (i % 2 ? 1 : -1) * (4.9f - u * 7.3f * rnd(378 + i)) + .27f * sinf(i + t * 4);
        }
        if (y < .02)
            continue;

        M m(i % 4 == 0   ? 0xdd2635
            : i % 4 == 1 ? 0xffb329
            : i % 4 == 2 ? 0xffe6bc
                         : 0x27b7af,
            .24);
        F f = F(V(x, y, z)).rx(2 * t + i).ry(t * 3.1f + i).rz(t * 4.62f + i * 8);
        float w = i >= 38 ? .031f : .021f;
        panel(f(V(-w, -1.6 * w, 0)), f(V(w, -1.6 * w, 0)), f(V(w, 1.6 * w, 0)),
              f(V(-w, 1.6 * w, 0)), m);
    }
}
void scene(float t) {
    float dof = shot(t);
    Camera save = cam;
    cam.focal *= float(BW) / W;
    cam.W = BW;
    cam.H = BH;
    vertices.clear();
    tris.clear();
    city(t);
    backdrop(dof);
    cam = save;
    vertices.clear();
    tris.clear();
    for (int i = 0; i < 3; i++)
        dance(i, t);
    festival(t);
    render();
}
int main(int argc, char **argv) {
    // film width height fps start end [step]   (end is exclusive)
    if (argc < 6) {
        fprintf(stderr, "film WIDTH HEIGHT FPS FIRST LAST [STEP]\n");
        return 1;
    }
    W = atoi(argv[1]);
    H = atoi(argv[2]);
    int fps = atoi(argv[3]), first = atoi(argv[4]), last = atoi(argv[5]),
        step = argc > 6 ? atoi(argv[6]) : 1;
    if (W < 128 || H < 128 || W > 8192 || H > 8192 || W % 2 || H % 2 || fps < 1 || fps > 120 ||
        step <= 0 || step > 107 * fps || first < 0 || last > 107 * fps || last <= first)
        return 2;
    BW = W / 2;
    BH = H / 2;
    init();
    Cue c;
    ifstream file("cue.dat", ios::binary);
    while (file.read((char *)&c, sizeof c))
        cues.push_back(c);
    if (cues.size() != 107 * 120 || file.gcount() != 0) {
        fprintf(stderr, "Expected exactly 12,840 lip samples in cue.dat\n");
        return 3;
    }
    double begin = omp_get_wtime();
    for (int k = first; k < last; k += step) {
        scene(k / float(fps));
        if (fwrite(pixels.data(), 1, pixels.size(), stdout) != pixels.size())
            return 1;
        if ((k - first) % 10 == 0 || k + step >= last)
            fprintf(stderr, "Frame %d, %zu triangles, %.3f sec/frame\n", k, tris.size(),
                    (omp_get_wtime() - begin) / ((k - first) / step + 1));
    }
    return 0;
}
