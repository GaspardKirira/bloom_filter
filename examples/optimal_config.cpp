#include <bloom_filter/bloom_filter.hpp>
#include <iostream>
#include <string>

int main()
{
  auto bf =
      bloom_filter::BloomFilter<std::string>::optimal(
          10000, // expected elements
          0.01   // 1% false positive rate
      );

  bf.insert("user_123");
  bf.insert("user_456");

  std::cout << "user_123? "
            << bf.contains("user_123") << "\n";

  std::cout << "Filter bits: "
            << bf.bit_count() << "\n";

  std::cout << "Hash functions: "
            << bf.hash_count() << "\n";

  return 0;
}
