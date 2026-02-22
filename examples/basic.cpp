#include <bloom_filter/bloom_filter.hpp>
#include <iostream>
#include <string>

int main()
{
  bloom_filter::BloomFilter<std::string> bf(1024, 3);

  bf.insert("apple");
  bf.insert("banana");

  std::cout << "apple? "
            << bf.contains("apple") << "\n";

  std::cout << "orange? "
            << bf.contains("orange") << "\n";

  return 0;
}
