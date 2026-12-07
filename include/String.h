#pragma once
#include <cstddef>
#include <ostream>

class String
{
private:
    std::size_t m_length;
    char *m_buffer;

public:
    String();
    String(const char *c);
    String(const String &other);
    String(String &&other) noexcept;
    ~String();

    String &operator=(const String &other);
    String &operator=(String &&other) noexcept;
    String &append(const String &other);
    String operator+(const String &other) const;
    String &operator+=(const String &other);
    String substring(std::size_t start, std::size_t count) const;

    const char *c_str() const;
    const char &operator[](std::size_t index) const;

    std::size_t length() const;
    char &operator[](std::size_t index);

    bool empty() const;
    bool operator==(const String &other) const;
    bool operator!=(const String &other) const;

    void clear();
};
std::ostream &operator<<(std::ostream &os,
                         const String &str);
