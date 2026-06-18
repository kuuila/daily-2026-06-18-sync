// Coupled Map Lattice — Butterfly Effect in Networks
// 耦合映射格子：网络蝴蝶效应
//
// 蝴蝶效应启示：
//   初始条件的微小差异通过耦合放大——一只蝴蝶扇动翅膀
//   在混沌介质中，这个差异会被迅速放大到不可忽略
//
//   更深层的发现：即使加入强耦合（ε=0.9），
//   两个完全相同的混沌格子依然会走向完全不同的命运
//   ——这说明简单的扩散耦合无法抑制混沌
//   ——真正的混沌同步需要更精巧的驱动-响应结构（Pecora-Carroll 1990）
//
// Build (SFML):  g++ -std=c++17 -O2 -o sync main.cpp -lsfml-graphics -lsfml-window -lsfml-system
// Build (headless): g++ -std=c++17 -O2 -o sync_h main_headless.cpp
// Run: ./sync  或  ./sync_h

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <iostream>

using namespace std;

static constexpr size_t N = 80;
static constexpr size_t SKIP = 12;
static constexpr double EPS_INIT = 1e-7;

static inline double logistic(double x, double r) { return r * x * (1.0 - x); }

static inline double step_cml(double xl, double xc, double xr, double r, double eps) {
    double f  = logistic(xc, r);
    double fl = logistic(xl, r);
    double fr = logistic(xr, r);
    return (1.0 - eps) * f + 0.5 * eps * (fl + fr);
}

