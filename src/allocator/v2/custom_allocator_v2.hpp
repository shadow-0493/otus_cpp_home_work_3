#ifndef CUSTOM_ALLOCATOR_V2_HPP
#define CUSTOM_ALLOCATOR_V2_HPP

#include <cstddef>
#include <stdexcept>
#include <type_traits>

/**
 * @brief Аллокатор с расширяемым пулом.
 *
 * Выделяет память блоками. При нехватке места в текущем блоке выделяет новый блок увеличенного размера.
 * Освобождение отдельных элементов не поддерживается — вся память освобождается в деструкторе
 *
 */

template <typename T, std::size_t MaxElements = 10> class CustomAllocator_v2
{
  public:
    using value_type = T;
    using is_always_equal = std::true_type;

    template <typename U> struct rebind
    {
        using other = CustomAllocator_v2<U, MaxElements>;
    };

    CustomAllocator_v2() noexcept : current_block_(nullptr), used_(0), block_capacity_(0), total_used_(0)
    {
    }

    template <typename U>
    CustomAllocator_v2(const CustomAllocator_v2<U, MaxElements> &) noexcept
        : current_block_(nullptr), used_(0), block_capacity_(0), total_used_(0)
    {
    }

    T *allocate(std::size_t n)
    {
        if (current_block_ == nullptr || used_ + n > block_capacity_)
        {
            std::size_t new_capacity = (block_capacity_ == 0) ? MaxElements : block_capacity_ * 2;
            while (new_capacity < n)
                new_capacity *= 2;

            Block *new_block = new Block();
            new_block->data = static_cast<T *>(::operator new(new_capacity * sizeof(T)));
            new_block->capacity = new_capacity;
            new_block->next = current_block_;
            current_block_ = new_block;
            used_ = 0;
            block_capacity_ = new_capacity;
            total_used_ = 0;
        }

        T *result = current_block_->data + used_;
        used_ += n;
        return result;
    }

    void deallocate(T *, std::size_t) noexcept
    {
    }

    ~CustomAllocator_v2()
    {
        Block *block = current_block_;
        while (block != nullptr)
        {
            Block *next = block->next;
            ::operator delete(block->data);
            delete block;
            block = next;
        }
    }

  private:
    struct Block
    {
        T *data;
        std::size_t capacity;
        Block *next;
    };

    Block *current_block_;
    std::size_t used_;
    std::size_t block_capacity_;
    std::size_t total_used_;

    template <typename U, std::size_t M> friend class CustomAllocator_v2;
};

#endif