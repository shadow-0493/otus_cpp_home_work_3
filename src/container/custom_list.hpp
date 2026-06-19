#ifndef CUSTOM_LIST_HPP
#define CUSTOM_LIST_HPP

#include <cstddef>
#include <memory>

template <typename T, typename Allocator = std::allocator<T>> class CustomList
{
  public:
    using value_type = T;
    using allocator_type = Allocator;
    using size_type = std::size_t;

  private:
    struct Node
    {
        T data;
        Node *next;
        Node(const T &val) : data(val), next(nullptr)
        {
        }
    };

    using NodeAlloc = typename std::allocator_traits<Allocator>::template rebind_alloc<Node>;

    Node *head_;
    NodeAlloc alloc_;
    size_type size_;

  public:
    class iterator
    {
      public:
        iterator() noexcept : node_(nullptr)
        {
        }
        explicit iterator(Node *node) noexcept : node_(node)
        {
        }

        T &operator*() const
        {
            return node_->data;
        }
        T *operator->() const
        {
            return &node_->data;
        }

        iterator &operator++()
        {
            node_ = node_->next;
            return *this;
        }

        iterator operator++(int)
        {
            iterator tmp = *this;
            node_ = node_->next;
            return tmp;
        }

        bool operator==(const iterator &other) const noexcept
        {
            return node_ == other.node_;
        }
        bool operator!=(const iterator &other) const noexcept
        {
            return node_ != other.node_;
        }

      private:
        Node *node_;
        friend class CustomList;
    };

    CustomList() noexcept : head_(nullptr), size_(0)
    {
    }

    void push_back(const T &value)
    {
        Node *new_node = alloc_.allocate(1);
        ::new (new_node) Node(value);

        if (head_ == nullptr)
        {
            head_ = new_node;
        }
        else
        {
            Node *current = head_;
            while (current->next != nullptr)
                current = current->next;
            current->next = new_node;
        }
        ++size_;
    }

    iterator begin() const noexcept
    {
        return iterator(head_);
    }
    iterator end() const noexcept
    {
        return iterator(nullptr);
    }

    size_type size() const noexcept
    {
        return size_;
    }
    bool empty() const noexcept
    {
        return size_ == 0;
    }

    ~CustomList()
    {
        Node *current = head_;
        while (current != nullptr)
        {
            Node *next = current->next;
            current->~Node();
            alloc_.deallocate(current, 1);
            current = next;
        }
    }

    CustomList(const CustomList &) = delete;
    CustomList &operator=(const CustomList &) = delete;
};

#endif