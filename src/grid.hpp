#ifndef GRID_HPP
#define GRID_HPP

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

template <typename T> class Grid final
{
  public:
    Grid(int width, int height) : m_width{width}, m_height{height}
    {
      if(m_width <= 0 || m_height <= 0)
        throw std::invalid_argument("Grid dimensions must be positive.");
      m_data.resize(m_width * m_height);
    }

    Grid(int width, int height, const T& initialValue)
        : m_width{width}, m_height{height}, m_data(width * height, initialValue)
    {
    }

    // Note: Operator [] (subscript) with multiple arguments is a C++23 feature
    T& operator[](int x, int y) { return m_data[Index(x, y)]; }
    const T& operator[](int x, int y) const { return m_data[Index(x, y)]; }

    T& At(int x, int y) { return m_data[Index(x, y)]; }
    const T& At(int x, int y) const { return m_data[Index(x, y)]; }
    T& At(int idx) { return m_data.at(idx); }
    const T& At(int idx) const { return m_data.at(idx); }

    int Width() const { return m_width; }
    int Height() const { return m_height; }

    bool Contains(int x, int y) const { return x >= 0 && x < m_width && y >= 0 && y < m_height; }
    void Fill(const T& value) { std::fill(m_data.begin(), m_data.end(), value); }

    // Range based for loop support
    auto begin() { return m_data.begin(); }
    auto end() { return m_data.end(); }
    auto begin() const { return m_data.begin(); }
    auto end() const { return m_data.end(); }

  private:
    size_t Index(int x, int y) const
    {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height)
            throw std::out_of_range("Grid index (" + std::to_string(x) + "," + std::to_string(y) +
                                    ") out of range. Max range is (" + std::to_string(m_width - 1) +
                                    "," + std::to_string(m_height - 1) + ").");
        return static_cast<size_t>(y * m_width + x);
    }
  private:
    int m_width{};
    int m_height{};
    std::vector<T> m_data{};
};

#endif // GRID_HPP
