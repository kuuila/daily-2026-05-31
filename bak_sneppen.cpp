/**
 * Bak-Sneppen Model: Self-Organized Criticality in Evolution
 * 
 * 科学背景:
 * - Bak-Sneppen (1993) 演化临界模型
 * - 一粒沙的灭绝能摧毁整个生态系统
 * - 自组织临界性 (SOC) 的经典案例
 * 
 * 编译: g++ -std=c++17 -O2 -o bak-sneppen bak_sneppen.cpp -lsfml-graphics -lsfml-window -lsfml-system
 */

#include <SFML/Graphics.hpp>
#include <vector>
#include <algorithm>
#include <random>
#include <cmath>
#include <map>
#include <iostream>
#include <sstream>

// 窗口尺寸
const int WIDTH = 1200;
const int HEIGHT = 800;

// 物种数量
const int N = 200;

// 临界阈值 (理论值 ≈ 0.03302)
const double THRESHOLD = 0.03302;

// 物种颜色
sf::Color fitnessColor(double f) {
    if (f < 0.33) {
        return sf::Color(255, 51 + int(204 * f / 0.33), 51);
    } else if (f < 0.66) {
        return sf::Color(255 - int(255 * (f - 0.33) / 0.33), 204, 51);
    } else {
        return sf::Color(51, 255, 102);
    }
}

