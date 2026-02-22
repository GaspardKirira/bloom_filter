#include <bloom_filter/bloom_filter.hpp>
#include <iostream>
#include <string>

int main()
{
  constexpr std::size_t N = 50000;

  auto bf =
      bloom_filter::BloomFilter<std::size_t>::optimal(
          N,
          0.01);

  for (std::size_t i = 0; i < N; ++i)
    bf.insert(i);

  std::size_t false_positives = 0;

  for (std::size_t i = N; i < 2 * N; ++i)
  {
    if (bf.contains(i))
      ++false_positives;
  }

  std::cout << "False positives: "
            << false_positives << "\n";

  return 0;
}
