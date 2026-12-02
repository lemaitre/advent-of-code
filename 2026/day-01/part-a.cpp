#include <chrono>
#include <fstream>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <numeric>

static void solve(std::string_view input)
{
  auto timer = std::chrono::steady_clock::now();

  // Count
  std::unordered_map<std::size_t, std::size_t> parts{};
  while (input.size() > 0)
  {
    auto i = input.find('\n');
    auto part = input.substr(0, i);
    part = part.substr(part.find_first_not_of(" "));
    part = part.substr(0, part.find_first_of(" "));

    std::size_t part_id = 0;
    std::from_chars(part.begin(), part.end(), part_id);
    parts[part_id]++;

    input = input.substr(i).substr(1);
  }

  // Sort
  std::vector<std::tuple<std::size_t, std::size_t>> sorted_parts;
  sorted_parts.reserve(parts.size());
  for (auto &&[id, count] : parts)
  {
    sorted_parts.push_back(std::make_tuple(id, count));
  }
  std::sort(sorted_parts.begin(), sorted_parts.end(), [](auto a, auto b)
            { return std::get<1>(a) > std::get<1>(b); });

  auto product = std::accumulate(sorted_parts.begin(), sorted_parts.begin() + 3, 1, [](std::size_t a, auto b)
                                 { return a * std::get<0>(b); });

  auto elapsed = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - timer);
  std::println("Part A ({:.3f}ms):\n{}", elapsed.count(), product);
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
