#ifndef CUSTOM_ALLOCATOR_V1_HPP
#define CUSTOM_ALLOCATOR_V1_HPP

#include <cstddef>
#include <stdexcept>
#include <type_traits>

/**
 * @brief Аллокатор с фиксированным размером пула.
 *
 * Выделяет память один раз при первом вызове allocate(). Освобождение отдельных элементов не поддерживается — вся
 * память освобождается в деструкторе. При превышении лимита выбрасывает std::bad_alloc.
 *
 */

template <typename T, std::size_t MaxElements = 10> class CustomAllocator_v1
{
  public:
    using value_type = T;

    template <typename U> struct rebind
    {
        using other = CustomAllocator_v1<U, MaxElements>;
    };

    CustomAllocator_v1() noexcept : pointer_(nullptr), used_(0)
    {
    }

    template <typename U>
    CustomAllocator_v1(const CustomAllocator_v1<U, MaxElements> &) noexcept : pointer_(nullptr), used_(0)
    {
    }

    T *allocate(std::size_t n)
    {
        if (pointer_ == nullptr)
        {
            pointer_ = static_cast<T *>(::operator new(MaxElements * sizeof(T)));
            used_ = 0;
        }

        if (used_ + n > MaxElements)
            throw std::bad_alloc();

        T *result = pointer_ + used_;
        used_ += n;
        return result;
    }

    void deallocate(T *, std::size_t) noexcept
    {
    }

    ~CustomAllocator_v1()
    {
        if (pointer_ != nullptr)
        {
            ::operator delete(pointer_);
            pointer_ = nullptr;
        }
    }

  private:
    T *pointer_;
    std::size_t used_;

    template <typename U, std::size_t M> friend class CustomAllocator_v1;
};

#endif