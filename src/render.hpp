// Three-dimensional software renderer. World Y points up and +Z points toward the audience.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <initializer_list>
#include <map>
#include <utility>
#include <vector>
#ifdef _OPENMP
#include <omp.h>
#else
#include <chrono>
inline double omp_get_wtime() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}
#endif
using namespace std;
using U = unsigned char;
const float pi = 3.141592654f, tau = 2 * pi;
float sq(float a) {
    return a * a;
}
float sat(float a) {
    return min(1.f, max(0.f, a));
}
float fract(float a) {
    return a - floorf(a);
}
float smooth(float a, float b, float x) {
    float t = sat((x - a) / (b - a));
    return t * t * (3 - 2 * t);
}
template <class T> T mix(T a, T b, float t) {
    return a + (b - a) * t;
}
float rnd(unsigned n) {
    n = (n ^ (n >> 16)) * 0x7feb352du;
    n = (n ^ (n >> 15)) * 0x846ca68bu;
    return (n ^ (n >> 16)) * (1.f / 4294967296.f);
}
struct V {
    float x, y, z;
    V(float a = 0) : x(a), y(a), z(a) {}
    V(float a, float b, float c) : x(a), y(b), z(c) {}
    V operator+(V b) const { return V(x + b.x, y + b.y, z + b.z); }
    V operator-(V b) const { return V(x - b.x, y - b.y, z - b.z); }
    V operator-() const { return V(-x, -y, -z); }
    V operator*(float a) const { return V(x * a, y * a, z * a); }
    V operator/(float a) const { return *this * (1 / a); }
    V operator*(V a) const { return V(x * a.x, y * a.y, z * a.z); }
    void operator+=(V a) { *this = *this + a; }
};
const V X(1, 0, 0), Y(0, 1, 0), Z(0, 0, 1);
V rgb(int a) {
    return V(a >> 16, (a >> 8) & 255, a & 255) * (1.f / 255);
}
float dot(V a, V b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
V cross(V a, V b) {
    return V(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
float len(V a) {
    return sqrtf(dot(a, a));
}
V norm(V a) {
    return a * (1 / sqrtf(max(1.e-22f, dot(a, a))));
}
struct F {
    V p, x, y, z;
    F(V p = 0, V x = X, V y = Y, V z = Z) : p(p), x(x), y(y), z(z) {}
    V vec(V a) const { return x * a.x + y * a.y + z * a.z; }
    V operator()(V a) const { return p + vec(a); }
    F operator*(F f) const { return F((*this)(f.p), vec(f.x), vec(f.y), vec(f.z)); }
    F at(V a) const { return F((*this)(a), x, y, z); }
    F at(float a, float b, float c) const { return at(V(a, b, c)); }
    F rx(float a) const {
        float c = cosf(a), s = sinf(a);
        return F(p, x, y * c + z * s, z * c - y * s);
    }
    F ry(float a) const {
        float c = cosf(a), s = sinf(a);
        return F(p, x * c - z * s, y, z * c + x * s);
    }
    F rz(float a) const {
        float c = cosf(a), s = sinf(a);
        return F(p, x * c + y * s, y * c - x * s, z);
    }
    F scale(float s) const { return F(p, x * s, y * s, z * s); }
};
F alignY(V a, V b, V ref = Z) {
    V y = norm(b - a), x = norm(cross(y, fabsf(dot(y, ref)) > .98f ? X : ref));
    return F((a + b) * .5f, x, y, cross(x, y));
}
struct M {
    V c;
    float spec, emit;
    M(int a = 0xffffff, float gloss = .1f, float e = 0) : c(rgb(a)), spec(gloss), emit(e) {}
    M(V a, float g = 0, float e = 0) : c(a), spec(g), emit(e) {}
};
struct Vertex {
    V p, n;
};
struct Tri {
    int a, b, c;
    M m;
};
vector<Vertex> vertices;
vector<Tri> tris;
int vert(V p, V n) {
    vertices.push_back({p, n});
    return vertices.size() - 1;
}
void tri(int a, int b, int c, M m) {
    tris.push_back({a, b, c, m});
}
void quad(int a, int b, int c, int d, M m) {
    tri(a, b, c, m);
    tri(a, c, d, m);
}
void panel(V a, V b, V c, V d, M m, V n = V()) {
    if (dot(n, n) < 1e-5)
        n = norm(cross(b - a, d - a));
    int k = vert(a, n);
    vert(b, n);
    vert(c, n);
    vert(d, n);
    quad(k, k + 1, k + 2, k + 3, m);
}
void box(F f, V size, M m) {
    for (int i = 0; i < 3; i++) {
        V a = f.x * size.x, b = f.y * size.y, c = f.z * size.z;
        for (float s : {-1.f, 1.f})
            panel(f.p - a - b + c * s, f.p + a - b + c * s, f.p + a + b + c * s,
                  f.p - a + b + c * s, m, norm(f.z) * s);
        f = F(f.p, f.y, f.z, f.x);
        size = V(size.y, size.z, size.x);
    }
}
struct R {
    float x, z, y, nx, nz, ny;
};
// Rounded ellipsoids, cylinders, beads and enamel shells.
float spow(float x, float e) {
    return copysignf(powf(fabsf(x), e), x);
}
struct Circle {
    float x, z, nx, nz;
};
map<pair<int, int>, vector<Circle>> circles;
const vector<Circle> &ring(int n, float e) {
    auto &r = circles[{n, int(e * 1000)}];
    if (!r.size())
        for (int i = 0; i < n; i++) {
            float a = i * tau / n, x = cosf(a), z = sinf(a);
            if (fabsf(x) < .00001f)
                x = 0;
            if (fabsf(z) < .00001f)
                z = 0;
            r.push_back({spow(x, e), spow(z, e), spow(x, 2 - e), spow(z, 2 - e)});
        }
    return r;
}
void lathe(F f, const vector<R> &profile, M m, int n = 24, float e = 1) {
    auto &rr = ring(n, e);
    int k = vertices.size();
    for (auto &r : profile) {
        for (auto q : rr)
            vert(f(V(r.x * q.x, r.y, r.z * q.z)),
                 norm(f.vec(V(r.nx * q.nx, r.ny, r.nz * q.nz))));
    }
    for (int i = 1; i < int(profile.size()); i++, k += n)
        for (int j = 0; j < n; j++) {
            int a = k + j, b = k + (j + 1) % n;
            quad(a, a + n, b + n, b, m);
        }
}
void ball(F f, V h, M m, float e = 1, int n = 20, float ey = -1) {
    if (ey < 0)
        ey = e;
    int v = n / 2;
    vector<R> pr;
    pr.reserve(v + 1);
    for (int i = 0; i <= v; i++) {
        float a = (i * 1.f / v - .5f) * pi, x = i && i < v ? cosf(a) : 0, y = sinf(a);
        float w = spow(x, ey), nw = spow(x, 2 - ey);
        pr.push_back(
            {h.x * w, h.z * w, h.y * spow(y, ey), nw / h.x, nw / h.z, spow(y, 2 - ey) / h.y});
    }
    lathe(f, pr, m, n, e);
}
void cyl(F f, float a, float b, float h, M m, int n = 24, float bevel = .015, float z = 1) {
    float w = min(bevel, min(h * .95f, min(a, b) * .85f)), s = (a - b) / (2 * h);
    auto r = [&](float x, float y, float nx, float ny) {
        return R{x, x * z, y, nx, nx / z, ny + nx * s};
    };
    lathe(f,
          {r(0, -h, 0, -1), r(a - w, -h, 0, -1), r(a - .28f * w, -h + w * .28f, .707, -.707),
           r(a, -h + w, 1, 0), r(b, h - w, 1, 0), r(b - w * .28f, h - w * .28f, .707, .707),
           r(b - w, h, 0, 1), r(0, h, 0, 1)},
          m, n);
}
void bar(V a, V b, float w, M m, int n = 12, float bev = .005) {
    cyl(alignY(a, b), w, w, len(b - a) * .5f, m, n, bev);
}
void pipe(const vector<V> &a, float w, M m, int n = 8) {
    auto &rr = ring(n, 1);
    V u = Z;
    int k = vertices.size();
    for (int i = 0; i < int(a.size()); i++) {
        V t = norm(a[min(int(a.size()) - 1, i + 1)] - a[max(0, i - 1)]);
        if (abs(dot(t, u)) > .995)
            u = X;
        V v = norm(cross(t, u));
        u = cross(v, t);
        for (auto q : rr) {
            V N = u * q.x + v * q.z;
            vert(a[i] + N * w, N);
        }
        if (i) {
            for (int j = 0; j < n; j++) {
                int l = k + j, r = k + (j + 1) % n;
                quad(l, r, r + n, l + n, m);
            }
            k += n;
        }
    }
}
void hoop(F f, float a, float b, float w, M m, int k = 32) {
    vector<V> p;
    for (int j = 0; j <= k; j++)
        p.push_back(f(V(a * cosf(tau * j / k), 0, b * sinf(tau * j / k))));
    pipe(p, w, m);
}
struct Camera {
    V o, x, y, z;
    float focal;
    int W, H;
    void init(V eye, V target, float width, float roll, int w, int h) {
        o = eye;
        z = norm(eye - target);
        x = norm(cross(Y, z));
        y = cross(z, x);
        V u = x * cosf(roll) + y * sinf(roll);
        y = cross(z, u);
        x = u;
        W = w;
        H = h;
        focal = w * len(target - eye) / width;
    }
    V point(V v) const {
        V p = v - o;
        float d = -dot(p, z);
        return V(W * .5f + dot(p, x) * focal / d, H * .5f - dot(p, y) * focal / d, 1 / d);
    }
    V ray(float i, float j) const {
        return (x * (i - W * .5f) - y * (j - H * .5f)) / focal - z;
    }
} cam;
const V sun = norm(V(-.66, 1, .47)), sx = norm(cross(Y, sun)), sy = cross(sun, sx);
const int SS = 1536;
const float sw = SS / 11.7f;
V shadowP(V p) {
    return V(SS * .5f + dot(p, sx) * sw, SS * .5f + dot(p, sy) * sw, dot(p, sun));
}
vector<float> shadow(SS *SS);
struct G {
    V n;
    M m;
};
struct Raster {
    int w, h;
    vector<float> depths;
    vector<G> data;
    void setup(int ww, int hh) {
        w = ww;
        h = hh;
        depths.resize(w * h);
        data.resize(w * h);
    }
    void draw(bool sh) {
        int W = sh ? SS : w, H = sh ? SS : h;
        auto &z = sh ? shadow : depths;
        fill(z.begin(), z.end(), sh ? -80.f : 0.f);
        vector<V> projected(vertices.size());
        const int strip = 48;
        int N = (H + strip - 1) / strip;
        vector<vector<int>> bins(N);
        for (int i = 0; i < int(vertices.size()); i++)
            projected[i] = sh ? shadowP(vertices[i].p) : cam.point(vertices[i].p);
        for (int j = 0; j < int(tris.size()); j++) {
            auto &t = tris[j];
            V p = projected[t.a], q = projected[t.b], r = projected[t.c];
            if (!sh && min({p.z, q.z, r.z}) < 0)
                continue;
            if (max({p.x, q.x, r.x}) < 0 || min({p.x, q.x, r.x}) >= W)
                continue;
            int a = max(0, (int)ceilf(min({p.y, q.y, r.y}))),
                b = min(H - 1, (int)floorf(max({p.y, q.y, r.y})));
            if (a <= b)
                for (int i = a / strip; i <= b / strip; i++)
                    bins[i].push_back(j);
        }
#pragma omp parallel for schedule(dynamic)
        for (int k = 0; k < N; k++) {
            for (int j : bins[k]) {
                auto &t = tris[j];
                V p = projected[t.a], q = projected[t.b], r = projected[t.c];
                int ymin = max(k * strip, (int)ceilf(min({p.y, q.y, r.y}))),
                    ymax =
                        min(min(H - 1, (k + 1) * strip - 1), (int)floorf(max({p.y, q.y, r.y})));
                int xmin = max(0, (int)ceilf(min({p.x, q.x, r.x}))),
                    xmax = min(W - 1, (int)floorf(max({p.x, q.x, r.x})));
                V a = q - p, b = r - p;
                float D = a.x * b.y - a.y * b.x;
                if (fabsf(D) < 1e-8)
                    continue;
                float ax = b.y / D, ay = -b.x / D, bx = -a.y / D, by = a.x / D;
                for (int y = ymin; y <= ymax; y++) {
                    float A = ay * (y - p.y), B = by * (y - p.y);
                    int start = xmin, stop = xmax;
                    if (stop - start > 50) {
                        auto edge = [&](float u, float d) {
                            if (fabsf(d) < 1e-10)
                                return;
                            float v = p.x - u / d;
                            if (v > W + 1 || v < -1) {
                                if ((v > W + 1) == (d > 0))
                                    start = W;
                                return;
                            }
                            if (d > 0)
                                start = max(start, (int)v - 1);
                            else
                                stop = min(stop, (int)v + 1);
                        };
                        edge(A, ax);
                        edge(B, bx);
                        edge(1 - A - B, -ax - bx);
                    }
                    for (int x = start; x <= stop; x++) {
                        float u = A + ax * (x - p.x), v = B + bx * (x - p.x);
                        if (u < -.00004f || v < -.00004f || u + v > 1.00004f)
                            continue;
                        float d = p.z + a.z * u + b.z * v;
                        int i = y * W + x;
                        if (d > z[i]) {
                            z[i] = d;
                            if (!sh) {
                                V n = vertices[t.a].n * (1 - u - v) + vertices[t.b].n * u +
                                      vertices[t.c].n * v;
                                data[i] = {norm(n), t.m};
                            }
                        }
                    }
                }
            }
        }
    }
} layer, back;
const int taps = 18;
float offsets[8][taps][2];
void init() {
    vertices.reserve(500000);
    tris.reserve(900000);
    for (int j = 0; j < 8; j++)
        for (int i = 0; i < taps; i++) {
            float a = 2.399963f * i + j * .785398f, r = sqrtf((i + .5f) / taps);
            offsets[j][i][0] = cosf(a) * r;
            offsets[j][i][1] = sinf(a) * r;
        }
}
inline float shaded(V p, V n, int k) {
    V s = shadowP(p + n * .012f);
    if (s.x < 25 || s.x > SS - 26 || s.y < 25 || s.y > SS - 26)
        return 0;
    int sx = int(s.x + .5f), sy = int(s.y + .5f);
    auto z = &shadow[sy * SS + sx];
    float depth = s.z + .007f;
    float d = max({z[0], z[-4], z[4], z[SS * 4], z[-SS * 4]}) - depth;
    float radius = min(20.f, 2.f + max(d, 0.f) * 8.f);
    int hit = 0;
    float bias = .0025f * radius;
    for (auto &q : offsets[k])
        hit += z[int(32.5f + q[0] * radius) - 32 + SS * (int(32.5f + q[1] * radius) - 32)] >
               depth + bias;
    return hit * (1.f / taps);
}
float pow4(float a) {
    a *= a;
    return a * a;
}
V light(M m, V n, V view, float shade, float ao) {
    float nl = dot(n, sun), nv = sat(dot(view, n));
    V r = n * (2 * nv) - view;
    float rim = pow4(1 - nv);
    float key = sqrtf(sat(nl + .06f)) * (1 - shade * .94f);
    float warm = sat(dot(n, norm(V(.88, .46, -.75))));
    V base = V(.605, .587, .61) + V(.15, .20, .245) * n.y + V(.43, .375, .30) * key +
             V(.25, .16, .085) * warm + V(.23, .15, .095) * sq(min(0.f, n.y));
    V col = m.c * base;
    float high = sat(dot(r, sun)), A = pow4(pow4(high)), B = A * A;
    float soft = sat(dot(r, V(.372, .856, .358)));
    float glint = pow4(pow4(soft));
    float sp = m.spec;
    col += V(1, .89, .7) * ((A * .44f + B * B * 1.4f) * (1 - shade) * sp);
    col += V(.67, .85, 1) * (sp * (.36f * glint + .16f * sq(sat(r.y))));
    col += V(1, .74, .42) * (pow4(warm) * (.25f + .48f * sp)) +
           V(.77, .88, 1) * (rim * (.095f + .48f * sp));
    col = col * ao;
    return mix(col, m.c * (1.f + .22f * m.emit), min(1.f, m.emit));
}
void blur(vector<V> &src, int w, int h, int radius, int rounds = 2) {
    if (radius < 1)
        return;
    vector<V> b(w * h);
    for (int t = 0; t < rounds; t++) {
#pragma omp parallel for
        for (int j = 0; j < h; j++) {
            auto a = &src[j * w];
            V s = a[0] * radius;
            for (int i = 0; i <= radius; i++)
                s += a[i];
            for (int i = 0; i < w; i++) {
                b[j * w + i] = s / (2 * radius + 1);
                s += a[min(i + radius + 1, w - 1)] - a[max(i - radius, 0)];
            }
        }
#pragma omp parallel for
        for (int i = 0; i < w; i++) {
            V s = b[i] * radius;
            for (int j = 0; j <= radius; j++)
                s += b[i + j * w];
            for (int j = 0; j < h; j++) {
                src[j * w + i] = s / (2 * radius + 1);
                s += b[i + min(j + radius + 1, h - 1) * w] - b[i + max(j - radius, 0) * w];
            }
        }
    }
}
V sample(const vector<V> &a, int w, int h, float x, float y) {
    x = max(0.f, min(w - 1.001f, x));
    y = max(0.f, min(h - 1.001f, y));
    int i = int(y) * w + int(x);
    return mix(mix(a[i], a[i + 1], fract(x)), mix(a[i + w], a[i + w + 1], fract(x)), fract(y));
}
