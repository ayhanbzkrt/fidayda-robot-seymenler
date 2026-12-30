const M brass(0xda8a31, .59), gold(0xffc561, .45), dark(0x202433, .29), cer(0xfff0d6, .41),
    joint(0x414251, .51), ruby(0xb51d30, .22), cream(0xffe6af, .13), slate(0x131f32, .13);
struct Suit {
    M vest, cloth, sash, led, headband;
};
Suit trio[] = {
    {M(0x086966, .18), M(0x153047), M(0xd63626, .12), M(0x6dfff0, 0, 1.44), M(0x107977, .13)},
    {M(0xa31a2d, .2), M(0x221f38), M(0xffad26, .18), M(0xffbe3c, 0, 1.4), M(0xe63725, .12)},
    {M(0x263478, .2), M(0x272445), M(0xdb253b, .16), M(0x93d4ff, 0, 1.52), M(0x195aa4, .14)}};
void diamonds(F f, float a, float b, float h, int n, M m, M m2) {
    for (int i = 0; i < n; i++) {
        float u = i * tau / n;
        auto at = [&](float t, float y) { return f(V(a * sinf(t), y, b * cosf(t))); };
        V normal = norm(f.vec(V(sinf(u) / a, 0, cosf(u) / b)));
        for (int j = 0; j < 2; j++) {
            float w = (j ? .38f : .86f), dx = pi / n * w, dy = h * w;
            V p = normal * (.003f * (j + 1));
            panel(at(u, -dy) + p, at(u + dx, 0) + p, at(u, dy) + p, at(u - dx, 0) + p,
                  j ? m2 : m, normal);
        }
    }
}
void head(F f, Suit s, int id, float t, float mouth, float shape, float phase, float excited) {
    // Ear pads, enamel hood and recessed curved faceplate.
    ball(f, V(.595, .466, .454), cer, .60, 40);
    for (float side : {-1.f, 1.f}) {
        F e = f.at(.586 * side, -.018, 0).rz(-side * pi * .5f);
        cyl(e, .228, .225, .055, dark, 28, .021);
        cyl(e.at(0, .059, 0), .206, .186, .043, brass, 28, .02);
        cyl(e.at(0, .096, 0), .163, .157, .02, s.vest);
        cyl(e.at(0, .121, 0), .099, .087, .015, gold);
        cyl(e.at(0, .134, 0), .06, .06, .01, joint, 16);
        for (int u = 0; u < 5; u++) {
            float a = tau * u / 5;
            ball(e.at(sinf(a) * .128, .119, cosf(a) * .128), V(.014), gold, 1, 8);
        }
    }
    F v = f.at(0, -.014, .234);
    F lens = v.rx(pi * .5);
    auto rim = [&](initializer_list<V> points, M m) {
        vector<R> rr;
        for (auto q : points) {
            float sn = sinf(q.z);
            rr.push_back({.554f * q.x, .387f * q.x, q.y, sn, sn * 1.43f, cosf(q.z)});
        }
        lathe(lens, rr, m, 72, .685f);
    };
    rim({{.968, .035, 1.57},
         {1, .103, 1.57},
         {.996, .154, 1.43},
         {.977, .191, 1.12},
         {.94, .221, .62},
         {.914, .232, .33},
         {.897, .23, -.4}},
        brass);
    rim({{.897, .23, .35}, {.889, .238, .46}, {.877, .242, .31}, {.857, .242, -.25}},
        M(0x252e3c, .46));
    vector<R> curve;
    for (int i = 0; i <= 20; i++) {
        float r = i / 20.f, rd = r * .857f;
        float dz = .198f * r * r * r + .013f * r;
        curve.push_back({.554f * rd, .387f * rd, .298f - .0495f * pow4(r) - .0065f * r * r,
                         dz / .474f, dz / .332f, 1});
    }
    lathe(lens, curve, M(0x08172a, .189), 72, .685f);
    float blink = smooth(.081, .008, abs(fract((t + id * .484f + .24f) / 2.2f) - .61f) * 2.2f);
    float smile = smooth(.66, .92, sinf(phase * .25f + id * 2.7f)) * .7f + excited * .6f;
    smile = min(1.f, smile);
    for (float side : {-1.f, 1.f}) {
        float x = side * (.187f + .004f * cosf(phase));
        F e = v.at(x, .111, .293f).ry(.091f * side);
        float high = .081f * (1 - blink) * (1 - .84f * smile) + .014f;
        if (smile < .37f) {
            ball(e, V(.055f * (1 + .22 * blink), high, .016f), s.led, .81, 20);
            if (high > .065)
                ball(e.at(-.017f, .054f, .013f), V(.016f, .022f, .008f), M(0xffffff, 0, 1.65),
                     1, 12);
        } else {
            vector<V> arc;
            for (int j = -6; j <= 6; j++)
                arc.push_back(e(V(j * .010f, .017f + (.031f - .00165f * sq(j)) * smile, 0)));
            pipe(arc, .023f, s.led, 10);
            for (auto p : {arc.front(), arc.back()})
                ball(F(p), V(.023), s.led, 1, 12);
        }
        for (int k = -1; k <= 1; k++)
            ball(v.at(.304 * side + k * .025, -.014, .289 - k * .0055 * side).rz(-.39f),
                 V(.007f, .019f, .006f), M(0xff7154, 0, .99), 1, 8);
    }
    F vtx = v;
    // Brushed, swept moustache. Two tapered volumes respond to each vowel.
    for (float sgn : {-1.f, 1.f}) {
        float shift = (id - 1) * .013;
        auto along = [&](float q, float a, float r) {
            float width = .312f + (id == 1 ? .042f : 0.f);
            float x = q * width, v = powf(max(0.f, sinf(pi * powf(q, .735f))), .52f);
            float sweep = id == 0   ? -.127f * q * q
                          : id == 1 ? -.130f * q * q + .048f * q
                                    : -.035f * q - .039f * q * q;
            float y = -.066f + sweep + .012f * mouth + .009f * sinf(phase) * q * q;
            float hair = (.066f + shift) * v * r;
            return vtx(
                V(x * sgn, y + hair * cosf(a), .366f - q * q * .011f + hair * sinf(a) * .85f));
        };
        int n = 24, l = 14, k = vertices.size();
        for (int j = 0; j <= n; j++)
            for (int m = 0; m < l; m++) {
                float q = j / float(n), a = tau * m / l;
                V P = along(q, a, 1);
                V N = norm(vtx.vec(V(sgn * (2 * q - 1) * .38f, cosf(a), sinf(a))));
                vert(P, N);
            }
        const int pigment[] = {0x684235, 0x56372d, 0xb6aba1};
        for (int j = 0; j < n; j++)
            for (int m = 0; m < l; m++) {
                int a = k + j * l + m, b = k + j * l + (m + 1) % l;
                quad(a, b, b + l, a + l, M(pigment[id], .21f));
            }
        for (float a : {.04f, .56f, 1.04f, 1.67f, 2.52f, 3.12f}) {
            vector<V> line;
            for (int j = 0; j <= 18; j++)
                line.push_back(along((1 + j) * .05f, a + .19f * sinf(.29f * j), 1.015f));
            pipe(line, (a < .09f || a > 3 ? .0052f : .0029f),
                 M(id == 2 ? 0xe4d5bf : (a < .09f || a > 3 ? 0xd2954c : 0x956147), .19), 6);
        }
    }
    F mf = v.at(0, -.207, .298);
    if (mouth > .125) {
        float w = (.038f + .052f * shape) * (.84f + .16f * mouth);
        float h = .006f + .052f * mouth;
        hoop(mf.rx(pi * .5), w, h, .0118f, s.led, 24);
    } else {
        vector<V> arc;
        for (int j = -8; j <= 8; j++)
            arc.push_back(mf(V(j * .009f, -.015f + .00050f * sq(j), 0)));
        pipe(arc, .010f, s.led, 10);
        for (auto p : {arc.front(), arc.back()})
            ball(F(p), V(.010), s.led, 1, 8);
    }
    // Fabric cap, decorative woven wrap and tassel.
    F cap = f.at(0, .442, -.018).rz((id - 1) * .078f - .035f).rx(-.048f);
    cyl(cap.at(0, .061, 0), .445, .384, .172, M(0x9d1025, .09), 40, .053, .85);
    cyl(cap.at(0, .219, 0), .38, .348, .027, M(0x9b1832), 36, .014, .85);
    cyl(cap.at(0, .003, 0), .542, .49, .091, s.headband, 44, .022, .827);
    for (int j : {-1, 1}) {
        float w = .519f - j * .022f;
        hoop(cap.at(0, j * .065, 0), w, w * .828, .014, gold, 48);
        hoop(cap.at(0, j * .087, 0), w - .005, (w - .005) * .828, .01, dark, 48);
    }
    diamonds(cap, .527, .436, .071f, 23, cream, s.cloth);
    cyl(cap.at(0, .25, 0), .056, .044, .023, brass, 20);
    float delta = cosf(phase - .9f) * .051f;
    float a = id == 0 ? -1 : 1;
    V end = cap(V(a * (.57f + delta), -.015f + .064f * sinf(phase), .094));
    vector<V> l = {cap(V(0, .255, 0)), cap(V(a * .23, .268, .012)), cap(V(a * .401, .23, .045)),
                   cap(V(a * .504, .183, .075)), end};
    pipe(l, .019, slate);
    V tip = end + f.vec(V(delta * a * 1.5f, -.193, .057 + delta));
    cyl(alignY(tip, end), .058, .025, .107, slate, 12);
    ball(F(end), V(.044), gold, 1, 12);
}
void vest(F f, Suit s) {
    ball(f.at(0, .454, 0), V(.385, .395, .25), s.vest, .72, 32);
    ball(f.at(0, .522, .072), V(.157, .288, .204), cream, .74, 24);
    for (float side : {-1.f, 1.f}) {
        // Mirrored goldwork along the open jacket.
        vector<V> p;
        for (int j = 0; j <= 20; j++) {
            float a = j / 20.f;
            p.push_back(f(V(side * (.088 + .068 * a + .026 * sinf(pi * a)), .22 + .564 * a,
                            .235 + .034 * sinf(pi * a) - .061 * pow4(a))));
        }
        pipe(p, .015f, gold, 8);
        for (int j = 0; j < 3; j++) {
            float y = .355 + j * .119;
            vector<V> swirl;
            for (int k = 0; k <= 24; k++) {
                float a = k / 24.f, rad = (1 - a * .8f) * .078f, angle = a * 7.1f;
                float x = .222f - rad * cosf(angle), v = y + rad * sinf(angle) * .76f;
                float z = .254f - .060f * powf(x / .30f, 3) - .026f * sq((v - .45f) / .29f);
                swirl.push_back(f(V(side * x, v, z)));
            }
            pipe(swirl, .011f, gold, 6);
            ball(F(swirl.back()), V(.016), gold, 1, 8);
        }
    }
    for (int i = 0; i < 4; i++)
        ball(f.at(0, .332 + i * .096, .274), V(.023), brass, 1, 12);
    cyl(f.at(0, .77, 0), .149, .15, .1, joint);
    for (int j = 0; j < 3; j++)
        cyl(f.at(0, .735 + .05 * j, 0), .165, .165, .013, gold, 20);
    F sash = f.at(0, .157, 0);
    cyl(sash, .399, .385, .104, s.sash, 36, .024, .74);
    for (float j : {-1.f, 1.f}) {
        hoop(sash.at(0, j * .071, 0), .398, .299, .011, cream, 40);
        hoop(sash.at(0, j * .093, 0), .385, .29, .012, s.cloth, 40);
    }
    diamonds(sash, .4, .297, .072, 20, s.cloth, gold);
    F med = f.at(.025, .675, .27).rx(pi * .5);
    cyl(med, .074, .075, .018, brass);
    cyl(med.at(0, .02, 0), .055, .055, .01, s.vest);
    ball(med.at(0, .03, 0), V(.027), s.led, 1, 12);
}
// The lead dancer's handkerchief has a pinned corner and a delayed motion at the hem.
void kerchief(V grip, float t, float side) {
    auto cloth = [&](float u, float v) {
        float p = t * tau * 2.f - v * 3.15f;
        float spread = .18f * sinf(pi * v) + .018f * v;
        float swing = .20f * sinf(p * .50f) + .076f * sinf(p);
        float fold = .053f * sinf(u * 6.6f + p * .52f) + .030f * sinf(p - .68f * u);
        return grip +
               V((swing + .036f) * v + u * spread,
                 -v * (.663f - .103f * cosf(p * .5f) + fold * .52f),
                 .07f + (.15f * sinf(p * .5f + .5f) + fold) * sqrtf(v) + u * .07f * spread);
    };
    for (int j = 0; j < 22; j++)
        for (int i = 0; i < 14; i++) {
            float x = i / 7.f - 1, y = j / 22.f;
            V a = cloth(x, y), b = cloth(x + 1 / 7.f, y), c = cloth(x + 1 / 7.f, y + 1 / 22.f),
              d = cloth(x, y + 1 / 22.f);
            M m = i == 1 || i == 12 || j == 17 ? M(0xffda83, .12) : M(0xd4142e, .13);
            V n = norm(cross(b - a, d - a));
            if (n.z < 0)
                n = -n;
            panel(a, b, c, d, m, n);
        }
    ball(F(grip + V(0, 0, .058)), V(.048), ruby, 1, 12);
}
void arm(F tr, Suit s, int side, float a, float b, float twist, float snap, float front, int id,
         float t) {
    V shoulder = tr(V(.373 * side, .594, 0));
    V upper = norm(tr.vec(V(side * cosf(a), sinf(a), front)));
    V elbow = shoulder + upper * .40f;
    V lower = norm(tr.vec(V(side * cosf(b), sinf(b), front + .18f)));
    V wrist = elbow + lower * .374;
    ball(F(shoulder), V(.147), dark, 1, 16);
    F sleeve = alignY(shoulder, elbow);
    cyl(sleeve, .162, .121, .171, s.vest, 20, .033);
    for (int j = 0; j < 2; j++)
        cyl(sleeve.at(0, .102 + .042 * j, 0), .137 - .006 * j, .134 - .006 * j, .012, gold, 20,
            .006);
    cyl(sleeve.at(0, -.107, 0), .165, .16, .018, brass, 20, .01);
    ball(F(elbow), V(.108), joint, 1, 20);
    cyl(F(elbow).rx(pi * .5).at(0, .09, 0), .064, .057, .023, brass, 16);
    F fore = alignY(elbow, wrist);
    cyl(fore, .102, .092, .145, cer, 20, .025);
    cyl(fore.at(0, .094, 0), .106, .109, .044, s.vest, 20);
    cyl(fore.at(0, .136, 0), .112, .112, .013, gold, 20);
    ball(F(wrist), V(.081f), dark, 1, 16);
    F palm = fore.at(0, .264, 0).ry(twist * side).rz(side * (snap * .39f - .16f));
    if (id == 1 && side > 0) {
        snap = 1.6f;
        kerchief(palm(V(0, .097, .061)), t, side);
    }
    ball(palm, V(.106, .108, .074), cer, .61, 16);
    for (int k = -1; k <= 1; k++) {
        F finger = palm.at(k * .062, .081, .016)
                       .rz(-k * .16f)
                       .rx(.25f + snap * (.55f + k * side * .29f));
        cyl(finger.at(0, .037, 0), .031, .030, .044, dark, 10);
        ball(finger.at(0, .078, 0), V(.034, .055, .034), cer, .69, 12);
    }
    ball(palm.at(.102 * side, .018, .054).rz(-side * .62f), V(.044, .077, .044), gold, .8, 12);
}
void leg(F pelvis, Suit s, int id, int side, F shoe) {
    V hip = pelvis(V(.204f * side, 0, 0)), ankle = shoe(V(0, .154, 0));
    V axis = norm(ankle - hip), pole = pelvis.vec(V(.54f * side, 0, 1));
    V front = norm(pole - axis * dot(pole, axis));
    V knee = (hip + ankle) * .5f +
             front * sqrtf(max(.0001f, sq(.47f) - dot(ankle - hip, ankle - hip) * .25f));
    F thigh = alignY(knee, hip), shin = alignY(ankle, knee);
    ball(thigh, V(.217f, len(knee - hip) * .5f + .098f, .225f), s.cloth, .82f, 24);
    cyl(thigh.at(0, -.133, 0), .151, .185, .05, s.cloth, 20, .02);
    cyl(thigh.at(0, -.179, 0), .145, .154, .015, s.sash, 20, .006);
    ball(F(knee), V(.129), joint, 1, 16);
    ball(F(knee + pelvis.z * .105), V(.093, .089, .047), brass, .82, 16);
    cyl(shin, .089, .128, len(knee - ankle) * .37f, cer, 20, .022);
    for (int j = 0; j < 3; j++)
        cyl(shin.at(0, -.114f + .044f * j, 0), .104 + j * .006, .105 + j * .006, .012,
            j == 1 ? s.vest : brass, 20, .006);
    ball(F(ankle), V(.112), dark, 1, 16);
    ball(shoe.at(0, .078, .063), V(.161, .072, .255), M(0x241b24, .27), .55, 24);
    ball(shoe.at(0, .132, .065), V(.159, .109, .245), M(0x3d2828, .49), .68, 24);
    ball(shoe.at(0, .15, .169), V(.151, .075, .133), M(0x483335, .43), .77, 20);
    ball(shoe.at(0, .213, .103), V(.107, .023, .029), gold, .7, 12);
    feet[2 * id + (side > 0)] = shoe(V(0, 0, .044));
}
