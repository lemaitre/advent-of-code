#include <array>
#include <chrono>
#include <cstddef>
#include <fstream>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>

#define PATTERN "roygbv"

constexpr std::string_view pattern2 = PATTERN PATTERN;
constexpr std::size_t pattern_size = pattern2.size() / 2;
constexpr std::string_view pattern = pattern2.substr(0, pattern_size);

static void solve(std::string_view input)
{
  auto timer = std::chrono::steady_clock::now();

  std::array<unsigned, 256> counts{};
  for (auto c : input)
  {
    counts[static_cast<unsigned char>(c)]++;
  }

  std::size_t moved = 0;
  for (auto c : pattern)
  {
    moved += pattern_size * counts[c];
  }

  // Each transition to the next letter is one shorter than the whole pattern.
  // If the last letters that are visited are empty, we don't jump to thme at all.
  std::size_t skipped = pattern_size;
  for (auto c : pattern2.substr(1, pattern_size))
  {
    skipped -= 1;
    if (counts[c] != 0)
    {
      break;
    }
  }

  moved -= skipped;

  auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - timer);
  std::println("Part B ({:.3f}ms):\n{}", elapsed.count(), moved);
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
