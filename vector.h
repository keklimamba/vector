#pragma once
#include <algorithm>
#include <iostream>
#include <cmath>
namespace lab_vector_naive {
template <typename T, typename Alloc = std::allocator<T>>
class vector {
private:
    T *vec;
    std::size_t size_of_vec{0};
    std::size_t capacity_of_vec{0};
    void alloc() {
        if (this->capacity_of_vec) {
            this->vec = Alloc().allocate(this->capacity_of_vec);
        }
    };
    std::size_t get_power_of_two(std::size_t a) {
        if (a == 0U) {
            return 0;
        }
        std::size_t deg = 1;
        while (deg < a) {
            deg *= 2;
        }
        return deg;
    }

public:
    vector() : vec(nullptr){};

    explicit vector(std::size_t size)
        : size_of_vec(size), capacity_of_vec(this->get_power_of_two(size)) {
        this->alloc();
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            new (this->vec + i) T();
        }
    };

    vector(std::size_t size, T &&value)
        : size_of_vec(size), capacity_of_vec(this->get_power_of_two(size)) {
        this->alloc();
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            new (this->vec + i) T(value);
        }
    }

    vector(std::size_t size, const T &value)
        : size_of_vec(size), capacity_of_vec(this->get_power_of_two(size)) {
        this->alloc();
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            new (this->vec + i) T(value);
        }
    }

    vector(const vector &another_vector)
        : size_of_vec(another_vector.size_of_vec),
          capacity_of_vec(this->get_power_of_two(another_vector.size_of_vec)) {
        this->alloc();
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            new (this->vec + i) T(another_vector[i]);
        }
    }
    vector(vector &&another_vector) noexcept
        : size_of_vec(another_vector.size_of_vec),
          capacity_of_vec(this->get_power_of_two(another_vector.size_of_vec)) {
        this->vec = std::exchange(another_vector.vec, nullptr);
        another_vector.size_of_vec = 0;
        another_vector.capacity_of_vec = 0;
    }

    vector &operator=(const vector &another_vector) {
        if (this == &another_vector) {
            return *this;
        }
        if (!another_vector.capacity_of_vec) {
            this->size_of_vec = another_vector.size_of_vec;
            return *this;
        }
        if (this->capacity_of_vec > another_vector.capacity_of_vec) {
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            for (std::size_t i = 0; i < another_vector.size_of_vec; i++) {
                new (this->vec + i) T(another_vector.vec[i]);
            }
            this->size_of_vec = another_vector.size_of_vec;
            return *this;
        } else {
            T *new_vec = Alloc().allocate(
                this->get_power_of_two(another_vector.size_of_vec));
            for (std::size_t i = 0; i < another_vector.size_of_vec; i++) {
                new (new_vec + i) T(another_vector.vec[i]);
            }
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            this->size_of_vec = 0;
            if (this->capacity_of_vec) {
                Alloc().deallocate(this->vec, this->capacity_of_vec);
            }
            this->vec =
                std::exchange(new_vec, Alloc().allocate(this->get_power_of_two(
                                           another_vector.size_of_vec)));
            Alloc().deallocate(
                new_vec, this->get_power_of_two(another_vector.size_of_vec));
            this->capacity_of_vec =
                get_power_of_two(another_vector.size_of_vec);
            this->size_of_vec = another_vector.size_of_vec;
            return *this;
        }
    }

    vector &operator=(vector &&another_vector) noexcept {
        if (this == &another_vector) {
            return *this;
        }
        for (size_t i = 0; i < this->size_of_vec; i++) {
            this->vec[i].~T();
        }
        this->size_of_vec = another_vector.size_of_vec;
        another_vector.size_of_vec = 0;
        std::size_t tmp = this->capacity_of_vec;
        this->capacity_of_vec = another_vector.capacity_of_vec;
        another_vector.capacity_of_vec = tmp;
        this->vec = std::exchange(another_vector.vec, this->vec);
        return *this;
    }
    ~vector() {
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            this->vec[i].~T();
        }
        this->size_of_vec = 0;
        if (this->capacity_of_vec) {
            Alloc().deallocate(this->vec, this->capacity_of_vec);
        }
    }
    T &operator[](std::size_t num) & {
        return this->vec[num];
    }
    const T &operator[](std::size_t num) const & {
        return this->vec[num];
    }
    T &&operator[](std::size_t num) && {
        return std::move(this->vec[num]);
    }
    void clear() {
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            this->vec[i].~T();
        }
        this->size_of_vec = 0;
    }
    void pop_back() &noexcept {
        if (!this->size_of_vec) {
            return;
        }
        this->size_of_vec--;
        this->vec[this->size_of_vec].~T();
    }
    [[nodiscard]] std::size_t size() const {
        return this->size_of_vec;
    }
    [[nodiscard]] std::size_t capacity() const {
        return this->capacity_of_vec;
    }
    [[nodiscard]] bool empty() const {
        return !this->size_of_vec;
    };
    void reserve(std::size_t new_capacity) {
        if (this->capacity_of_vec >= new_capacity) {
            return;
        }
        T *new_vec = Alloc().allocate(this->get_power_of_two(new_capacity));
        for (std::size_t i = 0; i < this->size_of_vec; i++) {
            new (new_vec + i) T(std::move(this->vec[i]));
            this->vec[i].~T();
        }
        if (this->capacity_of_vec) {
            Alloc().deallocate(this->vec, this->capacity_of_vec);
        }
        this->vec = std::exchange(
            new_vec, Alloc().allocate(this->get_power_of_two(new_capacity)));
        Alloc().deallocate(new_vec, this->get_power_of_two(new_capacity));
        this->capacity_of_vec = this->get_power_of_two(new_capacity);
    };

    void push_back(T &&value) {
        if (this->size_of_vec >= this->capacity_of_vec) {
            if (this->capacity_of_vec) {
                this->reserve(2 * this->capacity_of_vec);
            } else {
                this->reserve(2);
            }
        }
        new (this->vec + this->size_of_vec) T(std::move(value));
        this->size_of_vec++;
    }

    void push_back(const T &value) {
        T tmp_value = value;
        if (this->size_of_vec >= this->capacity_of_vec) {
            if (this->capacity_of_vec) {
                this->reserve(2 * this->capacity_of_vec);
            } else {
                this->reserve(2);
            }
        }
        new (this->vec + this->size_of_vec) T(tmp_value);
        this->size_of_vec++;
    }

    void resize(std::size_t new_size) {
        this->reserve(new_size);
        for (std::size_t i = new_size; i < this->size_of_vec; i++) {
            this->vec[i].~T();
        }
        for (std::size_t i = this->size_of_vec; i < new_size; i++) {
            new (this->vec + i) T();
        }
        this->size_of_vec = new_size;
    }

    void resize(std::size_t new_size, const T &value) {
        if (this->capacity_of_vec <= new_size) {
            for (std::size_t i = new_size; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            T *new_vec = Alloc().allocate(this->get_power_of_two(new_size));
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                new (new_vec + i) T(this->vec[i]);
            }
            for (std::size_t i = this->size_of_vec; i < new_size; i++) {
                new (new_vec + i) T(value);
            }
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            Alloc().deallocate(this->vec, this->capacity_of_vec);
            this->vec = std::exchange(
                new_vec, Alloc().allocate(this->get_power_of_two(new_size)));
            Alloc().deallocate(new_vec, this->get_power_of_two(new_size));
            this->capacity_of_vec = this->get_power_of_two(new_size);
            this->size_of_vec = new_size;
        } else {
            for (std::size_t i = new_size; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            for (std::size_t i = this->size_of_vec; i < new_size; i++) {
                new (this->vec + i) T(value);
            }
            this->size_of_vec = new_size;
        }
    }

    void resize(std::size_t new_size, T &&value) {
        if (new_size == 1) {
            reserve(1);
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            this->push_back(std::move(value));
            return;
        }
        if (this->capacity_of_vec <= new_size) {
            for (std::size_t i = new_size; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            T *new_vec = Alloc().allocate(this->get_power_of_two(new_size));
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                new (new_vec + i) T(this->vec[i]);
            }
            for (std::size_t i = this->size_of_vec; i < new_size; i++) {
                new (new_vec + i) T(value);
            }
            for (std::size_t i = 0; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            Alloc().deallocate(this->vec, this->capacity_of_vec);
            this->vec = std::exchange(
                new_vec, Alloc().allocate(this->get_power_of_two(new_size)));
            Alloc().deallocate(new_vec, this->get_power_of_two(new_size));
            this->capacity_of_vec = this->get_power_of_two(new_size);
            this->size_of_vec = new_size;
        } else {
            for (std::size_t i = new_size; i < this->size_of_vec; i++) {
                this->vec[i].~T();
            }
            for (std::size_t i = this->size_of_vec; i < new_size; i++) {
                new (this->vec + i) T(value);
            }
            this->size_of_vec = new_size;
        }
    }

    T &at(std::size_t num) const & {
        if (num >= this->size_of_vec) {
            throw std::out_of_range("a");
        } else {
            return this->vec[num];
        }
    }
    T &&at(std::size_t num) const && {
        if (num >= this->size_of_vec) {
            throw std::out_of_range("a");
        } else {
            return std::move(this->vec[num]);
        }
    }
};
}  // namespace lab_vector_naive