int main() {
    // 创建窗口
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Bak-Sneppen Model: Self-Organized Criticality", sf::Style::Close);
    window.setFramerateLimit(60);

    // 字体
    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf")) {
        if (!font.loadFromFile("/usr/share/fonts/TTF/DejaVuSansMono.ttf")) {
            std::cerr << "Font not found, using default" << std::endl;
        }
    }

    // 初始化随机数生成器
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    // 物种链
    std::vector<double> fitness(N);
    std::vector<double> next_fitness(N);

    // 统计数据
    std::map<int, int> avalanche_histogram;  // avalanche size -> count
    long long total_avalanches = 0;
    int largest_avalanche = 0;
    int current_avalanche_size = 0;
    bool in_avalanche = false;

    // 模拟状态
    bool paused = false;
    bool show_histogram = true;
    int speed = 1;  // 每帧迭代次数
    long long iteration = 0;

    // 物种链可视化的点
    std::vector<sf::CircleShape> species_dots(N);

    auto init_species = [&]() {
        for (int i = 0; i < N; i++) {
            fitness[i] = dis(gen);
        }
        iteration = 0;
        total_avalanches = 0;
        largest_avalanche = 0;
        current_avalanche_size = 0;
        in_avalanche = false;
        avalanche_histogram.clear();
    };

    auto reset_simulation = [&]() {
        init_species();
    };

    init_species();

    // 计算平均适应度
    auto avg_fitness = [&]() {
        double sum = 0;
        for (double f : fitness) sum += f;
        return sum / N;
    };

    // 找最小适应度
    auto find_min = [&]() {
        int min_idx = 0;
        double min_val = fitness[0];
        for (int i = 1; i < N; i++) {
            if (fitness[i] < min_val) {
                min_val = fitness[i];
                min_idx = i;
            }
        }
        return std::make_pair(min_idx, min_val);
    };

    // 更新物种链可视化
    auto update_visuals = [&]() {
        float chain_y = HEIGHT * 0.35f;
        float start_x = 60.f;
        float spacing = (WIDTH - 120.f) / (N - 1);
        float dot_radius = std::max(3.f, std::min(8.f, spacing * 0.4f));

        for (int i = 0; i < N; i++) {
            species_dots[i].setRadius(dot_radius);
            species_dots[i].setFillColor(fitnessColor(fitness[i]));
            species_dots[i].setOrigin(dot_radius, dot_radius);
            species_dots[i].setPosition(start_x + i * spacing, chain_y);

            // 最低适应度物种发光效果
            if (fitness[i] < THRESHOLD) {
                species_dots[i].setOutlineThickness(2.f);
                species_dots[i].setOutlineColor(sf::Color::White);
            } else {
                species_dots[i].setOutlineThickness(0.f);
            }
        }
    };

    // 主循环
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Space:
                        paused = !paused;
                        break;
                    case sf::Keyboard::R:
                        reset_simulation();
                        break;
                    case sf::Keyboard::Add:
                    case sf::Keyboard::Equal:
                        speed = std::min(speed * 2, 64);
                        break;
                    case sf::Keyboard::Subtract:
                        speed = std::max(speed / 2, 1);
                        break;
                    case sf::Keyboard::H:
                        show_histogram = !show_histogram;
                        break;
                    default:
                        break;
                }
            }
        }

        // 模拟步骤
        if (!paused) {
            for (int s = 0; s < speed; s++) {
                iteration++;

                // 找最低适应度物种
                auto [min_idx, min_val] = find_min();

                // 判断是否开始雪崩
                if (min_val < THRESHOLD && !in_avalanche) {
                    in_avalanche = true;
                    current_avalanche_size = 0;
                }

                // 替换最低适应度物种
                fitness[min_idx] = dis(gen);
                current_avalanche_size++;

                // 扰动邻居
                int left = (min_idx - 1 + N) % N;
                int right = (min_idx + 1) % N;
                if (dis(gen) < 0.5) fitness[left] = dis(gen);
                if (dis(gen) < 0.5) fitness[right] = dis(gen);

                // 检查雪崩是否结束
                if (in_avalanche) {
                    auto [new_min_idx, new_min_val] = find_min();
                    if (new_min_val >= THRESHOLD) {
                        // 雪崩结束
                        in_avalanche = false;
                        total_avalanches++;
                        if (current_avalanche_size > largest_avalanche) {
                            largest_avalanche = current_avalanche_size;
                        }
                        // 记录到直方图
                        avalanche_histogram[current_avalanche_size]++;
                    }
                }
            }
        }

        // 更新可视化
        update_visuals();

        // 渲染
        window.clear(sf::Color(10, 15, 10));

        // === 标题 ===
        sf::Text title("Bak-Sneppen Model: Self-Organized Criticality", font, 20);
        title.setFillColor(sf::Color(0, 255, 102));
        title.setPosition(20, 15);
        window.draw(title);

        // === 物种链 ===
        sf::Text chain_label("Species Chain (N=" + std::to_string(N) + ")", font, 14);
        chain_label.setFillColor(sf::Color(150, 150, 150));
        chain_label.setPosition(60, HEIGHT * 0.35f - 35);
        window.draw(chain_label);

        // 阈值线
        sf::RectangleShape threshold_line(sf::Vector2f(WIDTH - 120.f, 1.f));
        threshold_line.setFillColor(sf::Color(100, 100, 100, 100));
        threshold_line.setPosition(60.f, HEIGHT * 0.35f + 15);
        window.draw(threshold_line);

        // 物种点
        for (int i = 0; i < N; i++) {
            window.draw(species_dots[i]);
        }

        // 雪崩高亮闪烁
        if (in_avalanche && current_avalanche_size > 0) {
            sf::CircleShape flash(20.f);
            flash.setFillColor(sf::Color(255, 255, 255, 50));
            auto [min_idx, _] = find_min();
            flash.setOrigin(20.f, 20.f);
            float spacing = (WIDTH - 120.f) / (N - 1);
            flash.setPosition(60.f + min_idx * spacing, HEIGHT * 0.35f);
            window.draw(flash);
        }

        // === 统计面板 ===
        float stats_y = HEIGHT * 0.55f;
        sf::Text stats_title("Statistics", font, 16);
        stats_title.setFillColor(sf::Color(0, 255, 102));
        stats_title.setPosition(60, stats_y);
        window.draw(stats_title);

        std::ostringstream oss;
        oss << "Iteration: " << iteration
            << "  |  Avg Fitness: " << (int)(avg_fitness() * 1000) / 10.0 << "%"
            << "  |  Threshold: " << (int)(THRESHOLD * 1000) / 10.0 << "%"
            << "  |  Speed: " << speed << "x";
        sf::Text iter_text(oss.str(), font, 14);
        iter_text.setFillColor(sf::Color(150, 255, 150));
        iter_text.setPosition(60, stats_y + 25);
        window.draw(iter_text);

        oss.str("");
        oss << "Total Avalanches: " << total_avalanches
            << "  |  Largest: " << largest_avalanche
            << "  |  Current: " << (in_avalanche ? current_avalanche_size : 0);
        sf::Text avalanche_text(oss.str(), font, 14);
        avalanche_text.setFillColor(sf::Color(150, 255, 150));
        avalanche_text.setPosition(60, stats_y + 45);
        window.draw(avalanche_text);

        // === 直方图 (Log-Log) ===
        if (show_histogram && !avalanche_histogram.empty()) {
            float hist_y = HEIGHT * 0.75f;
            sf::Text hist_label("Avalanche Size Distribution (Log-Log)", font, 16);
            hist_label.setFillColor(sf::Color(0, 255, 102));
            hist_label.setPosition(60, hist_y - 25);
            window.draw(hist_label);

            // 找最大值
            int max_count = 0;
            for (auto &p : avalanche_histogram) {
                if (p.second > max_count) max_count = p.second;
            }

            // 绘制直方图
            float hist_width = WIDTH - 500.f;
            float hist_height = 120.f;
            float bar_width = std::max(2.f, hist_width / avalanche_histogram.size());

            int idx = 0;
            for (auto &p : avalanche_histogram) {
                int size = p.first;
                int count = p.second;
                float x = 60.f + idx * bar_width;
                float h = (count > 0 && max_count > 0) ? (std::log(count + 1) / std::log(max_count + 1)) * hist_height : 0;

                sf::RectangleShape bar(sf::Vector2f(bar_width - 1, h));
                bar.setPosition(x, hist_y + hist_height - h);
                bar.setFillColor(sf::Color(0, 180, 80, 200));
                window.draw(bar);

                idx++;
            }

            // X轴标签
            sf::Text x_label("Avalanche Size (log scale)", font, 12);
            x_label.setFillColor(sf::Color(100, 100, 100));
            x_label.setPosition(60, hist_y + hist_height + 5);
            window.draw(x_label);

            sf::Text y_label("log(Count)", font, 12);
            y_label.setFillColor(sf::Color(100, 100, 100));
            y_label.setPosition(20, hist_y + hist_height / 2);
            window.draw(y_label);
        }

        // === 控制提示 ===
        std::ostringstream ctrl;
        ctrl << "[SPACE] " << (paused ? "Resume" : "Pause")
             << "  [R] Reset  [+/-] Speed  [H] Histogram";
        sf::Text controls(ctrl.str(), font, 14);
        controls.setFillColor(sf::Color(80, 80, 80));
        controls.setPosition(60, HEIGHT - 35);
        window.draw(controls);

        // 暂停提示
        if (paused) {
            sf::RectangleShape overlay(sf::Vector2f(200, 40));
            overlay.setFillColor(sf::Color(0, 0, 0, 180));
            overlay.setPosition(WIDTH / 2 - 100, 60);
            window.draw(overlay);

            sf::Text pause_text("PAUSED", font, 24);
            pause_text.setFillColor(sf::Color(255, 200, 0));
            pause_text.setPosition(WIDTH / 2 - 50, 65);
            window.draw(pause_text);
        }

        window.display();
    }

    return 0;
}