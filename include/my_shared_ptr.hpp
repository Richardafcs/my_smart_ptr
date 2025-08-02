#include <iostream>
#include <utility>  // for std::swap
#include <stdexcept> // for std::runtime_error

template <typename T>
class MySharedPtr {
    private:
    T* m_ptr;
    size_t* m_ref_count;

    void release() {
        if (m_ref_count && --(*m_ref_count) == 0) {
            delete m_ptr;
            delete m_ref_count;
        }
    }

    public:
    explicit MySharedPtr(T* ptr = nullptr)
        :   m_ptr(ptr), m_ref_count(ptr ? new size_t(1) : nullptr) {}

    // Copy Constructor
    MySharedPtr(const MySharedPtr& other)
        :   m_ptr(other.m_ptr), m_ref_count(other.m_ref_count) {
            if (m_ref_count) ++(*m_ref_count);
        }

    // Move Constructor
    MySharedPtr(MySharedPtr&& other) noexcept
        :   m_ptr(other.m_ptr), m_ref_count(other.m_ref_count) {
            other.m_ptr = nullptr;
            other.m_ref_count = nullptr;
        }

    // Copy Assignment
    MySharedPtr& operator=(const MySharedPtr& other) {
        if (this != &other) {
            release();  // Release current resource
            m_ptr = other.m_ptr;
            m_ref_count = other.m_ref_count;
            other.m_ptr = nullptr;
            other.m_ref_count = nullptr;
        }
        return *this;
    }

    // Destructor
    ~MySharedPtr() {
        release();
    }

    // Dereference operators
    T& operator*() const {
        if (!m_ptr) throw std::runtime_error("Dereferencing nullptr");
        return *m_ptr;
    }

    T* operator->() const {
        return m_ptr;
    }

    // Accessors
    size_t use_count() const {
        return m_ref_count ? *m_ref_count : 0;
    }

    T* get() const {
        return m_ptr;
    }

    // Reset to a new pointer
    void reset(T* ptr = nullptr) {
        release();
        m_ptr = ptr;
        m_ref_count = ptr ? new size_t(1) : nullptr;
    }

    // Swap
    void swap(MySharedPtr& other) noexcept {
        std::swap(m_ptr, other.m_ptr);
        std::swap(m_ref_count, other.m_ref_count);
    }
};