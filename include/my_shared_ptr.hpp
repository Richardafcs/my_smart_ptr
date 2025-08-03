#include <iostream>
#include <utility>  // for std::swap
#include <stdexcept> // for std::runtime_error
#include <atomic>

template <typename T>
class MySharedPtr {
    private:
    struct ControlBlock {
        T* ptr;
        std::atomic<size_t> ref_count;

        explicit ControlBlock(T* p) 
            :   ptr(p), ref_count(1) {}
        ~ControlBlock() {
            delete ptr;
        }
    };

    ControlBlock* m_ctrl;

    public:
    // Constructor
    explicit MySharedPtr(T* ptr = nullptr) {
        if (ptr) {
            m_ctrl = new ControlBlock(ptr);
        } else {
            m_ctrl = nullptr;
        }
    }

    // Copy Constructor
    MySharedPtr(const MySharedPtr& other)
        :   m_ctrl(other.m_ctrl) {
            if (m_ctrl) ++m_ctrl->ref_count;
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

    void release() {
        if (m_ctrl) {
            if (--m_ctrl->ref_count == 0) {
                delete m_ctrl;
            }
            m_ctrl = nullptr;
        }
    }

    // Dereference operators
    T& operator*() const {
        if (!m_ctrl || !m_ctrl->ptr) throw std::runtime_error("Dereferencing nullptr");
        return *(m_ctrl->ptr);
    }

    T* operator->() const {
        return m_ctrl ? m_ctrl->ptr : nullptr;
    }

    // Accessors
    size_t use_count() const {
        return m_ctrl ? m_ctrl->ref_count : nullptr;
    }

    T* get() const {
        return m_ctrl ? m_ctrl->ptr : nullptr;
    }

    // Reset to a new pointer
    void reset(T* ptr = nullptr) {
        release();
        if (ptr)
            m_ctrl = new ControlBlock(ptr);
        else
            m_ctrl = nullptr;
    }

    // Swap
    void swap(MySharedPtr& other) noexcept {
        std::swap(m_ctrl, other.m_ctrl);
    }
};

int main() {
    MySharedPtr<int> p1(new int(42));
    {
        MySharedPtr<int> p2 = p1;
        std::cout << "Count: " << p1.use_count() << "\n"; // 2
    }
    std::cout << "Count: " << p1.use_count() << "\n"; // 1
    std::cout << "*p1 = " << *p1 << "\n"; // 42
}