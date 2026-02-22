#include <bloom_filter/bloom_filter.hpp>
#include <cassert>
#include <string>

int main()
{
  bloom_filter::BloomFilter<std::string> bf =
      bloom_filter::BloomFilter<std::string>::optimal(1000, 0.01);

  bf.insert("hello");
  bf.insert("world");

  assert(bf.contains("hello"));
  assert(bf.contains("world"));

  // Should almost certainly be false
  assert(!bf.contains("nonexistent"));

  return 0;
}
