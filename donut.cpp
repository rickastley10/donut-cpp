#include <iostream>
#include <cmath>
#include <cstring>
#include <thread>
#include <chrono>
#include <vector>
#include <string>

#ifdef _WIN32
#include <windows.h>
#define CLEAR "cls"
#else
#define CLEAR "clear"
#include <unistd.h>
#endif

class DonutRenderer {
private:
    static constexpr int WIDTH = 80;
    static constexpr int HEIGHT = 22;
    static constexpr int BUFFER_SIZE = WIDTH * HEIGHT;
    static constexpr double PI = 3.14159265358979323846;
    
    std::string chars = ".,-~:;=!*#$@";
    std::vector<char> output;
    std::vector<double> zbuffer;
    double A = 0.0, B = 0.0;
    
public:
    DonutRenderer() : output(BUFFER_SIZE, ' '), zbuffer(BUFFER_SIZE, 0.0) {}
    
    void clearScreen() {
        system(CLEAR);
    }
    
    void renderFrame() {
        // Clear buffers
        std::fill(output.begin(), output.end(), ' ');
        std::fill(zbuffer.begin(), zbuffer.end(), 0.0);
        
        // Render donut
        for (int j = 0; j < 628; j += 7) {  // theta
            for (int i = 0; i < 628; i += 2) {  // phi
                double c = sin(i * 0.01);
                double d = cos(j * 0.01);
                double e = sin(A);
                double f = sin(j * 0.01);
                double g = cos(A);
                double h = d + 2;
                double D = 1.0 / (c * h * e + f * g + 5);
                double l = cos(i * 0.01);
                double m = cos(B);
                double n = sin(B);
                double t = c * h * g - f * e;
                
                int x = static_cast<int>(40 + 30 * D * (l * h * m - t * n));
                int y = static_cast<int>(12 + 15 * D * (l * h * n + t * m));
                int o = x + WIDTH * y;
                
                int N = static_cast<int>(8 * ((f * e - c * d * g) * m - c * d * e - f * g - l * d * n));
                
                if (y > 0 && y < HEIGHT && x > 0 && x < WIDTH && D > zbuffer[o]) {
                    zbuffer[o] = D;
                    int char_idx = (N >= 0 && N < static_cast<int>(chars.length())) ? N : 0;
                    output[o] = chars[char_idx];
                }
            }
        }
        
        // Display frame
        clearScreen();
        for (int y = 0; y < HEIGHT; ++y) {
            int offset = y * WIDTH;
            for (int x = 0; x < WIDTH; ++x) {
                std::cout << output[offset + x];
            }
            std::cout << '\n';
        }
        
        // Update angles
        A += 0.04;
        B += 0.02;
    }
    
    void run() {
        while (true) {
            renderFrame();
            std::this_thread::sleep_for(std::chrono::milliseconds(30));
        }
    }
};

int main() {
    DonutRenderer renderer;
    renderer.run();
    
    return 0;
}