#include <iostream>
#include <random>
#include <vector>
#include <map>
#include <fstream>

struct Particle;
int rand(int low, int high);
void write_ppm(const char* filename, const std::vector<int>& data, int width, int height);

const int width = 960;
const int height = 540;

std::mt19937 rng(0);

struct Grid {
    std::vector<int> data;

    Grid(): data(width * height, 10) {}

    int& at(int x, int y) {
        return data[y * width + x];
    }

    void rand_reduce() {
        while (true) {
            int x = rand(0, width);
            int y = rand(0, height);

            int& cell = this->at(x, y);

            if (cell <= 0) {
                continue;
            }

            cell--;
            break;
        }
    }
};

struct Particle {
    int x;
    int y;
    int dest_x;
    int dest_y;

    static Particle spawn() {
        return Particle {
            rand(0, width),
            rand(0, height),
            rand(0, width),
            rand(0, height),
        };
    }

    bool arrived() {
        return x == dest_x && y == dest_y;
    }

    float get_dist() {
        int dx = dest_x - x;
        int dy = dest_y - y;

        return sqrtf(1.0 * dx * dx + dy * dy);
    }

    float get_score(Grid& g, float prev_dist) {
        float dist = get_dist();
        float cost = 1.0 / g.at(x, y);

        return (prev_dist - dist) / cost;
    }

    void step(Grid& g) {
        int dx = dest_x - x;
        int dy = dest_y - y;

        float dist = get_dist();

        Particle x_alt = *this;
        x_alt.x += dx > 0 ? 1 : -1;
        float x_alt_score = x_alt.get_score(g, dist);

        Particle y_alt = *this;
        y_alt.y += dy > 0 ? 1 : -1;
        float y_alt_score = y_alt.get_score(g, dist);

        if (x_alt_score > y_alt_score) {
            *this = x_alt;
        } else {
            *this = y_alt;
        }

        g.at(x, y)++;
        g.rand_reduce();
    }

    void print(std::ostream& os) {
        os << "Particle (" << x << ", " << y << ") -> (" << dest_x << ", " << dest_y << ")" << std::endl;
    }
};

int main() {
    auto g = Grid();

    for (int i = 0; i < 10000; i++) {
        auto p = Particle::spawn();

        while (!p.arrived()) {
            p.step(g);
        }
    }

    write_ppm("output.ppm", g.data, width, height);
}

int rand(int low, int high) {
    std::uniform_int_distribution<> dist(low, high + 1);
    return dist(rng);
}

void write_ppm(const char* filename, const std::vector<int>& data, int width, int height) {
    std::ofstream ppm(filename, std::ios::binary);
    ppm << "P6\n" << width << " " << height << "\n255\n";
    
    for (int val : data) {
        unsigned char c = static_cast<unsigned char>(std::min(val, 255));
        ppm << c << c << c;  // RGB grayscale
    }
    
    ppm.close();
    std::cout << "Image written to " << filename << std::endl;
}
