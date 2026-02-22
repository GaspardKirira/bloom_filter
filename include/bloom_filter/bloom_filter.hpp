#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>
#include <functional>
#include <cmath>
#include <stdexcept>
#include <type_traits>

namespace bloom_filter
{

  /**
   * @brief A space-efficient probabilistic membership filter.
   *
   * False positives are possible.
   * False negatives are impossible.
   *
   * Not thread-safe.
   */
  template <typename T>
  class BloomFilter
  {
  public:
    /**
     * @brief Construct a Bloom filter with given bit size and hash count.
     *
     * @param bit_count Number of bits in the filter.
     * @param hash_count Number of hash functions.
     */
    BloomFilter(std::size_t bit_count, std::size_t hash_count)
        : bit_count_(bit_count),
          hash_count_(hash_count),
          bits_((bit_count + 63) / 64, 0)
    {
      if (bit_count == 0 || hash_count == 0)
        throw std::invalid_argument("bit_count and hash_count must be > 0");
    }

    /**
     * @brief Create a Bloom filter optimized for expected insertions and false positive rate.
     *
     * @param expected_elements Expected number of inserted elements.
     * @param false_positive_rate Desired false positive rate (0 < p < 1).
     */
    static BloomFilter optimal(std::size_t expected_elements, double false_positive_rate)
    {
      if (expected_elements == 0)
        throw std::invalid_argument("expected_elements must be > 0");

      if (false_positive_rate <= 0.0 || false_positive_rate >= 1.0)
        throw std::invalid_argument("false_positive_rate must be between 0 and 1");

      const double ln2 = std::log(2.0);
      const std::size_t m =
          static_cast<std::size_t>(
              -(expected_elements * std::log(false_positive_rate)) / (ln2 * ln2));

      const std::size_t k =
          static_cast<std::size_t>(
              (m / static_cast<double>(expected_elements)) * ln2);

      return BloomFilter(m, k > 0 ? k : 1);
    }

    /**
     * @brief Insert an element into the filter.
     */
    void insert(const T &value)
    {
      auto h1 = hash1(value);
      auto h2 = hash2(value);

      for (std::size_t i = 0; i < hash_count_; ++i)
      {
        std::size_t combined =
            (h1 + i * h2) % bit_count_;
        set_bit(combined);
      }
    }

    /**
     * @brief Check whether an element may exist in the filter.
     *
     * @return true if possibly present
     * @return false if definitely not present
     */
    bool contains(const T &value) const
    {
      auto h1 = hash1(value);
      auto h2 = hash2(value);

      for (std::size_t i = 0; i < hash_count_; ++i)
      {
        std::size_t combined =
            (h1 + i * h2) % bit_count_;

        if (!test_bit(combined))
          return false;
      }
      return true;
    }

    /**
     * @brief Remove all elements.
     */
    void clear()
    {
      std::fill(bits_.begin(), bits_.end(), 0);
    }

    /**
     * @return Total number of bits.
     */
    std::size_t bit_count() const noexcept
    {
      return bit_count_;
    }

    /**
     * @return Number of hash functions.
     */
    std::size_t hash_count() const noexcept
    {
      return hash_count_;
    }

  private:
    void set_bit(std::size_t pos)
    {
      bits_[pos / 64] |= (std::uint64_t{1} << (pos % 64));
    }

    bool test_bit(std::size_t pos) const
    {
      return bits_[pos / 64] &
             (std::uint64_t{1} << (pos % 64));
    }

    std::size_t hash1(const T &value) const
    {
      return std::hash<T>{}(value);
    }

    std::size_t hash2(const T &value) const
    {
      std::size_t h = std::hash<T>{}(value);
      return h ^ (h >> 17) ^ 0x9e3779b97f4a7c15ULL;
    }

    std::size_t bit_count_;
    std::size_t hash_count_;
    std::vector<std::uint64_t> bits_;
  };

} // namespace bloom_filter
