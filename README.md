# bloom_filter

Space-efficient probabilistic filter for modern C++.

bloom_filter provides fast approximate membership queries with a
configurable false positive rate.

It is header-only, memory-efficient and designed for large-scale systems
where exact sets would be too expensive.

False positives are possible.\
False negatives are impossible.

Perfect for:

-   URL deduplication
-   Cache filtering
-   Database query pre-check
-   Network packet filtering
-   Large-scale membership testing
-   Crawlers and indexing systems

## Why bloom_filter?

A Bloom filter trades a small probability of false positives for
dramatically reduced memory usage.

Compared to `std::unordered_set`, this filter:

-   Uses far less memory
-   Has predictable memory footprint
-   Performs O(k) insert and lookup
-   Avoids dynamic rehashing
-   Is ideal for large datasets

If your use case tolerates rare false positives, a Bloom filter can be
significantly more efficient.

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/bloom_filter
vix deps
```

### Manual

Clone the repository:

``` bash
git clone https://github.com/GaspardKirira/bloom_filter.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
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
}
```

## Optimal Configuration

Instead of manually choosing bit size and hash count, you can derive
optimal parameters automatically.

``` cpp
#include <bloom_filter/bloom_filter.hpp>
#include <iostream>

int main()
{
  auto bf =
    bloom_filter::BloomFilter<std::string>::optimal(
      10000,   // expected elements
      0.01     // desired false positive rate (1%)
    );

  bf.insert("user_123");

  std::cout << "Maybe exists: "
            << bf.contains("user_123") << "\n";

  std::cout << "Bit count: "
            << bf.bit_count() << "\n";

  std::cout << "Hash functions: "
            << bf.hash_count() << "\n";
}
```

## How It Works

The filter:

-   Maintains a bit array
-   Uses double hashing to simulate multiple hash functions
-   Sets multiple bits per inserted element
-   Checks all corresponding bits during lookup

Membership result:

-   If any bit is zero → definitely not present
-   If all bits are one → possibly present

## Features

-   Header-only
-   C++17 compatible
-   Double hashing
-   Configurable size
-   Configurable false positive rate
-   Efficient bit packing with `uint64_t`
-   No dynamic resizing
-   No external dependencies

## API Overview

``` cpp
BloomFilter<T> bf(bit_count, hash_count);

auto bf = BloomFilter<T>::optimal(expected_elements, false_positive_rate);

bf.insert(value);
bf.contains(value);
bf.clear();

bf.bit_count();
bf.hash_count();
```

## False Positive Rate

The false positive probability depends on:

-   Number of inserted elements (n)
-   Bit array size (m)
-   Number of hash functions (k)

The `optimal()` factory calculates:

-   Optimal bit size (m)
-   Optimal number of hashes (k)

Using the standard Bloom filter formula:

m ≈ - (n \* ln(p)) / (ln(2)\^2)

k ≈ (m / n) \* ln(2)

## Performance Notes

-   Insert: O(k)
-   Lookup: O(k)
-   Memory: fixed and predictable
-   No dynamic rehashing
-   No element storage

## Limitations

-   False positives are possible
-   No removal support
-   Not thread-safe
-   Does not shrink

If removal is required, consider a counting Bloom filter.

## Examples

``` bash
vix run examples/basic.cpp
vix run examples/optimal_config.cpp
vix run examples/url_dedup.cpp
vix run examples/large_dataset_sim.cpp
```

## Tests

``` bash
vix build
vix tests
```

## License

MIT License\
Copyright (c) Gaspard Kirira

