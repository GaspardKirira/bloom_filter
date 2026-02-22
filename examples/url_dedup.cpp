#include <bloom_filter/bloom_filter.hpp>
#include <iostream>
#include <vector>
#include <string>

int main()
{
  auto bf =
      bloom_filter::BloomFilter<std::string>::optimal(
          100000,
          0.01);

  std::vector<std::string> urls =
      {
          "https://example.com",
          "https://vixcpp.com",
          "https://example.com"};

  for (const auto &url : urls)
  {
    if (bf.contains(url))
    {
      std::cout << "Duplicate detected: "
                << url << "\n";
    }
    else
    {
      bf.insert(url);
      std::cout << "Inserted: "
                << url << "\n";
    }
  }

  return 0;
}
