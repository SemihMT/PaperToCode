#ifndef GRID_HPP
#define GRID_HPP

#include<vector>

template<typename T>
class Grid final
{
  public:
    Grid(int width, int height) : m_width{width}, m_height{height} {
      m_data.resize(m_width * m_height);
    }

    T &At(int x, int y) { return m_data.at(y * m_width + x); }
    const T &At(int x, int y) const { return m_data.at(y * m_width + x); }
    T &At(int idx) { return m_data.at(idx); }
    const T &At(int idx) const { return m_data.at(idx); }
  private:
    int m_width{};
    int m_height{};
    std::vector<T> m_data{};
};

#endif // GRID_HPP
