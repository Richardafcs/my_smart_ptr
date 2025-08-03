#ifndef MY_SHARED_PTR_HPP
#define MY_SHARED_PTR_HPP

#include <iostream>
#include <utility>  // for std::swap
#include <stdexcept> // for std::runtime_error
#include <atomic>

template <typename T, typename Deleter = std::default_delete<T>>
class MySharedPtr;

template <typename T, typename Deleter = std::default_delete<T>>
class MyWeakPtr;

template <typename T, typename Deleter>
class MySharedPtr {
    private:
    struct ControlBlock {
        T* ptr;
        std::atomic<size_t> shared_count;
        std::atomic<size_t> weak_count;
        Deleter deleter;

        explicit ControlBlock(T* p, Deleter d) 
            :   ptr(p), shared_count(1), weak_count(0), deleter(d) {}

        void destory() {
            if (ptr) {
                deleter(ptr);
                ptr = nullptr;
            }
        }
        ~ControlBlock() = default; // cleanup happens via counters
    };

    ControlBlock* m_ctrl;

    void release() {
        if (m_ctrl && --m_ctrl->shared_count == 0) {
            m_ctrl->destory();
            if (--m_ctrl->weak_count == 0) {
                delete m_ctrl;
            }
            m_ctrl = nullptr;
        }
    }

    // Allow MyWeakPtr to access internals
    friend class MyWeakPtr<T, Deleter>;

    public:
    // Constructor
    explicit MySharedPtr(T* ptr = nullptr, Deleter deleter = Deleter()) {
        if (ptr) {
            m_ctrl = new ControlBlock(ptr, deleter);
        } else {
            m_ctrl = nullptr;
        }
    }

    // Copy Constructor
    MySharedPtr(const MySharedPtr& other)
        :   m_ctrl(other.m_ctrl) {
            if (m_ctrl) ++m_ctrl->shared_count;
        }

    // Move Constructor
    MySharedPtr(MySharedPtr&& other) noexcept
        :   m_ctrl(other.m_ctrl) {
            other.m_ctrl = nullptr;
        }

    // Copy Assignment
    MySharedPtr& operator=(const MySharedPtr& other) {
        if (this != &other) {
            release();  // Release current resource
            m_ctrl = other.m_ctrl;
            if (m_ctrl) ++m_ctrl->ref_count;
        }
        return *this;
    }

    // Move Assignment
    MySharedPtr& operator=(MySharedPtr&& other) noexcept {
        if (this != &other) {
            release();
            m_ctrl = other.m_ctrl;
            other.m_ctrl = nullptr;
        }
        return *this;
    }

    // Destructor
    ~MySharedPtr() {
        release();
    }

    // Dereference operators
    T& operator*() const {
        if (!m_ctrl || !m_ctrl->ptr) throw std::runtime_error("Dereferencing nullptr");
        return *(m_ctrl->ptr);
    }

    T* operator->() const {
        return get();
    }

    // Accessors
    size_t use_count() const {
        return m_ctrl ? m_ctrl->shared_count.load() : 0;
    }

    T* get() const {
        return m_ctrl ? m_ctrl->ptr : nullptr;
    }

    // Reset to a new pointer
    void reset(T* ptr = nullptr, Deleter deleter = Deleter()) {
        release();
        if (ptr)
            m_ctrl = new ControlBlock(ptr, deleter);
        else
            m_ctrl = nullptr;
    }

    // Swap
    void swap(MySharedPtr& other) noexcept {
        std::swap(m_ctrl, other.m_ctrl);
    }

    bool unique() const {
        return use_count() == 1;
    }
};

template <typename T, typename Deleter>
class MyWeakPtr {
    private:
    using ControlBlock = typename MySharedPtr<T, Deleter>::ControlBlock;
    ControlBlock* m_ctrl;

    public:
    MyWeakPtr() : m_ctrl(nullptr) {}

    MyWeakPtr(const MySharedPtr<T, Deleter>& shared)
        :   m_ctrl(shared.m_ctrl) {
            if (m_ctrl) ++m_ctrl->weak_count;
        }
    
    MyWeakPtr(const MyWeakPtr& other)
        :   m_ctrl(other.m_ctrl) {
            if (m_ctrl) ++m_ctrl->weak_count;
        }

    ~MyWeakPtr() {
        if (m_ctrl && --m_ctrl->weak_count == 0 && m_ctrl->shared_count == 0) 
        delete m_ctrl;
    }

    MySharedPtr<T, Deleter> lock() const {
        if (m_ctrl && m_ctrl->shared_count > 0) {
            return MySharedPtr<T, Deleter>(*this); // promotes to shared
        }
        return MySharedPtr<T, Deleter>(); // nullptr
    }

    size_t use_count() const {
        return m_ctrl ? m_ctrl->shared_count.load() : 0;
    }

    bool expired() const {
        return use_count() == 0;
    }
};

#endif