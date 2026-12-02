#include <chrono>
#include <fstream>
#include <print>
#include <sstream>
#include <string>

static void solve(std::string_view input)
{
  auto timer = std::chrono::steady_clock::now();
  auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - timer);
  std::println("Part B ({:.3f}ms):\n{}", elapsed.count(), input);
}

int main(int argc, char* argv[]) {
  const char* filename = argc > 1 ? argv[1] : "input.txt";
  std::ifstream file(filename);
  if (!file) {
    std::println(stderr, "Could not read input file {}", filename);
    return 1;
  }
  std::stringstream content;
  content << file.rdbuf();
  solve(content.str());
}
