#include <chrono>
#include <fstream>
#include <print>
#include <sstream>
#include <string>
#include <ranges>

#define PATTERN "roygbv"

constexpr std::string_view pattern = PATTERN PATTERN;
constexpr std::size_t pattern_size = pattern.size() / 2;

static void solve(std::string_view input)
{
  auto timer = std::chrono::steady_clock::now();
  std::size_t pos = 0;
  std::size_t moved = 0;
  for (auto c : input)
  {
    std::size_t found = pattern.find(c, pos + 1);
    moved += found - pos;
    pos = found % pattern_size;
  }
  auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - timer);
  std::println("Part A ({:.3f}ms):\n{}", elapsed.count(), moved);
}

int main(int argc, char *argv[])
{
  const char *filename = argc > 1 ? argv[1] : "input.txt";
  std::ifstream file(filename);
  if (!file)
  {
    std::println(stderr, "Could not read input file {}", filename);
    return 1;
  }
  std::stringstream content;
  content << file.rdbuf();

  for (auto line : std::views::split(std::string_view(content.str()), '\n'))
  {
    if (line.empty())
    {
      continue;
    }
    solve(std::string_view(line));
  }
}
