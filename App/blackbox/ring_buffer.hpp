#ifndef RING_BUFFER_HPP
#define RING_BUFFER_HPP

#include <stddef.h>

/* Fixed-size history without heap allocation. A push on a full buffer drops the oldest item. */
template <typename T, size_t CAPACITY>
class RingBuffer
{
public:
    void push(const T& item)
    {
        items[(first + count) % CAPACITY] = item;
        if (count < CAPACITY)
        {
            ++count;
        }
        else
        {
            first = (first + 1) % CAPACITY;
        }
    }
    size_t size() const
    {
        return count;
    }
    /* 0 is the oldest item; index must be below size(). */
    const T& at(size_t index) const
    {
        return items[(first + index) % CAPACITY];
    }
    void clear()
    {
        first = 0;
        count = 0;
    }

private:
    T items[CAPACITY] = {};
    size_t first = 0;
    size_t count = 0;
};

#endif
