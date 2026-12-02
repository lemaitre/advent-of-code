#include <chrono>
#include <fstream>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <numeric>
#include <ranges>
#include <algorithm>

static void solve(std::string_view input)
{
  auto timer = std::chrono::steady_clock::now();

  // Count
  std::unordered_map<std::size_t, std::size_t> parts{};
  for (auto range : std::views::split(input, '\n'))
  {
    std::string_view part(range);
    auto start = part.find_first_not_of(" ");
    if (start == std::string_view::npos)
    {
      continue;
    }
    part.remove_prefix(start);

    std::size_t part_id = 0;
    auto [ptr, ec] = std::from_chars(part.begin(), part.end(), part_id);
    if (ec != std::errc{})
    {
      throw std::runtime_error(std::format("bad line: '{}'", part));
    }
    parts[part_id]++;
  }

  // Sort
  using Entry = std::pair<std::size_t, std::size_t>;
  std::vector<Entry> sorted_parts(parts.begin(), parts.end());
  if (sorted_parts.size() < 3)
  {
    throw std::runtime_error("fewer than 3 distinct ids");
  }
  std::ranges::partial_sort(sorted_parts, sorted_parts.begin() + 3, std::less{}, &Entry::second);

  auto product = std::accumulate(sorted_parts.begin(), sorted_parts.begin() + 3, std::size_t{1}, [](auto a, auto b)
                                 { return a * b.first; });

  auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - timer);
  std::println("Part B ({:.3f}ms):\n{}", elapsed.count(), product);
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
  solve(content.str());
}