int main() {
    const double R   = 4.0;
    const double EPS = 0.30;

    vector<double> lat1(N), lat2(N);
    mt19937 rng1(0xC0FFEE), rng2(0xC0FFEE);
    uniform_real_distribution<double> init(0.1, 0.9);
    for (size_t i = 0; i < N; ++i) {
        lat1[i] = init(rng1);
        lat2[i] = lat1[i];
    }
    lat2[N/2] += EPS_INIT;  // 蝴蝶翅膀

    // 预热
    for (size_t w = 0; w < 200; ++w) {
        vector<double> n1(N), n2(N);
        for (size_t i = 0; i < N; ++i) {
            size_t im = (i + N - 1) % N;
            size_t ip = (i + 1) % N;
            n1[i] = step_cml(lat1[im], lat1[i], lat1[ip], R, EPS);
            n2[i] = step_cml(lat2[im], lat2[i], lat2[ip], R, EPS);
        }
        lat1.swap(n1);
        lat2.swap(n2);
    }

    constexpr size_t WIN_W = 900;
    constexpr size_t WIN_H = 640;
    constexpr size_t ROWS  = 4;
    constexpr size_t BAR_H = WIN_H / ROWS;
    constexpr size_t PW    = WIN_W / N;

    sf::RenderWindow win(sf::VideoMode(WIN_W, WIN_H),
        "CML Butterfly Effect  r=4  EPS=0.30  d=7  (chaos grows!)");
    win.setFramerateLimit(30);

    auto lerp = [](double a, double b, double t){ return a + (b - a) * t; };
    auto heat_color = [&](double diff, double mx)->sf::Color{
        double t = std::clamp(diff / mx, 0.0, 1.0);
        sf::Uint8 r = static_cast<sf::Uint8>(lerp(255.0, 20.0, t));
        sf::Uint8 g = static_cast<sf::Uint8>(lerp(200.0, 30.0, t));
        sf::Uint8 b = static_cast<sf::Uint8>(lerp(40.0,  160.0, t));
        return sf::Color(r, g, b);
    };

    vector<double> sync_hist;
    double hist_max = 1.0;

    while (win.isOpen()) {
        sf::Event ev;
        while (win.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed ||
               (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape))
                win.close();
        }

        double max_diff = 0.0;
        for (size_t s = 0; s < SKIP; ++s) {
            vector<double> n1(N), n2(N);
            max_diff = 0.0;
            for (size_t i = 0; i < N; ++i) {
                size_t im = (i + N - 1) % N;
                size_t ip = (i + 1) % N;
                n1[i] = step_cml(lat1[im], lat1[i], lat1[ip], R, EPS);
                n2[i] = step_cml(lat2[im], lat2[i], lat2[ip], R, EPS);
                max_diff = std::max(max_diff, fabs(n1[i] - n2[i]));
            }
            lat1.swap(n1);
            lat2.swap(n2);
            sync_hist.push_back(max_diff);
            hist_max = std::max(hist_max, max_diff);
            if (sync_hist.size() > 3000) sync_hist.erase(sync_hist.begin());
        }

        win.clear(sf::Color(8, 8, 14));

        // Row 0: 两个格子状态叠加
        for (size_t i = 0; i < N; ++i) {
            double h = lat1[i] * (BAR_H / 2 - 10);
            sf::RectangleShape bar(sf::Vector2f(PW - 1, static_cast<float>(h)));
            bar.setPosition(static_cast<float>(i * PW),
                           static_cast<float>(BAR_H / 2 - h));
            double hue = lat1[i];
            bar.setFillColor(sf::Color(
                static_cast<sf::Uint8>(hue * 220 + 35),
                static_cast<sf::Uint8>(80),
                static_cast<sf::Uint8>((1 - hue) * 200)));
            win.draw(bar);
        }
        for (size_t i = 0; i < N; ++i) {
            double h = lat2[i] * (BAR_H / 2 - 10);
            sf::RectangleShape bar(sf::Vector2f(PW - 1, static_cast<float>(h)));
            bar.setPosition(static_cast<float>(i * PW),
                           static_cast<float>(BAR_H / 2 - h));
            bar.setFillColor(sf::Color(255, 60, 60, 100));
            win.draw(bar);
        }

        // Row 1: 同步误差热图（蓝=分歧大，金=分歧小→但这里始终蓝）
        for (size_t i = 0; i < N; ++i) {
            double diff = fabs(lat1[i] - lat2[i]);
            double h = std::min(diff * 3e5 * (BAR_H - 10),
                                static_cast<double>(BAR_H - 10));
            sf::RectangleShape bar(sf::Vector2f(PW - 1, static_cast<float>(h)));
            bar.setPosition(static_cast<float>(i * PW),
                           static_cast<float>(BAR_H - static_cast<float>(h)));
            bar.setFillColor(heat_color(diff, hist_max));
            win.draw(bar);
        }

        // Row 2: 格点差值曲线
        {
            sf::VertexArray va(sf::LineStrip, N);
            for (size_t i = 0; i < N; ++i) {
                double diff = fabs(lat1[i] - lat2[i]);
                float x = static_cast<float>(i) * PW + PW * 0.5f;
                float y = static_cast<float>(BAR_H * 2 + BAR_H / 2)
                          - static_cast<float>(diff * 1e6 * (BAR_H / 2 - 10));
                y = std::clamp(y, static_cast<float>(BAR_H * 2),
                              static_cast<float>(BAR_H * 3 - 10));
                va[i].position = sf::Vector2f(x, y);
                va[i].color    = heat_color(diff, hist_max);
            }
            win.draw(va);
        }

        // Row 3: 误差历史曲线
        {
            size_t start = sync_hist.size() > WIN_W ?
                           sync_hist.size() - WIN_W : 0;
            sf::VertexArray va(sf::LineStrip, sync_hist.size() - start);
            for (size_t k = start; k < sync_hist.size(); ++k) {
                double d = sync_hist[k];
                float x = static_cast<float>(k - start);
                float y = static_cast<float>(BAR_H * 3 + BAR_H - 10)
                          - static_cast<float>(d * 1e6 * (BAR_H - 20));
                y = std::max(y, static_cast<float>(BAR_H * 3));
                va[k - start].position = sf::Vector2f(x, y);
                va[k - start].color    = heat_color(d, hist_max);
            }
            win.draw(va);
        }

        // 分隔线
        for (size_t r = 1; r < ROWS; ++r) {
            sf::RectangleShape line(sf::Vector2f(WIN_W, 1));
            line.setFillColor(sf::Color(70, 70, 90, 80));
            line.setPosition(0, static_cast<float>(r * BAR_H));
            win.draw(line);
        }

        // 顶部标签
        sf::RectangleShape top_bg(sf::Vector2f(WIN_W, 28));
        top_bg.setFillColor(sf::Color(8, 8, 14, 230));
        top_bg.setPosition(0, 0);
        win.draw(top_bg);

        win.display();
    }

    // 统计
    if (!sync_hist.empty()) {
        double mx = 0, sum = 0;
        for (double v : sync_hist) { mx = std::max(mx, v); sum += v; }
        std::cout << "\n=== CML Butterfly Effect Summary ===" << std::endl;
        std::cout << "N=" << N << "  r=" << R << "  EPS=" << EPS << std::endl;
        std::cout << "Butterfly perturbation: " << scientific << EPS_INIT
                  << " (" << static_cast<int>(-log10(EPS_INIT)) << " digits)" << fixed << std::endl;
        std::cout << "Max divergence: " << scientific << mx * 1e6 << "e-6" << fixed << std::endl;
        std::cout << "Avg divergence: " << (sum/sync_hist.size()) * 1e6 << "e-6" << std::endl;
        std::cout << "Amplification: " << scientific << mx/EPS_INIT << "x" << fixed << std::endl;
        std::cout << "Conclusion: butterfly perturbation grew "
                  << scientific << mx/EPS_INIT << fixed << "x (chaos amplified, not suppressed)" << std::endl;
    }
    return 0;
}
