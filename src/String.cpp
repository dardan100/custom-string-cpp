#include "../include/String.h"
#include <iostream>
#include <cstring>
#include <cstdio>
#include <ostream>
#include <algorithm>
#include <stdexcept>

String::String()
    : m_length(0), m_buffer(new char[1])
{
    m_buffer[0] = '\0';
}

String::String(const char *c) : m_length(std::strlen(c)), m_buffer(new char[m_length + 1])
{
    for (std::size_t i = 0; i < m_length; i++)
    {
        m_buffer[i] = c[i];
    }
    m_buffer[m_length] = '\0';
}

String::~String()
{
    delete[] m_buffer;
    std::cout << "Destructor called" << std::endl;
}

std::size_t String::length() const
{
    return m_length;
}

bool String::empty() const
{
    return m_length == 0;
}

const char *String::c_str() const
{
    return m_buffer == nullptr ? "" : m_buffer;
}

void String::clear()
{

    char *newBuffer = new char[1];
    newBuffer[0] = '\0';

    delete[] m_buffer;
    m_buffer = newBuffer;
    m_length = 0;
}

String::String(const String &other) : m_length(other.m_length), m_buffer(new char[m_length + 1])
{
    for (std::size_t i = 0; i < m_length; i++)
    {
        m_buffer[i] = other.m_buffer[i];
    }
    m_buffer[m_length] = '\0';
};

String &String::operator=(const String &other)
{
    if (this != &other)
    {
        char *newBuffer = new char[other.m_length + 1];

        for (std::size_t i = 0; i < other.m_length; i++)
        {
            newBuffer[i] = other.m_buffer[i];
        }
        newBuffer[other.m_length] = '\0';
        delete[] m_buffer;

        m_buffer = newBuffer;
        m_length = other.m_length;
    }

    return *this;
}

String::String(String &&other) noexcept : m_length(other.m_length), m_buffer(other.m_buffer)
{
    other.m_buffer = nullptr;
    other.m_length = 0;
}
String &String::operator=(String &&other) noexcept
{
    if (this != &other)
    {
        delete[] m_buffer;
        this->m_buffer = other.m_buffer;
        this->m_length = other.m_length;
        other.m_buffer = nullptr;
        other.m_length = 0;
    }

    return *this;
}

char &String::operator[](std::size_t index)
{
    if (index >= m_length)
    {
        throw std::out_of_range("Invalid index");
    }
    else
    {
        return m_buffer[index];
    }
}
const char &String::operator[](std::size_t index) const
{
    if (index >= m_length)
    {
        throw std::out_of_range("Invalid index");
    }
    else
    {
        return m_buffer[index];
    }
}

bool String::operator==(const String &other) const
{
    if (m_length != other.m_length)
    {
        return false;
    }

    for (std::size_t i = 0; i < m_length; i++)
    {
        if (m_buffer[i] != other.m_buffer[i])
        {
            return false;
        }
    }

    return true;
}

bool String::operator!=(const String &other) const
{
    return !(*this == other);
}

std::ostream &operator<<(std::ostream &os, const String &s)
{
    os << s.c_str();
    return os;
}

String &String::append(const String &other)
{
    std::size_t appendLength = m_length + other.m_length;

    char *newBuffer = new char[appendLength + 1];

    for (std::size_t i = 0; i < m_length; i++)
    {
        newBuffer[i] = m_buffer[i];
    }

    for (std::size_t i = 0; i < other.m_length; i++)
    {
        newBuffer[m_length + i] = other.m_buffer[i];
    }

    newBuffer[appendLength] = '\0';

    delete[] m_buffer;

    m_buffer = newBuffer;
    m_length = appendLength;

    return *this;
}

String String::operator+(const String &other) const
{
    String result(*this);
    result.append(other);
    return result;
}

String &String::operator+=(const String &other)
{
    return this->append(other);
}

String String::substring(std::size_t start,
                         std::size_t count) const
{
    if (start > m_length)
    {
        throw std::out_of_range("Invalid start index");
    }

    std::size_t available = m_length - start;           // 11-3 = 8
    std::size_t newLength = std::min(count, available); // 4
    String result;
    char *newBuffer = new char[newLength + 1]; // 5

    for (std::size_t i = 0; i < newLength; i++)
    {
        newBuffer[i] = m_buffer[start + i]; //
    }

    newBuffer[newLength] = '\0';

    delete[] result.m_buffer;

    result.m_buffer = newBuffer;
    result.m_length = newLength;

    return result;
}
