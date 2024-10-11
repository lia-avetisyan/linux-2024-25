#pragma once
#include <iostream>
#include <iterator>


class FilterIntegerIterator {
private:
    using ptrr = int*;
    using  FuncPtr = bool(*)(int);

    ptrr m_ptr;
    ptrr m_end_ptr;
    FuncPtr m_func;

    void ToValid() {
        while (m_ptr < m_end_ptr && !m_func(*m_ptr)) {
            ++m_ptr;
        }
    }

public:
    FilterIntegerIterator(ptrr ptr, size_t size, FuncPtr func)
        : m_ptr(ptr), m_end_ptr(ptr + size), m_func(func) {
        ToValid();
    }

    int& operator*() const {
        return *m_ptr;
    }
    int* operator->() const {
      return m_ptr;
    }
    FilterIntegerIterator& operator++() {
        ++m_ptr;
        ToValid();
        return *this;
    }

   friend bool operator==(const FilterIntegerIterator& lhs, const FilterIntegerIterator& rhs){
        return lhs.m_ptr == rhs.m_ptr;
    }

    friend bool operator!=(const FilterIntegerIterator& lhs, const FilterIntegerIterator& rhs){
        return !(lhs.m_ptr == rhs.m_ptr);
    }
    FilterIntegerIterator begin() const {
        return *this;
    }
    FilterIntegerIterator end() const {
        return FilterIntegerIterator(m_end_ptr, 0,  m_func);
    }
};
