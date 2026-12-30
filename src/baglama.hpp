bool instrumental(float t) {
    return (t >= 2 && t < 5.92f) || (t >= 52 && t < 53.9f) || (t >= 102 && t < 104);
}
int player(float t) {
    return t < 6 ? 0 : (t < 54 ? 2 : 1);
}
void baglama(F tr, Suit suit, float t) {
    M walnut(0x863c20, .29), pine(0xeab166, .22), ebony(0x2d1b1a, .26), nut(0xe9d992, .17),
        line(0x773719, .13), stringMat(0xffecae, .69);
    F lute = tr.at(-.315, .287, .588).rz(.312f + .026f * sinf(2 * pi * t)).rx(-.084);
    auto pos = [&](float x, float y, float z) { return lute(V(x, y, z)); };
    const int len = 38, around = 24;
    auto profile = [](float u) {
        return .341f * sqrtf(max(0.f, 4.f * u * (1 - u))) * (1.15f - .88f * u);
    };
    auto outline = [&](float u, float v) {
        float r = profile(u);
        return pos(u * .96f - .414f, cosf(v) * r, -sinf(v) * r * 1.11f);
    };
    for (int j = 0; j < len; j++) {
        float u = j / float(len), v = (j + 1) / float(len);
        for (int k = 0; k < around; k++) {
            float a = pi * k / around, b = pi * (k + 1) / around;
            V p = outline(u, a), q = outline(v, a), r = outline(v, b), s = outline(u, b);
            V n = norm(cross(q - p, s - p));
            if (dot(n, p - lute.p) < 0)
                n = -n;
            panel(p, q, r, s, k % 2 ? walnut : M(0xa0552a, .35), n);
        }
        panel(outline(u, pi), outline(v, pi), outline(v, 0), outline(u, 0), pine, lute.z);
    }
    for (float a : {0.f, pi}) {
        vector<V> q, d;
        for (int j = 0; j <= len; j++) {
            float u = j / float(len);
            q.push_back(outline(u, a) + lute.z * .003f);
            d.push_back(pos(u * .928 - .402, profile(u) * .94 * cosf(a), .004));
        }
        pipe(q, .009, ebony);
        pipe(d, .004, line, 6);
    }
    box(lute.at(.893, 0, -.009), V(.536, .052, .036), walnut);
    box(lute.at(.894, 0, .024), V(.53, .054, .009), ebony);
    box(lute.at(-.24, 0, .018), V(.014, .125, .02), walnut);
    box(lute.at(-.24, 0, .039), V(.007, .115, .006), nut);
    box(lute.at(-.394, 0, .009), V(.034, .075, .016), ebony);
    box(lute.at(1.283, 0, .034), V(.012, .058, .019), nut);
    box(lute.at(1.443, 0, -.033).ry(.134), V(.165, .059, .044), walnut);
    for (int i = 0; i < 7; i++) {
        float x = 1.327 + i * .041, sgn = i % 2 ? 1 : -1;
        cyl(lute.at(x, .058f * sgn, -.035), .011, .012, .058, ebony, 10, .003);
        ball(lute.at(x, .111f * sgn, -.035), V(.028, .032, .021), ebony, .69, 12);
    }
    for (int i = 1; i <= 21; i++) {
        float x = 1.283f - 1.523f * (1 - powf(2, -i / 18.f));
        box(lute.at(x, 0, .035), V(.0027, .056, .0035), nut);
        if (i % 5 == 0)
            ball(lute.at(x - .017, 0, .038), V(.009, .009, .004), cream, 1, 8);
    }
    for (int j = 0; j < 7; j++) {
        float py = j < 3   ? -.032 + j * .006
                   : j < 5 ? .001 + (j - 3) * .006
                           : .028 + (j - 5) * .006;
        bar(pos(-.411, py, .021), pos(-.24, py, .049), .00175, stringMat, 6, .0003);
        bar(pos(-.24, py, .049), pos(1.293, py, .049), .0018, stringMat, 6, .0004);
    }
    // Small inlay around the rosette.
    for (int side : {-1, 1}) {
        F ro = lute.at(.095, side * .113, .004).rx(pi * .5);
        cyl(ro, .045, .045, .003, line, 24, .001);
        cyl(ro.at(0, .004, 0), .035, .035, .003, ebony, 20, .001);
        for (int j = 0; j < 8; j++)
            ball(ro.ry(j * pi * .25).at(0, .007, .026), V(.005), nut, 1, 8);
    }
    for (int s : {-1, 1}) {
        float pulse = sinf(t * tau * 4);
        float fret = .956f + .089f * sinf(4 * pi * t) + .047f * sinf(t * 16);
        V palm = (s == -1 ? pos(-.076 + .016 * pulse, .046 + .083f * pulse, .139)
                          : pos(fret, -.083, .032));
        V sh = tr(V(.366 * s, .598f, 0));
        V elbow = tr(s == -1 ? V(-.693, .513 + .027f * pulse, .327)
                             : V(.706, .269 + .045f * sinf(4 * pi * t), .282));
        V wrist = palm + norm(elbow - palm) * .088;
        ball(F(sh), V(.143), joint, 1, 16);
        ball(F(elbow), V(.102), joint, 1, 20);
        auto segment = [&](V a, V b, float r, M m) {
            F f = alignY(a, b);
            float h = ::len(b - a) * .48f;
            cyl(f, r, r * .78, h, m, 22, .022);
            for (int k = 0; k < 2; k++)
                cyl(f.at(0, h - .046 - k * .045, 0), r * .88, r * .862, .012, brass, 20, .006);
        };
        segment(sh, elbow, .146f, suit.vest);
        segment(elbow, wrist, .112f, cer);
        ball(F(wrist), V(.088), joint, 1, 16);
        F hand = F(palm, lute.x, lute.y, lute.z);
        ball(hand, V(.097, .083, .066), cer, .66, 18);
        if (s < 0) {
            ball(hand.at(.069, -.036, -.039).rz(-.45), V(.051, .072, .034), gold, .8, 16);
            for (int i = 0; i < 3; i++)
                ball(hand.at(.043 - .047 * i, -.058, .013).rz(.33), V(.024, .046, .037), cer,
                     .63, 12);
            panel(hand({.078, -.034, -.038}), hand({.125, -.066, -.089}),
                  hand({.057, -.09, -.08}), hand({.078, -.034, -.038}), M(0xc02324), lute.z);
        } else {
            ball(hand.at(.028, .116, -.083), V(.048, .065, .041), gold, .88, 12);
            for (int i = -1; i < 2; i++) {
                float raise = .018f * (1 + cosf(i * 2.2f + t * tau * 4));
                ball(hand.at(i * .055f, .077f, .058f + raise).rz(.056f * i),
                     V(.026f, .074f, .026f), cer, .7, 14);
            }
        }
    }
}
