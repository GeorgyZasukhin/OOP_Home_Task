#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T>
class Catalog
{
    static_assert(std::is_copy_constructible_v<T>
                      || std::is_move_constructible_v<T>,
                  "Catalog<T>: T must be copy-constructible or move-constructible");

public:
    using value_type = T;
    using iterator = T*;
    using const_iterator = const T*;

    Catalog() noexcept = default;

    ~Catalog()
    {
        release();
    }

    Catalog(const Catalog& other) : capacity_(other.capacity_)
    {
        static_assert(std::is_copy_constructible_v<T>,
                      "Copying Catalog<T> requires copy-constructible T");
        if (capacity_ == 0)
        {
            return;
        }

        data_ = std::allocator<T>{}.allocate(capacity_);
        try
        {
            for (; size_ < other.size_; ++size_)
            {
                construct(data_ + size_, other.begin()[size_]);
            }
        }
        catch (...)
        {
            release();
            throw;
        }
    }

    Catalog& operator=(const Catalog& other)
    {
        if (this != &other)
        {
            Catalog copy(other);
            swap(copy);
        }
        return *this;
    }

    Catalog(Catalog&& other) noexcept
        : data_(std::exchange(other.data_, nullptr)),
          size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0))
    {
    }

    Catalog& operator=(Catalog&& other) noexcept
    {
        if (this != &other)
        {
            release();
            data_ = std::exchange(other.data_, nullptr);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    void add(const T& value)
    {
        append(value);
    }

    void add(T&& value)
    {
        append(std::move_if_noexcept(value));
    }

    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

    T& at(std::size_t index)
    {
        checkIndex(index);
        return data_[index];
    }

    const T& at(std::size_t index) const
    {
        checkIndex(index);
        return data_[index];
    }

    iterator begin() noexcept { return data_; }
    const_iterator begin() const noexcept { return data_; }
    iterator end() noexcept { return size_ == 0 ? data_ : data_ + size_; }
    const_iterator end() const noexcept
    {
        return size_ == 0 ? data_ : data_ + size_;
    }

    void clear() noexcept
    {
        std::destroy_n(data_, size_);
        size_ = 0;
    }

private:
    // Створено рівно size_ об’єктів, запас пам’яті задає capacity_.
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    template <typename U>
    static void construct(T* location, U&& value)
    {
        ::new (static_cast<void*>(location)) T(std::forward<U>(value));
    }

    void checkIndex(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Catalog index out of range");
        }
    }

    void release() noexcept
    {
        clear();
        if (data_)
        {
            std::allocator<T>{}.deallocate(data_, capacity_);
        }
        data_ = nullptr;
        capacity_ = 0;
    }

    void swap(Catalog& other) noexcept
    {
        using std::swap;
        swap(data_, other.data_);
        swap(size_, other.size_);
        swap(capacity_, other.capacity_);
    }

    std::size_t nextCapacity() const
    {
        const std::allocator<T> allocator;
        const auto max =
            std::allocator_traits<std::allocator<T>>::max_size(allocator);
        if (capacity_ == max)
        {
            throw std::length_error("Catalog capacity limit reached");
        }
        if (capacity_ == 0)
        {
            return max < 4 ? max : 4;
        }
        return capacity_ > max / 2 ? max : capacity_ * 2;
    }

    template <typename U>
    void append(U&& value)
    {
        if (size_ < capacity_)
        {
            construct(data_ + size_, std::forward<U>(value));
            ++size_;
            return;
        }

        const auto newCapacity = nextCapacity();
        T* newData = std::allocator<T>{}.allocate(newCapacity);
        std::size_t transferred = 0;
        bool appended = false;
        try
        {
            // Аргумент може посилатися на елемент у поточному буфері.
            construct(newData + size_, std::forward<U>(value));
            appended = true;
            // За можливості копіюємо, якщо переміщення може кинути.
            for (; transferred < size_; ++transferred)
            {
                construct(newData + transferred,
                          std::move_if_noexcept(data_[transferred]));
            }
        }
        catch (...)
        {
            std::destroy_n(newData, transferred);
            if (appended)
            {
                std::destroy_at(newData + size_);
            }
            std::allocator<T>{}.deallocate(newData, newCapacity);
            throw;
        }

        const auto newSize = size_ + 1;
        release();
        data_ = newData;
        size_ = newSize;
        capacity_ = newCapacity;
    }
};
