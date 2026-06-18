// CML Chaos Sync — Headless Version (无显示器)
// Compile: g++ -std=c++17 -O2 -o sync_headless main_headless.cpp
// Run:     ./sync_headless

#include <vector>
#include <random>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <chrono>

using namespace std;

static constexpr size_t N = 80;
static constexpr double EPS_INIT = 1e-7;

static inline double logistic(double x, double r) { return r * x * (1.0 - x); }

static inline double step_cml(double xl, double xc, double xr, double r, double eps) {
    double f = logistic(xc, r), fl = logistic(xl, r), fr = logistic(xr, r);
    return (1.0 - eps) * f + 0.5 * eps * (fl + fr);
}

int main() {
    auto t0 = chrono::steady_clock::now();
    const double R = 4.0;
    const double EPS = 0.30;

    vector<double> lat1(N), lat2(N);
    mt19937 rng1(0xC0FFEE), rng2(0xC0FFEE);
    uniform_real_distribution<double> init(0.1, 0.9);
    for (size_t i = 0; i < N; ++i) {
        lat1[i] = init(rng1);
        lat2[i] = lat1[i];
    }
    lat2[N/2] += EPS_INIT;

    // 预热
    for (size_t w = 0; w < 200; ++w) {
        vector<double> n1(N), n2(N);
        for (size_t i = 0; i < N; ++i) {
            size_t im = (i+N-1)%N, ip = (i+1)%N;
            n1[i] = step_cml(lat1[im], lat1[i], lat1[ip], R, EPS);
            n2[i] = step_cml(lat2[im], lat2[i], lat2[ip], R, EPS);
        }
        lat1.swap(n1); lat2.swap(n2);
    }

    // 模拟 5000 步
    const size_t STEPS = 5000;
    vector<double> hist;
    hist.reserve(STEPS);

    double mx = 0, cur = 0;
    for (size_t s = 0; s < STEPS; ++s) {
        vector<double> n1(N), n2(N);
        cur = 0;
        for (size_t i = 0; i < N; ++i) {
            size_t im = (i+N-1)%N, ip = (i+1)%N;
            n1[i] = step_cml(lat1[im], lat1[i], lat1[ip], R, EPS);
            n2[i] = step_cml(lat2[im], lat2[i], lat2[ip], R, EPS);
            cur = max(cur, fabs(n1[i] - n2[i]));
        }
        lat1.swap(n1); lat2.swap(n2);
        mx = max(mx, cur);
        hist.push_back(cur);
    }

    auto dur = chrono::steady_clock::now() - t0;

    // ── 输出ASCII瀑布图 ──
    cout << "\n╔══════════════════════════════════════════════════╗";
    cout << "\n║   Coupled Map Lattice — Chaos Synchronization   ║";
    cout << "\n╠══════════════════════════════════════════════════╣";
    cout << "\n║  N=80  r=4.0 (chaos)  EPS=0.30 (coupling)        ║";
    cout << "\n║  Initial perturbation: " << scientific << setprecision(0) << EPS_INIT
         << " (" << static_cast<int>(-log10(EPS_INIT)) << " digits)" << fixed << setprecision(4) << "      ║";
    cout << "\n╠══════════════════════════════════════════════════╣";
    cout << "\n║  Max sync error: " << scientific << mx*1e6 << "e-6" << fixed << setw(20) << "║";
    double sum = 0; for (double v: hist) sum += v;
    cout << "\n║  Avg sync error: " << scientific << (sum/hist.size())*1e6 << "e-6" << fixed << setw(20) << "║";
    cout << "\n║  Steps simulated: " << STEPS << "                      ║";
    cout << "\n║  Time: " << setprecision(2) << chrono::duration<double>(dur).count() << "s" << setw(28) << "║";
    cout << "\n╠══════════════════════════════════════════════════╣\n";
    cout << "║  ASCII Waterfall (last 60 steps, error heatmap) ║\n║  ";
    size_t W = 60;
    size_t start = hist.size() > W ? hist.size() - W : 0;
    for (size_t k = start; k < hist.size(); ++k) {
        double d = hist[k] / mx;
        char c = " .:-=+*#%@"[static_cast<int>(d * 9.9)];
        cout << c;
    }
    cout << "  ║\n╚══════════════════════════════════════════════════╝";

    // 误差演化：每500步
    cout << "\n  Sync error evolution (every 500 steps):\n  ";
    for (size_t i = 0; i < hist.size(); i += 500) {
        cout << scientific << hist[i]*1e6 << "e-6  ";
    }
    cout << fixed << "\n" << endl;

    return 0;
}
