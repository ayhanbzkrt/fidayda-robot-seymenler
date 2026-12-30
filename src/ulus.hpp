// Silhouette based on the rider and equestrian monument in the supplied Ulus photograph.
void monument(F p) {
    M limestone(0xd0ba9f, .06), marble(0xf4ddbc, .09), line(0xab9884, .06);
    M bronze(0x354947, .29), patina(0x50685b, .34), deep(0x273735, .23), edge(0x746e52, .33);
    box(p.at(0, 1.04, 0), V(.814, 1.48, .61), limestone);
    for (int i = 0; i < 6; i++) {
        float y = .261 + i * .371;
        for (int j = -1; j <= 1; j++) {
            M stone(mix(rgb(0xd1c1b2), rgb(0xf1dfca), rnd(700 + i * 17 + j)), .07);
            box(p.at(j * .538f, y, .613), V(.268, .184, .01), stone);
        }
        box(p.at(0, y + .185, 0), V(.82, .006, .618), line);
    }
    for (int side : {-1, 1})
        box(p.at(.807f * side, 1.21, .622), V(.048, 1.22, .04), limestone);
    box(p.at(0, 2.465, 0), V(.842, .082, .65), marble);
    box(p.at(0, 2.568, 0), V(.91, .039, .699), line);
    box(p.at(0, 2.657, 0), V(.952, .06, .719), marble);
    box(p.at(0, 2.753, 0), V(.848, .04, .65), limestone);
    box(p.at(0, 2.809, 0), V(.713, .027, .436), deep);
    for (int side : {-1, 1}) {
        vector<V> v;
        for (int j = 0; j < 13; j++) {
            float a = j / 12.f;
            v.push_back(p(V(side * (.28 + .43 * a), 2.20f - .18f * sinf(pi * a), .656f)));
        }
        pipe(v, .022, line);
    }
    // Raised relief on plinth.
    for (int i = 0; i < 3; i++)
        ball(p.at((i - 1) * .284, 1.73, .647).rz((1 - i) * .71), V(.119, .238, .041), line, .85,
             16);
    for (int s : {-1, 1})
        for (int j = 0; j < 8; j++)
            ball(p.at(s * (.34 - .03 * j), 1.29f - .039f * j, .65).rz(s * .57),
                 V(.045, .123, .031), marble, 1, 12);
    F horse = p.at(.07, 2.842, 0).ry(.052).scale(1.12);
    auto blob = [&](V v, V h, float ang, M m) { ball(horse.at(v).rz(ang), h, m, 1, 24); };
    auto join = [&](V a, V b, float r, float w, M m) {
        V u = horse(a), v = horse(b);
        float s = len(horse.y);
        cyl(alignY(u, v), s * r, s * w, len(v - u) * .5 + .006, m, 12, .005);
        ball(F(u), V(s * r), m, 1, 12);
        ball(F(v), V(s * w), m, 1, 12);
    };
    auto string = [&](vector<V> pts, float w, M m) {
        for (V &q : pts)
            q = horse(q);
        pipe(pts, w, m, 8);
    };
    // Chest, barrel, haunch and arched neck.
    blob({-.017, .886, 0}, {.599, .248, .249}, .054, bronze);
    blob({-.43, .918, 0}, {.272, .313, .259}, -.163, bronze);
    blob({.39, .902, 0}, {.289, .306, .248}, .03, bronze);
    blob({-.606, 1.171, 0}, {.203, .42, .199}, .395, bronze);
    blob({-.702, 1.344, 0}, {.164, .29, .16}, .73, bronze);
    blob({-.628, 1.376, 0}, {.112, .316, .11}, .804, deep);
    blob({-.886, 1.39, 0}, {.14, .235, .132}, -.56, bronze);
    blob({-.98, 1.278, 0}, {.106, .192, .096}, -.53, bronze);
    blob({-1.043, 1.175, 0}, {.104, .085, .106}, -.52, deep);
    for (int side : {-1, 1}) {
        blob({-.876, 1.595, .072f * side}, {.037, .102, .04}, .37, deep);
        blob({-.956, 1.429, .108f * side}, {.027, .022, .017}, 0, edge);
        string({{-.829, 1.52, .136f * side},
                {-.923, 1.334, .134f * side},
                {-1.010, 1.19, .09f * side},
                {-.821, 1.064, .19f * side},
                {-.603, 1.102, .216f * side},
                {-.223, 1.39, .116f * side}},
               .013f, deep);
        string({{-.93, 1.297, .114f * side}, {-1.098, 1.31, .052f * side}}, .019f, edge);
    }
    // Three grounded legs and one bent foreleg, as in the reference.
    auto limb = [&](V hip, V knee, V ankle, V pastern, V heel) {
        join(hip, knee, .13, .067, bronze);
        join(knee, ankle, .064, .039, bronze);
        join(ankle, pastern, .045, .032, patina);
        join(pastern, heel, .034, .041, bronze);
        blob(heel + V(-.026, -.023, 0), V(.075, .047, .048), .17, deep);
    };
    limb({-.484, .894, -.129}, {-.505, .521, -.144}, {-.503, .159, -.139}, {-.504, .102, -.139},
         {-.547, .055, -.14});
    limb({-.463, .856, .137}, {-.696, .668, .158}, {-.573, .484, .145}, {-.548, .455, .144},
         {-.548, .405, .144});
    limb({.45, .892, -.143}, {.522, .573, -.143}, {.615, .29, -.125}, {.60, .12, -.125},
         {.55, .052, -.126});
    limb({.365, .885, .143}, {.306, .62, .159}, {.382, .421, .168}, {.254, .109, .179},
         {.211, .054, .177});
    for (int j = 0; j < 5; j++) {
        float a = (j - 2) * .026;
        string({{.53, 1.074, a},
                {.661, 1.009, a},
                {.746, .897, a},
                {.777f + a, .68, a},
                {.822f + a, .528, a},
                {.874f + a, .465f + a, a}},
               .043, deep);
    }
    // Saddle, greatcoat, riding boots and reins.
    blob({.016, 1.11, 0}, {.313, .085, .296}, .02, deep);
    for (int side : {-1, 1}) {
        join({.04, 1.20, .09f * side}, {-.212, 1.02, .242f * side}, .105, .078, deep);
        join({-.211, 1.018, .242f * side}, {-.166, .716, .245f * side}, .074, .048, bronze);
        blob({-.207, .704, .251f * side}, {.099, .04, .055}, .036, deep);
        string({{-.275, .767, .266f * side},
                {-.247, .658, .266f * side},
                {-.11, .674, .26f * side}},
               .018, edge);
    }
    blob({.075, 1.222, 0}, {.176, .142, .181}, .055, bronze);
    cyl(horse.at(.083, 1.411, 0).rz(-.093), .141, .163, .218, bronze, 18, .037, .93);
    cyl(horse.at(.079, 1.314, 0), .148, .15, .022, deep, 16);
    blob({.086, 1.592, 0}, {.162, .062, .189}, 0, patina);
    join({.067, 1.607, 0}, {.057, 1.695, 0}, .064, .068, bronze);
    blob({.037, 1.731, 0}, {.089, .112, .076}, -.15, bronze);
    blob({-.046, 1.715, 0}, {.031, .024, .031}, .14, patina);
    cyl(horse.at(.046, 1.825, 0).rz(-.04), .101, .108, .063, deep, 22, .018);
    for (int side : {-1, 1}) {
        join({.046, 1.555, .144f * side}, {.031, 1.351, .165f * side}, .066, .056, bronze);
        join({.031, 1.351, .165f * side}, {-.207, 1.403, .113f * side}, .054, .04, patina);
        blob({-.232, 1.397, .12f * side}, {.061, .045, .04}, 0, bronze);
    }
}
void atakule(F t) {
    M stone(0xf5e7cd, .12), glass(0x21465c, .48), seam(0xbeafa0, .1), skyglass(0x426c7c, .4);
    // Tall shaft with inset vertical glazed strips.
    cyl(t.at(0, 2.15, 0), .278, .251, 2.31, stone, 32, .02);
    for (int i = 0; i < 4; i++) {
        F u = t.ry(i * pi * .5);
        box(u.at(0, 2.128, .263).rx(-.0058), V(.058, 2.247, .009), glass);
        for (float s : {-1.f, 1.f})
            box(u.at(s * .072f, 2.13, .261).rx(-.0058), V(.011, 2.25, .012), seam);
    }
    cyl(t.at(0, 4.452, 0), .258, .435, .104, stone, 48, .009);
    cyl(t.at(0, 4.617, 0), .44, .543, .068, seam, 48, .008);
    cyl(t.at(0, 4.751, 0), .559, .569, .08, glass, 48, .006);
    for (int i = 0; i < 36; i++)
        bar(t.ry(i * tau / 36)(V(0, 4.676, .558)), t.ry(i * tau / 36)(V(0, 4.821, .571)), .009,
            stone, 6, .001);
    cyl(t.at(0, 4.865, 0), .591, .61, .053, stone, 48);
    cyl(t.at(0, 4.965, 0), .503, .504, .056, skyglass, 48);
    cyl(t.at(0, 5.092, 0), .523, .746, .089, stone, 56, .017);
    cyl(t.at(0, 5.202, 0), .754, .764, .038, seam, 56, .009);
    cyl(t.at(0, 5.288, 0), .767, .746, .055, stone, 56, .01);
    // Glazed dome with diagonal triangulation.
    auto vertice = [&](int i, int j) {
        float phi = j * pi / 12.f, theta = (i + (j % 2) * .5f) * tau / 20;
        return t(V(.742f * sinf(theta) * cosf(phi), 5.337f + .622f * sinf(phi),
                   .742f * cosf(theta) * cosf(phi)));
    };
    for (int j = 0; j < 6; j++)
        for (int i = 0; i < 20; i++) {
            V a = vertice(i, j), b = vertice(i + 1, j), c = vertice(i + 1, j + 1),
              d = vertice(i, j + 1);
            V n = norm(a + b + c + d - t(V(0, 5.322, 0)) * 4);
            panel(a, b, c, d, M(mix(rgb(0x193b56), rgb(0x61899b), rnd(j * 20 + i)), .29), n);
            bar(a, b, .012, stone, 6, .001);
            bar(a, d, .012, stone, 6, .001);
            if (j % 2 == 0)
                bar(b, d, .012, stone, 6, .001);
            else
                bar(a, c, .012, stone, 6, .001);
        }
    cyl(t.at(0, 5.963, 0), .099, .072, .017, stone, 18, .004);
    cyl(t.at(0, 6.058, 0), .013, .006, .095, seam, 8, .002);
}
